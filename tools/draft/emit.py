"""Prints statement trees as C++98, with the structs and declarations that they need."""
from translate import *
PREC={'*':12,'/':12,'+':11,'-':11,'<<':10,'>>':10,'<':9,'>':9,'<=':9,'>=':9,'==':8,'!=':8,'&':7,'^':6,'|':5,'&&':4,'||':3,'sel':2}
def flt(v):
    if v!=v or v in(float('inf'),float('-inf')): raise Bail('nan')
    for d in range(1,18):
        t='%.*g'%(d,v)
        if struct.pack('>f',float(t))==struct.pack('>f',v): break
    if 'e' in t:
        x=float(t); t2=('%.12f'%x).rstrip('0')
        t=t2 if struct.pack('>f',float(t2))==struct.pack('>f',v) and abs(x)<1e9 else t
    if '.' not in t and 'e' not in t: t+='.0'
    if t.endswith('.'): t+='0'
    return t+'f'
SZ={'int':4,'uint':4,'float':4,'short':2,'ushort':2,'uchar':1,'char':1,'obj':4}
class Out:
    """prints functions and the declarations they need"""
    def __init__(s,T,cls,unitfns): s.T=T;s.cls=cls;s.fns=unitfns;s.need=set();s.lay={};s.needf=set();s.needg=set();s.helpers=set();s.memb=set();s.tests={};s.argt=T.par;s.parts={};s.merge()
    def merge(s):
        """moves what is known about the inside of embedded objects into them"""
        for i in list(s.T.emb):
            for o in list(s.T.f.get(i,{})):
                j,q=s.T.canon(i,o)
                if (j,q)!=(i,o): s.T.f[j][q].update(s.T.f[i].pop(o))
    def path(s,i,o):
        p=''
        while True:
            for off,size in s.T.emb.get(i,{}).items():
                if off<=o<off+size: p+=f'field{off}.';i=f'{i}_e{off}';o-=off;break
            else: return p,i,o
    def name(s,i):
        if i=='S': return s.cls
        if i[0]=='K':
            m=re.match(r'K@(.+?)@(\d+)((?:_[xe]?-?\d+)*)$',i); return 'Local%s_%s'%(m[2],re.sub(r'\W','',m[1]))+re.sub(r'_?e(?=\d)','In',m[3].replace('-','m'))
        m=re.match(r'(S|P_(.+?)_(r\d+)|R_(.+?)|A_(.+?)|G_(.+?))((?:_[xe]?-?\d+)*)$',i)
        if not m: raise Bail('name '+i)
        t=re.sub(r'_?e(?=\d)','In',m[7].strip('_').replace('-','m'))
        if i[0]=='S': return s.cls+t
        if i[0]=='P': return 'Argument%d_%s'%(int(m[3][1:])-3,re.sub(r'\W','',m[2]))+('_'+t if t else '')
        return {'R':'Result','A':'Data','G':'Data'}[i[0]]+'_'+re.sub(r'\W','',(m[4] or m[5] or m[6])[-24:])+('_'+t if t else '')
    def ftype(s,i,o):
        """declared type of a field: kind name or '*struct'"""
        i,o=s.T.canon(i,o)
        k=s.T.f[i].get(o)
        if not k: return None
        if 'vtab' in k: return 'vtab'
        j=f'{i}_{o}'
        if j in s.T.f and s.T.f[j]: return '*'+j
        c=Counter({x:n for x,n in k.items()})
        if c['uchar'] and c['char']: c['uchar']+=c.pop('char')
        t=c.most_common(1)[0][0]
        if t=='int' and s.T.ptr.get((i,o)): return '*'
        if t=='obj' and len(c)>1: t=c.most_common(2)[1][0]
        return t
    def t(s,t): return 'void*' if t=='*' else (s.name(t[1:])+'*' if t[0]=='*' else CT[t]) if t!='*C' else 'const char*'
    def lv(s,base,off,kind,f):
        i,o=f.sid(base);s.need.add(i);pp,i,o=s.path(i,o+off)
        ft=s.ftype(i,o)
        if ft is None or ft=='vtab': raise Bail('vtable data')
        s.need.add(i)
        if ft[0]=='*': s.need.add(ft[1:]) if len(ft)>1 else 0
        b=s.ptr(base,f)
        if o<0: raise Bail('negative')
        nm=f'{pp}field{o}'
        kt=ft if ft[0]!='*' else 'int'
        if kt!=kind and not({kt,kind}<={'uchar','char'} or {kt,kind}<={'short','ushort'} or {kt,kind}<={'int','uint'}):
            nm+={'float':'f','int':'i','short':'s','ushort':'s','uchar':'b','char':'b'}[kind]; ft=kind
        return b+nm,ft
    def ptr(s,base,f):
        """text before the member name"""
        while base.k=='addk': base=base.a[0]
        if base.k=='part':
            i,o=f.sid(base.a[0]);s.need.add(i);pp,i2,o2=s.path(i,o)
            if o2: raise Bail('part')
            return s.ptr(base.a[0],f)+pp
        if base.k=='saddr': i,_=f.sid(base);s.need.add(i);return 'local'+i.split('@')[2]+'.'
        if base.k=='gaddr': s.needg.add(('A',base.a[0]));s.T.addr.add(base.a[0]); return s.gname(base.a[0])+'.'
        x,t=s.e(base,f); i,_=f.sid(base)
        want='*'+i; s.need.add(i)
        if t!=want: x=f'static_cast<{s.name(i)}*>({x})' if t=='*' else f'reinterpret_cast<{s.name(i)}*>({x})'
        elif base.k not in('ld','param','var','call','vcall','gld'): x='('+x+')'
        return x+'->'
    def sym(s,g):
        if IDENT.match(g) and not g.startswith(('__nw','__dl','__ct','__dt','__builtin','__va','__op')) : return g
        q='sym_'+re.sub(r'\W+','_',g).strip('_'); s.T.ren[g]=q; return q
    def gname(s,g): return s.sym(g)
    def sid_x(s,e,f): pass
    def xt(s,e,f):
        try: i,_=f.sid(e)
        except Bail: return e.t
        if e.t=='int' and s.T.f.get(i): s.need.add(i);return '*'+i
        return e.t
    def co(s,x,t,want):
        if want and want[0]=='@': return f'reinterpret_cast<{s.t(want[1:])}*>({x})'
        if want==t or want is None: return x
        if want=='float': 
            return x if t=='float' else (_ for _ in()).throw(Bail('int to float'))
        if t=='float': raise Bail('float to int')
        if t=='*C' and want[0]=='*': return f'const_cast<char*>({x})' if want=='*' else f'reinterpret_cast<{s.t(want)}>(const_cast<char*>({x}))'
        if want=='*C': return '0' if x=='0' else f'reinterpret_cast<const char*>({x})'
        if want[0]=='*':
            if x=='0' : return x
            if t[0]=='*': return x if want=='*' else f'static_cast<{s.t(want)}>({x})' if t=='*' else f'reinterpret_cast<{s.t(want)}>({x})'
            return f'reinterpret_cast<{s.t(want)}>({x})'
        if t[0]=='*': return f'reinterpret_cast<{CT[want]}>({x})' if SZ[want]==4 else (_ for _ in()).throw(Bail('ptr to small'))
        return x
    def e(s,e,f,p=0):
        k=e.k
        if k=='part':
            t=s.ptr(e,f);return '&'+t[:-1],'*'+e.a[1]
        if k in PREC or k in('ld','neg'):
            h=s.member(e,f)
            if h: return h
        if k=='c': return (flt(e.a[0]) if e.t=='float' else str(e.a[0])),e.t
        if k=='param':
            r=e.a[0]
            return f.pname(r),f.ptype(r,s)
        if k=='var': 
            t=e.t
            if t=='int' and len(e.a)>1 and e.a[1] and s.T.f.get(e.a[1]): t='*'+e.a[1]
            return e.a[0],f.vt.setdefault(e.a[0],t)
        if k=='gld':
            if e.a[0] in s.T.addr: return s.both(e.a[0],e.t)
            s.needg.add(('G',e.a[0])); return s.gname(e.a[0]),s.gtype(e.a[0])
        if k=='gaddr':
            sym=e.a[0]; m=re.search(r'([0-9A-F]{8})$',sym);sec,by=image(int(m[1],16),200) if m else (None,b'')
            if sec=='.rodata' and by and 0 in by:
                z=by[:by.index(0)]
                if z and all(32<=c<127 or c in(9,10) for c in z) and len(z)>1: return '"'+z.decode().replace('\\','\\\\').replace('"','\\"').replace('\n','\\n').replace('\t','\\t')+'"','*C'
            if sym in SIG: s.needf.add(sym); return f'reinterpret_cast<int>({s.sym(sym)})','int'
            s.needg.add(('A',sym)); s.T.addr.add(sym); return '&'+s.gname(sym),'*A_'+sym
        if k=='this': return 'this','*'+e.a[0]
        if k=='ldx':
            x,t=s.e(e.a[0],f);y=e.a[1];sz=SZ[e.t];sh={4:2,2:1,1:0}[sz];s.sid_x(e,f)
            q='X_'
            if y.k=='<<' and y.a[1].k=='c' and y.a[1].a[0]==sh: j=s.e(y.a[0],f)
            elif y.k=='&' and y.a[0].k=='<<' and 0: j=None
            elif sz==1: j=s.e(y,f)
            else: j=None
            el=s.xt(e,f)
            if j: return f'{s.co(x,t,"@"+el)}[{s.co(j[0],j[1],"int")}]',el
            y2,ty=s.e(y,f,12);return f'*reinterpret_cast<{s.t(el)}*>({s.co(x,t,"@char")} + {s.co(y2,ty,"int")})',el
        if k=='bool': return s.c(e.a[0],f,p),'int'
        if k=='saddr':
            i,o=f.sid(e);s.need.add(i);nm='local'+i.split('@')[2]
            if o==0: return '&'+nm,'*'+i
            if s.ftype(i,o) is None: s.T.f[i][o]['obj']+=1
            return f'&{nm}.field{o}','*O'
        if k=='ld': x,t=s.lv(e.a[0],e.a[1],e.t,f);return x,t
        if k=='addk':
            b=e.a[0]
            try:
                i,o=f.sid(b);pp,i2,o2=s.path(i,o+e.a[1])
                if pp and b.k!='saddr':
                    t=s.ptr(b,f)+pp
                    if o2==0: s.need.add(i);return '&'+t[:-1],'*'+i2
                    if s.ftype(i2,o2) is None: s.T.f[i2][o2]['obj']+=1
                    return f'&{t}field{o2}','*O'
            except Bail: pass
            if b.k=='var':
                x,t=s.e(b,f)
                if len(t)>1 and t[0]=='*' and s.T.step.get(t[1:]) and e.a[1]%s.T.step[t[1:]]==0:
                    s.T.size.setdefault(t[1:],s.T.step[t[1:]]);v=e.a[1]//s.T.step[t[1:]];return (f'{x} + {v}' if v>0 else f'{x} - {-v}'),t
            try:
                i,o=f.sid(b)
                if s.T.f.get(i) and (b.k!='call' or b.t!='int'): 
                    if s.ftype(i,o+e.a[1]) is None: s.T.f[i][o+e.a[1]]['obj']+=1
                    pr=s.ptr(b,f); s.need.add(i); ft=s.ftype(i,o+e.a[1])
                    if o+e.a[1]<0 or ft=='vtab': raise Bail('object')
                    return '&'+pr+f'field{o+e.a[1]}','*'+('O' if ft=='obj' else 'F')
            except Bail: 
                if b.k in('ld','param','call') and isp(s.e(b,f)[1]): raise
            x,t=s.e(b,f,11); x=s.co(x,t,'int'); v=e.a[1]
            r=f'{x} + {v}' if v>=0 else f'{x} - {-v}'
            return (f'({r})' if p>=11 else r),'int'
        if k in('call','vcall','fcall'): return s.callx(e,f)
        if k=='cast':
            x,t=s.e(e.a[0],f)
            x=s.co(x,t,'int')
            return (x if t==e.t else f'static_cast<{CT[e.t]}>({x})'),e.t
        if k=='neg': x,t=s.e(e.a[0],f,13);return ('-'+x if x[0]!='-' else f'-({x})'),e.t
        if k=='~': x,t=s.e(e.a[0],f,13);return '~'+s.co(x,t,'int'),'int'
        if k=='!': x,t=s.e(e.a[0],f);return f'!({x})','int'
        if k=='sel':
            c,a,b=e.a
            h=s.acc(c,a,b,f) or (s.test(c,a,b,f) if f.o.get('test') else None)
            if h: return h
            x,ta=s.e(a,f,3);y,tb=s.e(b,f,3); w='float' if e.t=='float' else ta if ta[0]=='*' else tb if tb[0]=='*' else ta
            r=f'{s.c(c,f,3)} ? {s.co(x,ta,w)} : {s.co(y,tb,w)}'
            return (f'({r})' if p>=2 else r),w
        if k in('&&','||'):
            q=PREC[k];r=f' {k} '.join(s.c(x,f,q) for x in e.a); return (f'({r})' if p>q or (p and p!=q) else r),'int'
        if k in PREC:
            q=PREC[k];x,tx=s.e(e.a[0],f,q);y,ty=s.e(e.a[1],f,q+1)
            if e.t=='float' or 'float' in(tx,ty): return ((f'({x} {k} {y})' if p>q or (p==q and k in'-/') else f'{x} {k} {y}'),'int' if q in(8,9) else 'float')
            if q in(8,9):
                if y=='0' and tx[0]=='*' and q==8: pass
                elif tx[0]=='*' and ty[0]=='*':
                    if tx!=ty: x=s.co(x,tx,'*') if tx=='*' else f'static_cast<void*>({x})'; y=f'static_cast<void*>({y})' if ty!='*' else y
                else: x=s.co(x,tx,'int');y=s.co(y,ty,'int')
            else: x=s.co(x,tx,'int');y=s.co(y,ty,'int')
            r=f'{x} {k} {y}'; return (f'({r})' if p>q or (0<p<9 and q<9) else r),('uint' if 'uint' in(tx,ty) and q>9 else 'int')
        raise Bail('print '+k)
    def member(s,e,f):
        """an expression that reads only one embedded object, as an inline member of that object"""
        root=[]
        def leaf(x):
            if x.k=='ld':
                y=x.a[0]
                if y.k=='part':
                    if root and not y.same(root[0]): return False
                    if not root: root.append(y)
                    return True
                return y.k=='ld' and leaf(y)
            if x.k=='c': return True
            if x.k in PREC or x.k in('cast','neg'): return all(leaf(z) for z in x.a if isinstance(z,N))
            return False
        if not leaf(e) or not root: return None
        q=root[0];i=q.a[1];this=N('this','int',[i],i)
        def m(x):
            if x.k=='part' and x.same(q): return this
            return N(x.k,x.t,[m(z) if isinstance(z,N) else z for z in x.a],x.key,x.ep)
        t,ty=s.e(m(e),f)
        if ty in('*O','*F'): return None
        return f'{s.ptr(q,f)}{s.addpart(i,ty,"",f"return {t};".replace("this->",""))}()',ty
    def addpart(s,i,ty,params,body):
        s.need.add(i)
        if ty[0]=='*' and len(ty)>1: s.need.add(ty[1:])
        L=s.parts.setdefault(i,[]);k=(ty,params,body)
        if k not in L: L.append(k)
        return f'Do{s.name(i)}{L.index(k)}'
    def setpart(s,G,f):
        """stores into one embedded object, as an inline member"""
        q=G[0][1];i=q.a[1];this=N('this','int',[i],i);B=[];ps=[];av=[]
        for _,b,off,kind,v in G:
            l,t=s.lv(this,off,kind,f);x,tv=s.e(v,f);x=s.co(x,tv,t)
            if v.k!='c':
                if x in av: x='value%d'%av.index(x)
                else: av.append(x);ps.append(f'{s.t(t)} value{len(av)-1}');x='value%d'%(len(av)-1)
            B.append(f'{l} = {x};'.replace('this->',''))
        return f'{s.ptr(q,f)}{s.addpart(i,"void",", ".join(ps),(chr(10)+"    ").join(B))}({", ".join(av)});'
    def test(s,c,a,b,f):
        if not(a.k==b.k=='c' and {a.a[0],b.a[0]}=={0,1}) : return None
        if a.a[0]==0: c=NEG(c)
        root=[]
        def leaf(x):
            if x.k in('ld',): 
                y=x.a[0]
                if y.k=='ld' and not root: 
                    root.append(y);return True
                if not root: root.append(y);return True
                return y.same(root[0]) or leaf(y)
            if x.k=='c': return True
            if x.k in('call','vcall','fcall','ldx','gld','gaddr','param','var','saddr','cr'): return False
            return all(leaf(z) for z in x.a if isinstance(z,N))
        if not leaf(c) or not root or root[0].k not in('ld','param','var','call'): return None
        q=root[0];i,o=f.sid(q)
        if o: return None
        this=N('this','int',[i],i)
        def m(x):
            if x.k==q.k and x.same(q): return this
            y=N(x.k,x.t,[m(z) if isinstance(z,N) else z for z in x.a],x.key,x.ep);return y
        t=s.c(m(c),f).replace('this->','');v=f.o['test'];s.need.add(i)
        body={1:f'if ({t})\n        return true;\n    return false;',2:f'return {t};',3:f'return ({t}) ? true : false;',4:f'if ({s.c(NEG(m(c)),f).replace("this->","")})\n        return false;\n    return true;'}[v]
        L=s.tests.setdefault(i,[])
        if body not in L: L.append(body)
        return f'{s.ptr(N("addk","int",[q,0]),f)}Test{s.name(i)}{L.index(body)}()','int'
    def acc(s,c,a,b,f):
        # value behind a pointer, or 0 when there is none, asked through a test function
        if a.k=='ld' and b.k=='c' and c.k in('==','!=') and c.a[1].k=='c' and c.a[1].a[0]==0:
            z=c.a[0];n=None
            if z.k=='==' and z.a[1].k=='c' and z.a[1].a[0]==0 and c.k=='==': n=z.a[0]
            elif z.k=='!=' and z.a[1].k=='c' and z.a[1].a[0]==0 and c.k=='!=': n=z.a[0]
            if n is None and z.same(a.a[0]) and c.k=='!=': n=z;tag='Of'
            else: tag=''
            if n is not None and n.same(a.a[0]):
                x,t=s.e(n,f)
                if len(t)<2 or t[0]!='*': return None
                i,o=f.sid(n); ft=s.ftype(i,a.a[1])
                if o or ft is None or(ft[0]=='*' and (len(ft)<2 or b.a[0]!=0)): return None
                if ft[0]=='*': s.need.add(ft[1:])
                nm=f'Get{a.a[1]}{tag}'; d=flt(b.a[0]) if ft=='float' else str(b.a[0])
                if n.k=='ld' and not nm.endswith('Of') or n.k=='ld' and f.o.get('memb',1):
                    q,qo=f.sid(n.a[0]);qo+=n.a[1]
                    if s.ftype(q,qo) and s.ftype(q,qo)[0]=='*' and not any(z.k=='saddr' for z in(n.a[0],)):
                        s.need.add(q);s.need.add(i);s.memb.add((q,qo,a.a[1],s.t(ft),d,tag))
                        return f'{s.ptr(n.a[0],f)}Get{qo}_{a.a[1]}{tag}()',ft
                s.need.add(i);s.helpers.add((i,nm,s.t(ft),f'field{a.a[1]}',d)); return f'{nm}({x})',ft
        return None
    def c(s,c,f,p=0):
        """condition; drops double tests"""
        if c.k in('==','!=') and isc(c.a[1],0) and c.a[0].k=='sel' and f.o.get('test'):
            h=s.test(c.a[0].a[0],c.a[0].a[1],c.a[0].a[2],f)
            if h: return ('!' if c.k=='==' else '')+h[0]
        while c.k in('==','!=') and c.a[1].k=='c' and c.a[1].a[0]==0 and c.a[0].k in('==','!=','<','>','<=','>='):
            c=c.a[0] if c.k=='!=' else f.neg(c.a[0])
        return s.e(c,f,p)[0]
    def callx(s,e,f):
        rs,va=e.pr
        if e.k=='fcall':
            L=[s.e(x,f) for x in e.a[1:]];x,t=s.e(e.a[0],f);k=s.T.ext.get(('fp',f.n,e.key),{});rt='float' if k.get('float') else 'int' if k.get('int') else 'void'
            ty=[('*' if t2 in('*O','*F') else t2) for _,t2 in L]
            ty=['int' if z in('short','ushort','char','uchar','uint') else z for z in ty]
            for z in ty:
                if len(z)>1 and z[0]=='*': s.need.add(z[1:])
            return f'reinterpret_cast<{CT[rt]} (*)({", ".join(s.t(z) for z in ty)})>({x})({", ".join(q for q,_ in L)})',rt
        if e.k=='call':
            fn=e.a[0]; a=e.a[1:]
            key=fn;pre={'__nw__FUi':'operator new','__dl__FPv':'operator delete','__builtin_new':'operator new','__builtin_delete':'operator delete','__builtin_vec_new':'operator new[]','__builtin_vec_delete':'operator delete[]','__nwa__FUi':'operator new[]','__dla__FPv':'operator delete[]'}.get(fn)
            if pre:
                s.T.ops.add(fn);L=[]
                for r,x in zip(rs,a): t,ty=s.e(x,f);L.append(s.co(t,ty,'*' if 'delete' in pre else 'int'))
                return f'{pre}({", ".join(L)})',('void' if 'delete' in pre else '*')
            else: pre=s.sym(fn);s.needf.add(fn)
        else:
            ob=e.a[1];a=e.a[2:];i,_=f.sid(ob); key=(i,'v',e.a[0]); s.need.add(i); pre=s.ptr(ob,f)+f'Slot{e.a[0]}'
        L=[];ts=[]
        for r,x in zip(rs,a):
            t,ty=s.e(x,f)
            s.T.par[key][r][ty]+=1
            L.append(s.co(t,ty,s.ptype(key,r)))
        if va: s.T.par[key]['...'][1]+=1
        return f'{pre}({", ".join(L)})',s.rtype(key)
    def ptype(s,key,r):
        if r[0]=='f': return 'float'
        if isinstance(key,str) and key in s.fns: return s.fns[key].ptype(r,s)
        c=s.T.par[key][r]; P=[t for t in c if isinstance(t,str) and t[0]=='*']
        if not P: return 'int'
        Q={t for t in P if t not in('*','*O','*F')}
        return P[0] if len(P)==1 and len(Q)==1 else '*'
    def rtype(s,key):
        k=s.T.ext.get(key if isinstance(key,str) else (key[0],s.vt(key[0]),key[2]),{})
        if isinstance(key,str) and key in s.fns: k=Counter([{'i':'int','f':'float','v':'void'}[s.fns[key].ret]])
        if isinstance(key,str) and s.T.f.get('R_'+key): return '*R_'+key
        if k.get('float'): return 'float'
        return 'int' if k.get('int') else 'void'
    def vt(s,i):
        for o,k in s.T.f[i].items():
            if 'vtab' in k: return o
        return None
    def both(s,g,kind):
        """a global that is used by address and by value"""
        s.T.f['A_'+g][0][kind]+=1;s.needg.add(('A',g));s.need.add('A_'+g)
        t=s.ftype('A_'+g,0);n=f'{s.gname(g)}.field0'
        base=t if t[0]!='*' else 'int'
        if base!=kind and not({base,kind}<={'uchar','char'} or {base,kind}<={'short','ushort'} or {base,kind}<={'int','uint'}):
            n+={'float':'f','int':'i','short':'s','ushort':'s','uchar':'b','char':'b'}[kind];t=kind
        return n,t
    def gtype(s,g):
        if s.T.f.get('G_'+g): return '*G_'+g
        return s.T.glob[g].most_common(1)[0][0] if s.T.glob[g] else 'int'
    # --- statements
    def body(s,B,f,ind,dec,top=False):
        L=[];P='    '*ind
        def assigned(b):
            r=set()
            for x in b or ():
                if x[0]=='=': r.add(x[1])
                elif x[0]=='if': r|=assigned(x[2])|assigned(x[3])
                elif x[0]=='loop': r|=assigned(x[3])
                elif x[0]=='sw':
                    for q in x[2]: r|=assigned(q[1])
            return r
        if f.o.get('emb')==1: B=grouped(B,f)
        for n,x in enumerate(B):
            k=x[0]
            if k=='part': L.append(P+s.setpart(x[1],f));continue
            if k=='=':
                v,t=s.e(x[2],f) if x[2].k!='sel' or True else None
                ty=f.vt.get(x[1]) or (t if f.vars.get(x[1])!='float' else 'float')
                q=f.vsid.get(x[1])
                if x[1] not in f.vt and q and s.T.f.get(q) and ty!='float': ty='*'+q
                if x[2].k in('call','vcall','fcall') and t=='int' and ty=='void': ty='int'
                if ty in('short','ushort','char','uchar'): ty='int'
                f.vt[x[1]]=ty; v=s.co(v,t,ty)
                if v==x[1]: continue
                if ty in('*O','*F'): ty=f.vt[x[1]]='*'
                L.append(P+(f'{s.t(ty)} ' if x[1] not in dec else '')+f'{x[1]} = {v};'); dec.add(x[1])
            elif k=='s':
                l,t=s.lv(x[1],x[2],x[3],f); v,tv=s.e(x[4],f)
                L.append(P+f'{l} = {s.co(v,tv,t)};')
            elif k=='brk': L.append(P+'break;')
            elif k=='loop':
                for v in sorted(assigned(x[3])):
                    if v not in dec and v in f.predecl:
                        def fnd(b):
                            for q in b or ():
                                if q[0]=='=' and q[1]==v: return q
                                for z in ([q[2],q[3]] if q[0]=='if' else [q[3]] if q[0]=='loop' else []):
                                    g=fnd(z)
                                    if g: return g
                        s.body([fnd(x[3])],f,0,set());L.append(P+f'{s.t(f.vt[v])} {v};');dec.add(v)
                if x[1]=='count':
                    c,ct=s.e(x[2],f,9);L.append(P+f'for (int {x[4]} = 0; {x[4]} < {s.co(c,ct,"int")}; ++{x[4]}) {{')
                elif x[1]=='while': L.append(P+f'while ({s.c(x[2],f)}) {{')
                else: L.append(P+'do {')
                d2=set(dec);L+=s.body(x[3],f,ind+1,d2)
                L.append(P+(f'}} while ({s.c(x[2],f)});' if x[1]=='do' else '}'))
            elif k=='chain':
                L.append(P+' = '.join(s.lv(z[1],z[2],z[3],f)[0] for z in x[1])+' = '+s.e(x[2],f)[0]+';')
            elif k=='sx':
                z=N('ldx',x[3],[x[1],x[2]],None);l,t=s.e(z,f);v,tv=s.e(x[4],f);L.append(P+f'{l} = {s.co(v,tv,t)};')
            elif k=='g':
                if x[1] in s.T.addr: l,t=s.both(x[1],x[2])
                else: s.needg.add(('G',x[1]));l,t=s.gname(x[1]),s.gtype(x[1])
                v,tv=s.e(x[3],f);L.append(P+f'{l} = {s.co(v,tv,t)};')
            elif k=='e': L.append(P+s.e(x[1],f)[0]+';')
            elif k=='?':
                if not f.used[x[2]]: L.append(P+s.e(x[1],f)[0]+';')
            elif k=='r':
                if x[1] is None:
                    if not(top and n==len(B)-1): L.append(P+'return;')
                else: v,t=s.e(x[1],f);L.append(P+f'return {s.co(v,t,f.rt(s))};')
            elif k=='sw':
                for v in sorted(set().union(*[assigned(q[1]) for q in x[2]])):
                    if v not in dec and any(q[0]=='=' and q[1]==v for z in x[2] for q in z[1]) and re.search(r'[rf]\d+$',v):
                        s.body([q for z in x[2] for q in z[1] if q[0]=='=' and q[1]==v][:1],f,0,set()); L.append(P+f'{s.t(f.vt[v])} {v};');dec.add(v)
                xx,tt=s.e(x[1],f);L.append(P+f'switch ({s.co(xx,tt,"int")}) {{')
                for vs,b,r in x[2]:
                    for v in vs or (): L.append(P+f'    case {v}:')
                    if vs is None: L.append(P+'    default:')
                    L[-1]+=' {';L+=s.body(b,f,ind+2,set(dec),False)
                    if not(b and b[-1][0]=='r'): L.append(P+'        break;')
                    L.append(P+'    }')
                L.append(P+'}')
            elif k=='if':
                for v in sorted(assigned(x[2])|assigned(x[3])):
                    if v not in dec and any(q[0]=='=' and q[1]==v for q in (x[2] or [])+(x[3] or [])) and v.count('r')+v.count('f') and re.search(r'[rf]\d+$',v) and v in f.vars:
                        s.body([q for q in (x[2] or [])+(x[3] or []) if q[0]=='=' and q[1]==v][:1],f,0,set()); L.append(P+f'{s.t(f.vt[v])} {v};');dec.add(v)
                a,b=x[2],x[3]; c=x[1]
                if not a and b: a,b=b,None;c=f.neg(c)
                if not a: continue
                L.append(P+f'if ({s.c(c,f)}) {{'); 
                L+=s.body(a,f,ind+1,set(dec),top and n==len(B)-1);
                if b:
                    if a[-1][0]=='r' : L.append(P+'}');L+=s.body(b,f,ind,dec,top and n==len(B)-1)
                    else: L.append(P+'} else {');L+=s.body(b,f,ind+1,set(dec),top and n==len(B)-1);L.append(P+'}')
                else: L.append(P+'}')
        return L
    def func(s,f,B):
        f.vt={}
        ps=', '.join(s.t(f.ptype(r,s))+(' ' if not s.t(f.ptype(r,s)).endswith('*') else ' ')+f.pname(r) for r in f.params)
        L=s.body(tidy(B) if f.o.get('tidy',1) else B,f,1,set(),True)
        for r in f.params:
            t=f.ptype(r,s)
            if len(t)>1 and t[0]=='*': s.need.add(t[1:])
        L=[f'    {s.name(f"K@{f.n}@{a}")} local{a};' for a in sorted(f.usedloc)]+L
        for a in f.usedloc: s.need.add(f'K@{f.n}@{a}')
        return f'{s.t(f.rt(s))} {s.sym(f.n)}({ps}) {{\n'+''.join(l+'\n' for l in L)+'}\n'
    # --- declarations
    def structs(s):
        s.inl=[];done={};out=[];todo=set(s.need);names=set()
        while todo:
            i=todo.pop()
            if i in done or i in('O','F','C') : continue
            done[i]=1;F=s.T.f.get(i,{}); v=s.vt(i); 
            def fields(lo,hi):
                E=s.T.emb.get(i,{});L=[];p=lo;xs=sorted({o for o in F if lo<=o<hi and F[o] and 'vtab' not in F[o] and s.T.canon(i,o)==(i,o)}|{o for o in E if lo<=o<hi})
                for o in xs:
                    if o in E:
                        if o<p: L.append(('clash',o));continue
                        if o>p: L.append(f'    char unknown{p}[{o-p}];')
                        todo.add(f'{i}_e{o}');s.T.size[f'{i}_e{o}']=E[o];L.append(f'    {s.name(f"{i}_e{o}")} field{o};');p=o+E[o];continue
                    t=s.ftype(i,o); 
                    if o<p: L.append(('clash',o));continue
                    if o>p: L.append(f'    char unknown{p}[{o-p}];')
                    ks=[k for k in F[o] if k!='obj']; base=t if t[0]!='*' else 'int'
                    alt=[k for k in ks if not(k==base or {k,base}<={'uchar','char'} or {k,base}<={'short','ushort'} or {k,base}<={'int','uint'})]
                    if t[0]=='*' and len(t)>1: todo.add(t[1:]) 
                    d=f'char field{o}[4]' if t=='obj' else f'{s.t(t)} field{o}'
                    n=4 if t[0]=='*' else SZ[t]
                    nx=[z for z in xs if z>o]
                    if t=='obj' and nx and nx[0]<o+4: d=f'char field{o}[{nx[0]-o}]';n=nx[0]-o
                    if alt:
                        U={'float':'f','int':'i','short':'s','ushort':'s','uchar':'b','char':'b'}
                        d='union { '+d+'; '+' '.join(f'{CT[k]} field{o}{U[k]};' for k in dict((U[k],k) for k in alt).values())+' }'; n=max([n]+[SZ[k] for k in alt])
                    L.append(f'    {d};');p=o+n
                return [x for x in L if not isinstance(x,tuple)],p
            nm=s.name(i);MB=[]
            for n_,(t_,p_,b_) in enumerate(s.parts.get(i,[])):
                c_='' if t_=='void' else ' const'
                MB.append(f'    {s.t(t_)} Do{nm}{n_}({p_}){c_};');s.inl.append(f'inline {s.t(t_)} {nm}::Do{nm}{n_}({p_}){c_} {{\n    {b_}\n}}')
            for n_,b_ in enumerate(s.tests.get(i,[])): MB.append(f'    bool Test{nm}{n_}() const;');s.inl.append(f'inline bool {nm}::Test{nm}{n_}() const {{\n    {b_}\n}}')
            for q,qo,o2,t2,d2,tg in sorted(s.memb):
                if q!=i: continue
                if not tg and f'    int HasNo{qo}() const;' not in MB: MB.append(f'    int HasNo{qo}() const;');s.inl.append(f'inline int {nm}::HasNo{qo}() const {{ return field{qo} == 0; }}')
                MB.append(f'    {t2} Get{qo}_{o2}{tg}() const;')
                s.inl.append(f'inline {t2} {nm}::Get{qo}_{o2}{tg}() const {{ return '+(f'field{qo} ? field{qo}->field{o2} : {d2}' if tg else f'HasNo{qo}() ? {d2} : field{qo}->field{o2}')+'; }')
            if v is None:
                L,p=fields(0,1<<20)
                z=s.T.size.get(i)
                if z and p<z: L.append(f'    char unknown{p}[{z-p}];')
                out.append(f'struct {nm} {{\n'+'\n'.join((L or ['    int field0;'])+MB)+'\n};\n')
            else:
                L,p=fields(0,v)
                if p<v: L.append(f'    char unknown{p}[{v-p}];')
                sl=sorted(k[2] for k in s.T.slotn if k[0]==i); M=[]
                for k in range(1,(max(sl) if sl else 0)+1):
                    key=(i,'v',k); q=s.T.slotn.get((i,v,k))
                    if q:
                        rs=max(q.items(),key=lambda z:(z[1],len(z[0])))[0]
                        todo|={z[1:] for z in [s.ptype(key,r) for r in rs]+[s.rtype(key)] if len(z)>1 and z[0]=='*'}
                        M.append(f'    virtual {s.t(s.rtype(key))} Slot{k}({", ".join(s.t(s.ptype(key,r)) if s.ptype(key,r) not in ("*O","*F") else "void*" for r in rs)});')
                    else: M.append(f'    virtual void Slot{k}();')
                L2,_=fields(v+4,1<<20)
                out.append(f'struct {nm}Base {{\n'+'\n'.join(L+M)+'\n};\n'+f'struct {nm} : {nm}Base {{\n'+'\n'.join(L2+MB)+'\n};\n')
        return ''.join(f'struct {s.name(i)};\n' for i in sorted(done))+'\n'+'\n'.join(ordered(out))
    def decls(s):
        L=[]
        for a,g in sorted(s.needg):
            if a=='A': 
                L.append(f'extern {s.name("A_"+g)} {s.sym(g)};');s.need.add('A_'+g)
            else: L.append(f'extern {s.t(s.gtype(g))} {s.sym(g)};')
        # an address and a value of one symbol: only one declaration
        seen={};R=[]
        for l in L:
            g=l.split()[-1]
            if g in seen: continue
            seen[g]=1;R.append(l)
        for fn in sorted(s.needf):
            if fn in s.fns:
                f=s.fns[fn];rs=f.params;t=f.rt(s)
            else:
                rs=[r for r in ARGS if r in s.T.gsig.get(fn,())];t=s.rtype(fn)
                g=[int(x[1:]) for x in rs if x[0]=='r'];h=[int(x[1:]) for x in rs if x[0]=='f']
                rs=(['r%d'%k for k in range(3,max(g)+1)] if g else [])+(['f%d'%k for k in range(1,max(h)+1)] if h else [])
            va=s.T.par.get(fn,{}).get('...')
            if va and fn not in s.fns: rs=[r for r in rs if sum(s.T.par[fn][r].values())>=va[1]]
            ps=[]
            for r in rs:
                q=s.ptype(fn,r)
                if q in('*O','*F'): q='*'
                if len(q)>1 and q[0]=='*': s.need.add(q[1:])
                ps.append(s.t(q))
            if '...' in s.T.par.get(fn,{}): ps.append('...')
            if len(t)>1 and t[0]=='*': s.need.add(t[1:])
            R.append(f'{s.t(t)} {s.sym(fn)}({", ".join(ps)});')
        return R
def pname(f,r):
    if r==f.selfreg: return 'self'
    return ('argument%d'%(int(r[1:])-3) if r[0]=='r' else 'number%d'%int(r[1:]))
def ptype(f,r,s):
    if r==f.selfreg: return '*S'
    if r[0]=='f': return 'float'
    i=f'P_{f.n}_{r}'
    if s.T.f.get(i): return '*'+i
    c=s.T.par[f.n][r]; P=[t for t in c if isinstance(t,str) and t[0]=='*']
    if not P: return 'int'
    Q={t for t in P if t not in('*','*O','*F')}
    return P[0] if len(P)==1 and len(Q)==1 else '*'
Fn.pname=pname;Fn.ptype=ptype
Fn.rt=lambda f,s:{'i':'int','f':'float','v':'void'}[f.ret]

def grouped(B,f):
    """gathers the stores into one embedded object, up to the next call or branch"""
    R=[];seg=[]
    def flush():
        parts={x[1].a[1]:x[1] for x in seg if x[0]=='s' and x[1].k=='part'}
        G=defaultdict(list);out=[]
        for x in seg:
            if x[0]=='s' and parts:
                if x[1].k=='part': k=x[1].a[1]
                else:
                    k=None
                    try: i,o=f.sid(x[1]);k,d=f.T.canon(i,o+x[2])
                    except Bail: pass
                    if k in parts: x=('s',parts[k],d)+x[3:]
                    else: k=None
                if k:
                    if G[k]: out[G[k][0]]=None;G[k][0]=len(out)
                    else: G[k].append(len(out))
                    G[k].append(x);out.append(('part',G[k]));continue
            out.append(x)
        for x in out:
            if x is None: continue
            if x[0]=='part':
                g=x[1][1:];o=f.o.get('ord')
                if o: g=sorted(g,key=lambda z:z[2],reverse=o==2)
                x=('part',g)
            R.append(x)
        seg.clear()
    for x in B:
        if x[0] in('s','g'): seg.append(x)
        else: flush();R.append(x)
    flush();return R

def ordered(out):
    """structs in an order that defines an embedded struct before the one that holds it"""
    name={re.match(r'struct (\w+?)(Base)? \{',x)[1]:x for x in out};done=[];seen=set()
    def add(n):
        if n in seen: return
        seen.add(n)
        for d in re.findall(r'(?m)^    (\w+) field\d+;',name[n]):
            if d in name: add(d)
        done.append(name[n])
    for n in sorted(name,key=lambda n:('Base {' in name[n][:80],len(name[n]))): add(n)
    return done
