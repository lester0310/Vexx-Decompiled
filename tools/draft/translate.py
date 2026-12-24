"""Runs a function symbolically and builds a statement tree; also makes the small variations for the search."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from retail import *
SIG,RETK=world()
SLOT=608
OPP={'<':'>=','>=':'<','>':'<=','<=':'>','==':'!=','!=':'=='}
IDENT=re.compile(r'[A-Za-z_]\w*$')
class Types:
    """what is known about the memory of a unit: struct id -> offset -> Counter of kinds"""
    def __init__(s): s.f=defaultdict(lambda:defaultdict(Counter)); s.ptr={}; s.glob=defaultdict(Counter); s.ext={}; s.slots={}; s.slotn=defaultdict(Counter);s.gsig=defaultdict(set);s.size={};s.step={};s.addr=set();s.emb=defaultdict(dict);s.ops=set();s.ren={};s.par=defaultdict(lambda:defaultdict(Counter))
    def canon(s,i,o):
        """struct and offset after the step into embedded objects"""
        for off,size in sorted(s.emb.get(i,{}).items()):
            if off<=o<off+size: return s.canon(f'{i}_e{off}',o-off)
        return i,o
    def grow(s,ie,end):
        m=re.match(r'(.*)_e(-?\d+)$',ie)
        if m and end>s.emb[m[1]].get(int(m[2]),0): s.emb[m[1]][int(m[2])]=end
class Fn:
    def __init__(s,name,code,T,selfs,opts):
        s.n=name;s.c=code;s.T=T;s.vsid={};s.selfs=selfs;s.o=opts;s.mat=set();s.unit=None
    # --- types
    def sid(s,e):
        """struct id behind a pointer expression, and offset"""
        if e.k=='addk':
            i,o=s.sid(e.a[0]);return i,o+e.a[1]
        if e.k=='param': return ('S' if e.a[0]==s.selfreg else f'P_{s.n}_{e.a[0]}'),0
        if e.k=='ld':
            i,o=s.sid(e.a[0]);i,o=s.T.canon(i,o+e.a[1]); return f'{i}_{o}',0
        if e.k=='part': return e.a[1],0
        if e.k=='call': return 'R_'+str(e.a[0]),0
        if e.k=='var': return e.a[1] if len(e.a)>1 and e.a[1] else (_ for _ in ()).throw(Bail('var pointer')),0
        if e.k=='gld': return 'G_'+e.a[0],0
        if e.k=='gaddr': return 'A_'+e.a[0],0
        if e.k=='saddr': return s.stk(e.a[0])
        if e.k=='this': return e.a[0],0
        if e.k=='ldx': return s.sid(e.a[0])[0]+'_x%d'%s.sid(e.a[0])[1],0
        if e.k=='sel':
            for z in e.a[1:]:
                if z.k!='c': return s.sid(z)
        raise Bail('pointer from '+e.k)
    def frame(s):
        s.F=0;sv=[]
        seen=set()
        for i in s.c:
            if i.m=='stwu' and i.o[1].endswith('(r1)') and i.o[0]=='r1': s.F=-mem(i.o[1])[0]
            if i.m in('stmw','stw','stfd') and i.o[1].endswith('(r1)') and i.o[0]!='r0' and int(i.o[0][1:])>=14 and i.o[0] not in seen: sv.append(mem(i.o[1])[0])
            seen|=defs(i)
        s.lo=min(sv) if sv else s.F
        A=sorted({int(i.o[2]) for i in s.c if i.m=='addi' and i.o[1]=='r1' and i.o[0]!='r1'})
        for i in s.c:
            if (i.m in LOADS or i.m in STORES) and i.o[1].endswith('(r1)'):
                o=mem(i.o[1])[0]
                if 8<=o<s.lo and not any(a<=o for a in A): A=sorted(set(A)|{o})
        s.objs=[a for a in A if 8<=a<s.lo]; s.usedloc=set()
    def stk(s,o):
        c=[a for a in s.objs if a<=o]
        if not c or o>=s.lo: raise Bail('stack')
        a=c[-1];n=[x for x in s.objs if x>a];i=f'K@{s.n}@{a}';s.T.size[i]=(n[0] if n else s.lo)-a;s.usedloc.add(a);return i,o-a
    def run(s):
        for _ in range(12):
            m=len(s.mat); out=s.once();s.B=out
            if len(s.mat)==m: return out
        raise Bail('unstable')
    def once(s):
        s.frame();c=s.c;s.work=6*len(c)+200;s.ix={i.a:n for n,i in enumerate(c)};s.S=flow(c)
        s.loops={};s.wloops={};s.ctx=[];s.ld=set()
        for n,x in enumerate(s.S):
            for t in list(x):
                if t<=n:
                    m=c[n].m
                    if m in('b','bl') or m.endswith('lr'): raise Bail('loop b')
                    if t in s.loops: raise Bail('loop twice')
                    x.remove(t)
                    ent=[a for a in range(len(c)) if any(t<y<=n for y in s.S[a]) and not t<=a<=n]
                    if t and c[t-1].m=='b' and c[t-1].t in s.ix and t<s.ix[c[t-1].t]<=n and ent==[t-1]: s.wloops[t-1]=(t,s.ix[c[t-1].t],n)
                    elif ent: raise Bail('loop entry')
                    else: s.loops[t]=n
        sig=dict((i.r[1],SIG.get(i.r[1],())) for i in c if i.m=='bl' and i.r)
        L0=livein(c,sig)
        # dead writes of argument registers belong to the next call
        s.extra=defaultdict(set)
        for n,i in enumerate(c):
            for d in (defs(i) if not i.m.endswith('.') else ()):
                if d in ARGS and (d!='r3' or i.m[0]!='b') and not any(d in L0[x] for x in s.S[n]):
                    st=list(s.S[n]);seen=set()
                    while st:
                        x=st.pop()
                        if x in seen: continue
                        seen.add(x)
                        if c[x].m in('bl','blrl','bctrl'):
                            if not(c[x].m!='bl' and d=='r3'): s.extra[x].add(d)
                            continue
                        if d in defs(c[x]): continue
                        st+=s.S[x]
        for n,i in enumerate(c):
            if i.m=='bl' and i.r: s.T.gsig[i.r[1]]|=set(sig[i.r[1]])|s.extra[n];sig[i.r[1]]=tuple(s.T.gsig[i.r[1]])
            if i.m=='bl' and i.r and s.extra[n]: sig[i.r[1]]=tuple(x for x in ARGS if x in set(sig[i.r[1]])|s.extra[n])
        s.sig=sig
        # result
        s.ret=s.retkind()
        s.L=livein(c,sig,frozenset({'i':['r3'],'f':['f1'],'v':[]}[s.ret]))
        for n,i in enumerate(c):
            if i.m=='blrl':
                pass
        entry=s.L[0]
        params=[x for x in ARGS if x in entry or x in s.T.gsig.get(s.n,())]
        g=[int(x[1:]) for x in params if x[0]=='r'];g=['r%d'%k for k in range(3,max(g)+1)] if g else []
        h=[int(x[1:]) for x in params if x[0]=='f'];params=g+(['f%d'%k for k in range(1,max(h)+1)] if h else [])
        s.selfreg='r3' if s.selfs(s.n) else None
        reg={}
        for x in ARGS: reg[x]=N('param','int' if x[0]=='r' else 'float',[x],x)
        s.params=params;s.predecl=set();s.vars={};s.saved=set();s.ep=0;s.stm=0;s.used=Counter()
        st={'reg':reg,'cr':{},'lr':None,'ca':None}
        body=[];end=s.walk(0,st,None,body)
        return body
    def retkind(s):
        k=RETK.get(s.n)
        S=s.S;c=s.c
        # last writer of r3 / f1 on a path to blr
        def last(reg):
            res=set()
            for n,i in enumerate(c):
                if i.m=='blr' or (i.m.endswith('lr') and i.m not in('blr','mtlr','mflr') and i.m[0]=='b'):
                    P=defaultdict(list)
                    for a,x in enumerate(S):
                        for b in x: P[b].append(a)
                    st=list(P[n]);seen=set()
                    if not st: res.add('param')
                    while st:
                        x=st.pop()
                        if x in seen: continue
                        seen.add(x)
                        if c[x].m in('bl','blrl','bctrl'): res.add('call:'+(RETK.get(c[x].r[1],'v') if c[x].r else 'v'));continue
                        if reg in defs(c[x]): res.add('set');continue
                        if x==0: res.add('param')
                        st+=P[x]
            return res
        a=last('r3');b=last('f1')
        # a value left in the result register that nothing reads is the result
        L=livein(c,s.sig);R0=set()
        for n,i in enumerate(c):
            for d in (defs(i)&{'r3','f1'} if not i.m.endswith('.') else ()):
                if any(d in L[x] for x in S[n]): continue
                st=list(S[n]);seen=set();hit=False
                while st:
                    x=st.pop()
                    if x in seen: continue
                    seen.add(x)
                    if c[x].m in('bl','blrl','bctrl') or d in defs(c[x]): continue
                    if c[x].m=='blr' or c[x].m[0]=='b' and c[x].m.endswith('lr'): hit=True;break
                    st+=S[x]
                if hit: R0.add(d)
        if 'f1' in R0: return 'f'
        if 'r3' in R0: return 'i'
        if k=='f': return 'f'
        if k=='i': return 'i'
        if a<={'set'} : return 'i'
        if b<={'set'} and b: return 'f'
        if 'set' in a and not any(x.startswith('call:v') for x in a): return 'i'
        return 'v'
    # --- values
    def val(s,st,x):
        v=st['reg'].get(x)
        if v is None: raise Bail('undefined '+x)
        return v
    def temp(s,e,key):
        """named local for a value that must be computed now"""
        n='value%x'%key if isinstance(key,int) else key
        s.vsid[n]=s.sid_or(e)
        s.vars[n]=e.t; s.stmts.append(('=',n,e)); return N('var',e.t,[n,s.sid_or(e)],n)
    def sid_or(s,e):
        try: return s.sid(e)[0] if s.sid(e)[1]==0 else None
        except Bail: return None
    def use(s,e):
        """checks that every load inside is still valid here"""
        def go(e):
            if e.k in('ld','ldx','gld','call','vcall','fcall') and e.ep is not None:
                if e.k in('call','vcall','fcall'):
                    s.used[e.key]+=1
                    if s.used[e.key]>1 or e.ep!=(s.ep,s.stm): s.mat.add(e.key)
                elif e.ep[0]!=s.ep or s.clob(e): s.mat.add(e.key)
            for x in e.a:
                if isinstance(x,N): go(x)
        go(e);return e
    def clob(s,e):
        for (n,f) in s.stores:
            if n>e.ep[1] and (f=='?' or e.k=='ldx' or f==s.where(e)): return True
        return False
    def where(s,e):
        if e.k=='gld': return ('G',e.a[0])
        if e.k=='ldx': return '?'
        try: i,o=s.sid(e.a[0]); return s.T.canon(i,o+e.a[1])
        except Bail: return None
    def field(s,base,off,kind):
        i,o=s.sid(base)
        if base.k=='part': s.T.grow(i,(o+off+4)&~3)
        i,o=s.T.canon(i,o+off); s.T.f[i][o][kind]+=1
    def setr(s,st,i,x,e,n):
        if i.a in s.mat and e.k in('ld','ldx','gld','call','vcall','fcall'): e=s.temp(e,i.a)
        st['reg'][x]=e
    def imm(s,x): return int(x,0)
    def alu(s,st,i,n):
        m=i.m;o=i.o;R=lambda k:s.val(st,o[k]);dot=m.endswith('.');b=m.rstrip('.')
        def put(e):
            st['reg'][o[0]]=e
            if dot: st['cr']['cr0']=(e,C(0),'i')
        I32=lambda v:v-(1<<32) if v>>31&1 else v
        if i.r and i.r[0].endswith('ADDR16_HA'): st['reg'][o[0]]=N('ha','int',[i.r[1]]);return
        if b=='li': return put(C(s.imm(o[1])))
        if b=='lis': return put(C(I32((s.imm(o[1])&0xFFFF)<<16)))
        if b=='mr':
            e=R(1); return put(e)
        if b=='fmr': st['reg'][o[0]]=R(1);return
        if b in('addi','addis','subi'):
            if i.r and i.r[0].endswith('ADDR16_LO'):
                h=R(1)
                if h.k!='ha': raise Bail('lo')
                return put(N('gaddr','*',[h.a[0]],h.a[0]))
            if o[1]=='r1':
                v=s.imm(o[2]);s.stk(v);return put(N('saddr','*',[v],v))
            v=s.imm(o[2]);v=v<<16 if b=='addis' else v; e=R(1)
            if e.k=='c': return put(C(I32((e.a[0]+v)&0xFFFFFFFF)))
            if e.k=='addk': return put(N('addk',e.t,[e.a[0],e.a[1]+v],None))
            if b=='addi' and s.o.get('emb') and e.k in('ld','param','call','var','addk') and s.base_of(n):
                try: ei,eo=s.sid(e)
                except Bail: ei=None
                if ei and eo+v>0 and not(e.k=='var' and e.a[0].startswith('item')) and not any('vtab' in s.T.f.get(ei,{}).get(q,()) for q in range(eo+v,eo+v+12)):
                    c=s.T.canon(ei,eo+v)
                    if c==(ei,eo+v) or c[1]==0:
                        ie=f'{ei}_e{eo+v}' if c==(ei,eo+v) else c[0]
                        return put(N('part','*',[N('addk',e.t,[e.a[0],e.a[1]+v] if e.k=='addk' else [e,v],None),ie],None))
            if e.k=='saddr': return put(N('saddr','*',[e.a[0]+v],e.a[0]+v))
            return put(N('addk',e.t,[e,v],None))
        if b in('ori','oris','xori','xoris','andi','andis','clrlwi','clrrwi','rlwinm','slwi','srwi','srawi'):
            e=R(1)
            if b in('ori','oris'):
                v=s.imm(o[2])<<(16 if b=='oris' else 0)
                if e.k=='c': return put(C(I32((e.a[0]|v)&0xFFFFFFFF)))
                return put(N('|','int',[e,C(v)]))
            if b in('xori','xoris'): return put(N('^','int',[e,C(s.imm(o[2])<<(16 if b=='xoris' else 0))]))
            if b in('andi','andis'): return put(N('&','int',[e,C(s.imm(o[2])<<(16 if b=='andis' else 0))]))
            if b=='slwi': return put(N('<<','int',[e,C(s.imm(o[2]))]))
            if b=='srwi': return put(N('>>','uint',[N('cast','uint',[e]),C(s.imm(o[2]))]))
            if b=='srawi': return put(N('>>','int',[e,C(s.imm(o[2]))]))
            if b=='clrlwi': sh_,mb,me=0,s.imm(o[2]),31
            elif b=='clrrwi': sh_,mb,me=0,0,31-s.imm(o[2])
            else: sh_,mb,me=map(s.imm,o[2:5])
            mask=0
            k=mb
            while True:
                mask|=1<<(31-k)
                if k==me: break
                k=(k+1)%32
            if sh_:
                if mask&((1<<sh_)-1)==0: e=N('<<','int',[e,C(sh_)])
                elif mask>>sh_==0 or mask<(1<<sh_): e=N('>>','uint',[N('cast','uint',[e]),C(32-sh_)])
                else: raise Bail('rlwinm')
            return put(N('&','int',[e,C(I32(mask) if bin(mask).count('1')>16 else mask)]))
        if b in('add','subf','mullw','divw','divwu','and','or','xor','andc','slw','srw','sraw','neg','mulli','nor','extsh','extsb'):
            if b=='mulli': return put(N('*','int',[R(1),C(s.imm(o[2]))]))
            if b=='neg': return put(N('neg','int',[R(1)]))
            if b=='extsh': return put(N('cast','short',[R(1)]))
            if b=='extsb': return put(N('cast','char',[R(1)]))
            x,y=R(1),R(2)
            if b=='subf': return put(N('-','int',[y,x]))
            if b=='nor': return put(N('~','int',[x]))
            if b=='andc': return put(N('&','int',[x,N('~','int',[y])]))
            if b in('divwu','srw'): x=N('cast','uint',[x])
            return put(N({'add':'+','mullw':'*','divw':'/','divwu':'/','and':'&','or':'|','xor':'^','slw':'<<','srw':'>>','sraw':'>>'}[b],'int',[x,y]))
        if b=='subfic':
            st['ca']=('fic',s.imm(o[2]),R(1),o[0]); st['reg'][o[0]]=N('bad','int',[]);return
        if b=='addic':
            e=R(1);v=s.imm(o[2]);r=N('addk',e.t,[e,v]);st['ca']=('ic',v,e,o[0]);return put(r)
        if b=='adde':
            ca=st['ca'];z=[x for x in o[1:] if ca and x!=ca[3]]
            if ca and ca[0]=='fic' and ca[1]==0:
                e=ca[2]
                if e.k=='^' and e.a[1].k=='c': return put(N('==','int',e.a))
                return put(N('==','int',[e,C(0)]))
            raise Bail('adde')
        if b=='subfe':
            ca=st['ca']
            if ca and ca[0]=='ic' and ca[1]==-1:
                e=ca[2]
                if e.k=='^' and e.a[1].k=='c': return put(N('!=','int',e.a))
                return put(N('!=','int',[e,C(0)]))
            raise Bail('subfe')
        F={'fadds':'+','fsubs':'-','fmuls':'*','fdivs':'/'}
        if b in F: st['reg'][o[0]]=N(F[b],'float',[R(1),R(2)]);return
        if b=='fneg': st['reg'][o[0]]=N('neg','float',[R(1)]);return
        if b=='fmadds': st['reg'][o[0]]=N('+','float',[N('*','float',[R(1),R(2)]),R(3)]);return
        if b=='fmsubs': st['reg'][o[0]]=N('-','float',[N('*','float',[R(1),R(2)]),R(3)]);return
        if b=='fnmsubs': st['reg'][o[0]]=N('-','float',[R(3),N('*','float',[R(1),R(2)])]);return
        raise Bail('op '+m)
    def base_of(s,n):
        """the address that instruction n makes is the base of a later access in the same block"""
        d=s.c[n].o[0]
        for j in s.c[n+1:]:
            if (j.m in LOADS or j.m in STORES) and j.o[1].endswith(f'({d})') and mem(j.o[1])[0]: return True
            if d in defs(j): return False
            if j.m in('b','blr','bl','blrl') and not(j.m in('bl','blrl') and int(d[1:])>13): return False
        return False
    def loadop(s,st,i,n):
        kind,sz=LOADS[i.m];d=i.o[0]
        off,b=(0,None) if False else mem(i.o[1])
        base=N('saddr','*',[off],off) if b=='r1' else s.val(st,b)
        if b=='r1': off=0
        if i.r and i.r[0].endswith('ADDR16_LO'):
            if base.k!='ha': raise Bail('lo base')
            sym=base.a[0]; m=re.search(r'([0-9A-F]{8})$',sym);sec,by=image(int(m[1],16),4) if m else (None,b'')
            if kind=='float' and sec=='.rodata': st['reg'][d]=N('c','float',[struct.unpack('>f',by)[0]]);return
            s.T.glob[sym][kind]+=1
            return s.setr(st,i,d,N('gld',kind,[sym],i.a,(s.ep,s.stm)),n)
        if base.k=='c': raise Bail('absolute')
        e=N('ld',kind,[base,off],i.a,(s.ep,s.stm))
        try: s.field(base,off,kind)
        except Bail:
            raise
        s.setr(st,i,d,e,n)
    def call(s,st,i,n):
        reg=st['reg'];c=s.c
        def args(rs):
            r=[]
            for x in rs:
                v=s.use(s.val(st,x))
                if v.k=='sel' and s.o.get('loc',1):
                    nm='choice%x%s'%(i.a,x);s.vars[nm]=v.t;s.stmts.append(('=',nm,v));v=N('var',v.t,[nm,None],nm)
                r.append(v)
            return r
        if i.m=='bl':
            if not i.r: raise Bail('local call')
            f=i.r[1]; rs=[x for x in ARGS if x in set(s.sig.get(f,()))]
            # no holes
            g=[x for x in rs if x[0]=='r']
            if g:
                top=max(int(x[1:]) for x in g); rs=['r%d'%k for k in range(3,top+1)]+[x for x in rs if x[0]=='f']
            f_=[x for x in rs if x[0]=='f']
            if f_: rs=[x for x in rs if x[0]=='r']+['f%d'%k for k in range(1,max(int(x[1:]) for x in f_)+1)]
            va=c[n-1].m=='crclr' or c[n-2].m=='crclr'
            if va:
                k=[x for x in rs if x in reg and (x=='r3' or x in s.extra[n] or c[n-1].m!='crclr' and x in SIG.get(f,()))];rs=[]
                for x in ARGS[:8]:
                    if x in k: rs.append(x)
                    else: break
                rs+=[x for x in k if x[0]=='f']
            a=args(rs); e=N('call','int',[f]+a,i.a); e.pr=(rs,va); fk=f
        else:
            lr=st['lr']
            t=reg.get('r3')
            if lr and lr.k in('ld','gld') and not(t and t.k=='+'):
                g=[int(x[1:]) for x in s.extra[n]|({'r3'} if t is not None and any('r3' in defs(z) for z in c[:n]) else set()) if x[0]=='r'];rs=['r%d'%k for k in range(3,max(g)+1)] if g else []
                h=[int(x[1:]) for x in s.extra[n] if x[0]=='f'];rs+=['f%d'%k for k in range(1,max(h)+1)] if h else []
                s.use(lr);e=N('fcall','int',[lr]+args(rs),i.a);e.pr=(rs,False);return s.done(st,i,n,e,('fp',s.n,i.a))
            if not(lr and lr.k=='ld' and lr.a[0].k=='ld' and t and t.k=='+'): raise Bail('indirect call')
            vt=lr.a[0]; off=lr.a[1]-4
            ob,dl=t.a if t.a[1].k=='ld' and t.a[1].t=='short' else (t.a[1],t.a[0])
            if not(dl.k=='ld' and dl.a[1]==off and dl.a[0].same(vt) and vt.a[0].same(ob) and off%8==0): raise Bail('indirect shape')
            sid,_o=s.sid(ob)
            if _o: raise Bail('inner object')
            s.T.f[sid][vt.a[1]]['vtab']+=100
            xs=set(s.extra[n]); g=[int(x[1:]) for x in xs if x[0]=='r'];rs=['r%d'%k for k in range(4,max(g)+1)] if g else []
            ff=[int(x[1:]) for x in xs if x[0]=='f']; rs+=['f%d'%k for k in range(1,max(ff)+1)] if ff else []
            key=(sid,vt.a[1],off//8)
            s.T.slotn[key][tuple(rs)]+=1
            best=max(s.T.slotn[key].items(),key=lambda q:(q[1],len(q[0])))[0]
            a=args(rs);s.use(ob);e=N('vcall','int',[off//8,ob]+a,i.a);e.pr=(rs,False);fk=key
        return s.done(st,i,n,e,fk)
    def done(s,st,i,n,e,fk):
        reg=st['reg'];c=s.c
        nxt=s.L[n+1] if n+1<len(c) else set()
        res='float' if 'f1' in nxt else 'int' if 'r3' in nxt else 'void'
        # a tail call whose value the function returns
        e.t=res
        s.T.ext.setdefault(fk,Counter())[res]+=1
        for x in VOL: reg.pop(x,None)
        st['cr']={};s.ep+=1;s.stm+=1
        if res=='void': s.stmts.append(('e',e))
        else:
            e.ep=(s.ep,s.stm)
            if i.a in s.mat: v=s.temp(e,i.a)
            else:
                v=e; s.stmts.append(('?',e,i.a))
            reg['f1' if res=='float' else 'r3']=v
    def step(s,st,n):
        i=s.c[n];m=i.m;o=i.o
        if (m in LOADS or m in STORES) and o[1].endswith('(r1)') and 8<=mem(o[1])[0]<s.lo:
            if m in LOADS: return s.loadop(st,i,n)
            kind,sz=STORES[m];off=mem(o[1])[0];v=s.use(s.val(st,o[0]))
            if v.k in('bad','lr','ha'): raise Bail('value')
            w=s.stk(off);s.T.f[w[0]][w[1]][kind]+=1;s.stm+=1;s.stores.append((s.stm,w));s.stmts.append(('s',N('saddr','*',[off],off),0,kind,v));return
        if m=='addi' and o[1]=='r1' and o[0]!='r1': return s.alu(st,i,n)
        if m in('mtctr','stwu','mflr','stmw','lmw','mtlr','stfd','lfd','nop','crclr') or (o and o[0]=='r1') or (m=='stw' and o[1].endswith('(r1)')) or (m=='lwz' and o[1].endswith('(r1)')):
            if m=='mtctr': st['ctr']=s.val(st,o[0])
            if m=='mtlr' and o[0] in st['reg']: st['lr']=st['reg'][o[0]]
            if m=='mflr': st['reg']['r0']=N('lr','int',[])
            if m in('stw','stwu') and o[1].endswith('(r1)') and m=='stw':
                v=st['reg'].get(o[0])
                if o[0]!='r0' and int(o[0][1:])<14 or (v is not None and o[0]=='r0' and v.k!='lr'): raise Bail('stack')
            if m=='stwu' and o[1] and not o[1].endswith('(r1)'): raise Bail('update')
            if m=='lwz' and int(o[0][1:])<14 and o[0]!='r0': raise Bail('stack load')
            if m in('stfd','lfd') and int(o[0][1:])<14: raise Bail('stack')
            return
        if m in LOADS: return s.loadop(st,i,n)
        if m in STORES:
            kind,sz=STORES[m]
            off,b=mem(o[1])
            v=s.use(s.val(st,o[0])); base=N('saddr','*',[0],0) if b=='r1' else s.val(st,b)
            if v.k in('bad','lr','ha'): raise Bail('value')
            s.use(base)
            if i.r:
                if base.k!='ha': raise Bail('lo base')
                s.T.glob[base.a[0]][kind]+=1; s.stm+=1; s.stores.append((s.stm,('G',base.a[0]))); s.stmts.append(('g',base.a[0],kind,v)); return
            s.field(base,off,kind); w=s.sid(base); s.stm+=1; s.stores.append((s.stm,s.T.canon(w[0],w[1]+off)))
            s.stmts.append(('s',base,off,kind,v));return
        if m in('cmpwi','cmplwi','cmpw','cmplw','fcmpu'):
            cr=o[0] if o[0].startswith('cr') else 'cr0'; q=o[1:] if o[0].startswith('cr') else o
            x=s.val(st,q[0]);y=s.val(st,q[1]) if m in('cmpw','cmplw','fcmpu') else C(s.imm(q[1]))
            st['cr'][cr]=(x,y,'f' if m=='fcmpu' else 'u' if 'l' in m[3:] else 'i');return
        if m=='cror':
            if o[:3]==['so','eq','gt']: st['so']='>='
            elif o[:3]==['so','eq','lt']: st['so']='<='
            else: raise Bail('cror')
            return
        if m=='mfcr': st['reg'][o[0]]=N('cr','int',[dict(st['cr'])]);return
        if m=='rlwinm' and o[1] in st['reg'] and st['reg'][o[1]].k=='cr':
            if o[3:5]!=['31','31']: raise Bail('mfcr')
            b=(int(o[2])-1)%32;x,y,t=st['reg'][o[1]].a[0]['cr%d'%(b//4)]
            if b%4==3: raise Bail('mfcr')
            if t=='u': x=N('cast','uint',[x])
            st['reg'][o[0]]=N(['<','>','=='][b%4],'int',[x,y]);return
        if m=='mcrf':
            st['cr'][o[0]]=st['cr'][o[1]];return
        if m in('lwzx','lhzx','lhax','lbzx','lfsx'):
            kind=LOADS[m[:-1]][0];x,y=s.val(st,o[1]),s.val(st,o[2])
            if y.k not in('<<','*','&') and x.k in('<<','*','&'): x,y=y,x
            return s.setr(st,i,o[0],N('ldx',kind,[x,y],i.a,(s.ep,s.stm)),n)
        if m in('stwx','sthx','stbx','stfsx'):
            kind=STORES[m[:-1]][0];v=s.use(s.val(st,o[0]));x,y=s.val(st,o[1]),s.val(st,o[2]);s.use(x);s.use(y)
            if y.k not in('<<','*','&') and x.k in('<<','*','&'): x,y=y,x
            s.stm+=1;s.stores.append((s.stm,'?'));s.stmts.append(('sx',x,y,kind,v));return
        if m in('bl','blrl'): return s.call(st,i,n)
        return s.alu(st,i,n)
    stores=()
    def cond(s,st,i):
        """condition under which the branch is taken"""
        m=i.m;cr=i.o[0] if i.o and i.o[0].startswith('cr') else 'cr0'
        k=re.sub('lr$','',m)
        if k in('bso','bns'):
            x,y,t=st['cr']['cr0'];op=st['so'];neg=k=='bns'
        else:
            op,neg={'beq':('==',0),'bne':('!=',0),'blt':('<',0),'bge':('<',1),'bgt':('>',0),'ble':('>',1)}.get(k,(None,0))
            if op is None or cr not in st['cr']: raise Bail('branch '+m)
            x,y,t=st['cr'][cr]
        s.use(x);s.use(y)
        if x.k in('bad','ha','cr') : raise Bail('cond')
        if t=='u': x=N('cast','uint',[x]);
        e=N(op,'int',[x,y])
        if neg:
            e=N('!','int',[e]) if t=='f' else N(OPP[op],'int',[x,y])
        return e
    def neg(s,e):
        if e.k=='!': return e.a[0]
        if e.k in('&&','||'): return N('||' if e.k=='&&' else '&&','int',[s.neg(x) for x in e.a])
        if e.k in OPP and e.a[0].t!='float' and e.a[1].t!='float': return N(OPP[e.k],e.t,e.a)
        if e.k in('==','!='): return N(OPP[e.k],e.t,e.a)
        return N('!','int',[e])
    def reach(s,n):
        r=set();q=[n]
        while q:
            x=q.pop()
            if x in r: continue
            r.add(x);q+=s.S[x]
        return r
    def join(s,a,b,stop):
        A=s.reach(a);B=s.reach(b);J=sorted(A&B)
        return J[0] if J else None
    def walk(s,n,st,stop,out):
        s.stmts=out
        if not isinstance(s.stores,list) or n==0: s.stores=[]
        while True:
            s.work-=1
            if s.work<0: raise Bail('too many paths')
            if n==stop: return st
            if n in s.loops and n not in s.ld: st,n=s.loop(st,n,out);continue
            if n in s.wloops: st,n=s.wloop(st,n,out);continue
            if n>=len(s.c): raise Bail('fell off')
            i=s.c[n];m=i.m
            if m=='blr':
                s.doret(st,out);return None
            if m=='b' and s.ctx and i.t in s.ix and not s.ctx[-1][0]<=s.ix[i.t]<=s.ctx[-1][1]:
                s.brk(st,s.ix[i.t],out);return None
            if m=='b':
                if i.t is None or i.t not in s.ix: raise Bail('tail')
                n=s.ix[i.t];continue
            if m=='cmpwi' and s.o.get('sw',1):
                r=s.switch(st,n,stop,out)
                if r:
                    st,n=r
                    if st is None: return None
                    continue
            if m[0]=='b' and m not in('bl','blrl'):
                if s.conv(st,n): n+=2;continue
                if m.endswith('lr'):
                    c=s.cond(st,i);t=[];s.stmts=t;s.doret(st,t);s.stmts=out;out.append(('if',c,t,None));n+=1;continue
                if m=='bdnz': raise Bail('bdnz')
                if s.ctx and not s.ctx[-1][0]<=s.ix[i.t]<=s.ctx[-1][1]:
                    c=s.cond(st,i);t=[];T=s.ix[i.t]
                    s.brk(st,T,t);s.stmts=out;out.append(('if',c,t,None));n+=1;continue
                # chain of tests with one target
                c=s.cond(st,i);T=s.ix[i.t];f=n+1;ta=c
                while True:
                    # next block only a test with the same target (or falling into it)
                    k=f;q=dict(reg=dict(st['reg']),cr=dict(st['cr']),lr=st['lr'],ca=st['ca'],so=st.get('so'));tmp=[];sv=(s.stmts,s.ep,s.stm);s.stmts=tmp;ok=True
                    if k==T: break
                    try:
                        while k<T:
                            if s.c[k].m[0]!='b': s.step(q,k);k+=1
                            elif s.conv(q,k): k+=2
                            else: break
                    except Bail: ok=False
                    s.stmts,s.ep,s.stm=sv
                    j=s.c[k]
                    ent=sum(1 for x in range(len(s.c)) if f in s.S[x])
                    if not ok or tmp or k>=T or ent!=1 or j.m in('b','bl','blrl','blr','bdnz') or j.m.endswith('lr') or j.t is None: break
                    T2=s.ix[j.t]
                    # values computed on the way must not be needed later
                    df=set()
                    for z in range(f,k): df|=defs(s.c[z])
                    if T2==T and not(df&(s.L[T]|s.L[k+1])):
                        ta=N('||','int',[ta,s.cond(q,j)]);f=k+1;st2=q;st=dict(q);continue
                    if k+1==T and not(df&(s.L[T]|s.L[T2])):
                        # a taken -> T, second test skips T: if(!a && b2) goto T2 else T
                        c2=s.cond(q,j); ta=N('&&','int',[s.neg(ta),c2]); f=T;T=T2;st=dict(q);continue
                    break
                J=s.join(f,T,stop)
                e=s.neg(ta)
                a,b=[],[]
                cp=lambda:dict(reg=dict(st['reg']),cr=dict(st['cr']),lr=st['lr'],ca=st['ca'],so=st.get('so'))
                e0,m0,s0=s.ep,s.stm,len(s.stores)
                s1=s.walk(f,cp(),J,a); e1,m1=s.ep,s.stm
                s.ep,s.stm=e0,m0
                s2=s.walk(T,cp(),J,b) if T!=J else cp(); 
                s.stmts=out
                if s.ep!=e0 or e1!=e0: s.ep=max(s.ep,e1)+1
                s.stm=max(s.stm,m1)+1
                if J is None:
                    if s1 is not None or s2 is not None: raise Bail('join')
                    out.append(('if',e,a,b));return None
                live=s.L[J]
                if s1 is None or s2 is None:
                    out.append(('if',e,a,b)); st=s1 or s2;n=J;continue
                new=cp();new['cr']={};new['lr']=None;pre=[]
                for r in sorted(set(s1['reg'])|set(s2['reg'])):
                    x,y,p=s1['reg'].get(r),s2['reg'].get(r),st['reg'].get(r)
                    if r not in live: new['reg'].pop(r,None);continue
                    if x is None or y is None: raise Bail('half defined '+r)
                    if x is y or x.same(y): new['reg'][r]=x;continue
                    if any(z.k in('ha','bad','lr') for z in(x,y)): raise Bail('merge')
                    if s.o.get('tern') and not a and not b: new['reg'][r]=N('sel',x.t if isp(x.t) or x.t=='float' else y.t,[e,x,y]);continue
                    v='value%x%s'%(s.c[J].a,r); t='float' if r[0]=='f' else (x.t if isp(x.t) else y.t if isp(y.t) else 'int')
                    s.vars[v]=t;s.vsid[v]=s.sid_or(x) or s.sid_or(y)
                    if y is p or (p is not None and y.same(p)): pre.append(('=',v,s.use(y)));s.asg(a,v,x)
                    elif x is p or (p is not None and x.same(p)): pre.append(('=',v,s.use(x)));s.asg(b,v,y)
                    else: s.asg(a,v,x);s.asg(b,v,y)
                    new['reg'][r]=N('var',t,[v,s.sid_or(x) or s.sid_or(y)],v)
                out+=pre
                if a or b: out.append(('if',e,a,b))
                st=new;n=J;continue
            s.step(st,n);n+=1
    def brk(s,st,T,t):
        cx=s.ctx[-1];cp=dict(reg=dict(st['reg']),cr={},lr=None,ca=None)
        if T==cx[1]+1: t.append(('brk',));cx[2].append((t,cp));return
        if len(s.ctx)>1: raise Bail('loop exit')
        pure=('lwz','lmw','mtlr','addi','blr','mr','lfd','li')
        for x in s.reach(T)&s.reach(cx[1]+1):
            if s.c[x].m not in pure or(s.c[x].m=='lwz' and not s.c[x].o[1].endswith('(r1)')): raise Bail('loop exit')
        sv=s.ctx;s.ctx=[];s.walk(T,cp,None,t);s.ctx=sv
    def phis(s,st,a,b,h,x):
        D=set()
        for k in range(a,b+1): D|=defs(s.c[k])|(VOL if s.c[k].m in('bl','blrl') else set())
        P=sorted(r for r in D&s.L[h] if r in st['reg'] and r!='r1')
        new=dict(reg=dict(st['reg']),cr={},lr=None,ca=None);pre=[];V={}
        for r in D: new['reg'].pop(r,None)
        for r in P:
            e=st['reg'][r]
            if e.k in('ha','lr','bad'): raise Bail('loop value')
            v='%s%x%s'%('item' if r[0]=='r' else 'sum',s.c[h].a,r);t='float' if r[0]=='f' else e.t
            s.vars[v]=t;s.vsid[v]=sid=s.sid_or(e);pre.append(('=',v,s.use(e)));V[r]=v
            new['reg'][r]=N('var',t,[v,sid],v)
        return new,pre,V
    def latch(s,st,V,old,b):
        # new values of the loop variables; the state after that
        A=[]
        for r,v in V.items():
            e=st['reg'].get(r)
            if e is None: raise Bail('loop lost')
            if e.k=='var' and e.a[0]==v: continue
            if e.k in('ha','lr','bad'): raise Bail('loop value')
            if e.k=='addk' and e.a[0].k=='var' and e.a[0].a[0]==v and s.vsid.get(v): s.T.step.setdefault(s.vsid[v],abs(e.a[1]))
            A.append((r,v,s.use(e)))
        def has(e,v): return (e.k=='var' and e.a[0]==v) or any(has(x,v) for x in e.a if isinstance(x,N))
        R=[]
        while A:
            for k,(r,v,e) in enumerate(A):
                if not any(has(e2,v) for j,(r2,v2,e2) in enumerate(A) if j!=k): R.append(A.pop(k));break
            else: raise Bail('loop order')
        for r,v,e in R: b.append(('=',v,e))
        def swap(x):
            for r,v,e in R:
                if x is e or x.same(e): return N('var',s.vars[v],[v,s.vsid[v]],v)
            y=N(x.k,x.t,[swap(z) if isinstance(z,N) else z for z in x.a],x.key,x.ep);y.pr=getattr(x,'pr',None);return y
        for q in list(st['reg']): st['reg'][q]=swap(st['reg'][q])
        for q in list(st['cr']): z=st['cr'][q];st['cr'][q]=(swap(z[0]),swap(z[1]),z[2])
        for _,v,e in R:
            for z in list(st['reg'].values())+[y for q in st['cr'].values() for y in q[:2]]: pass
        return st
    def leave(s,st,cx,e,out):
        S=[(None,st)]+cx[2];new=dict(reg=dict(st['reg']),cr={},lr=None,ca=None)
        if e+1<len(s.c):
            for r in sorted({x for _,z in S for x in z['reg']}):
                if r not in s.L[e+1]: new['reg'].pop(r,None);continue
                V=[z['reg'].get(r) for _,z in S]
                if any(v is None or v.k in('ha','bad','lr') for v in V): raise Bail('half defined '+r)
                if all(v.same(V[0]) for v in V): new['reg'][r]=V[0];continue
                v='value%x%s'%(s.c[e+1].a,r);t='float' if r[0]=='f' else next((x.t for x in V if isp(x.t)),'int');s.vars[v]=t
                sid=next((s.sid_or(x) for x in V if s.sid_or(x)),None);s.vsid[v]=sid
                for (l,z),x in zip(S,V):
                    if l is None: out.append(('=',v,s.use(x)))
                    else: l.insert(-1,('=',v,x))
                s.predecl.add(v);new['reg'][r]=N('var',t,[v,sid],v)
        s.ep+=1;s.stm+=1
        return new,e+1
    def loop(s,st,n,out):
        c=s.c;e=s.loops[n];s.ld.add(n);bd=c[e].m=='bdnz'
        cnt=None
        if bd:
            cnt=st.get('ctr')
            if cnt is None: raise Bail('ctr')
            s.use(cnt)
        new,pre,V=s.phis(st,n,e,n,None);new['so']=None;s.stmts=out;out+=pre
        s.ep+=1;s.stm+=1;cx=(n,e,[]);s.ctx.append(cx);b=[]
        r=s.walk(n,new,e,b)
        if r is None: raise Bail('loop never ends')
        s.stmts=b;st2=s.latch(r,V,new,b)
        cond=None if bd else s.cond(st2,c[e])
        s.ctx.pop();s.stmts=out;s.ld.discard(n)
        # the same test before the loop makes it a plain while
        out.append(('loop','count' if bd else 'do',cnt if bd else cond,b,'count%x'%c[n].a))
        return s.leave(st2,cx,e,out)
    def wloop(s,st,n,out):
        t,h,e=s.wloops[n];c=s.c;new,pre,V=s.phis(st,t,e,h,None);s.stmts=out;out+=pre;s.ep+=1;s.stm+=1
        cx=(t,e,[]);s.ctx.append(cx);tb=[]
        w=s.walk(h,new,e,tb)
        if w is None or any(x[0]!='?' for x in tb): raise Bail('while test')
        cond=s.cond(w,c[e]);b=[]
        inn=dict(reg=dict(w['reg']),cr=dict(w['cr']),lr=None,ca=None)
        r=s.walk(t,inn,h,b)
        if r is not None: s.stmts=b;s.latch(r,V,new,b)
        s.ctx.pop();s.stmts=out;out.append(('loop','while',cond,b,None))
        return s.leave(w,cx,e,out)
    def switch(s,st,n,stop,out):
        c=s.c;reg=c[n].o[0]
        if not reg.startswith('r'): return None
        isn=lambda k:k<len(c) and c[k].m=='cmpwi' and c[k].o[0]==reg and c[k+1].m[0]=='b' and c[k+1].t is not None and c[k+1].m not in('b','bl') and not c[k+1].m.endswith('lr')
        nodes={};q=[n]
        def follow(k):
            while c[k].m=='b' and c[k].t in s.ix: k=s.ix[c[k].t]
            return k
        def nxt(k):
            # after a compare: conditional branches, then what follows
            br=[];k+=1
            while c[k].m[0]=='b' and c[k].m not in('b','bl','blr','blrl') and not c[k].m.endswith('lr') and c[k].t is not None: br.append((c[k].m,s.ix[c[k].t]));k+=1
            return br,k
        while q:
            k=q.pop()
            if k in nodes: continue
            if not isn(k): continue
            nodes[k]=nxt(k); q+=[follow(t) for _,t in nodes[k][0]]+[follow(nodes[k][1])]
        if len(nodes)<2: return None
        T=set()
        def target(v):
            k=n
            while k in nodes:
                x=int(c[k].o[1]);br,f=nodes[k]
                for m,t in br:
                    if {'beq':v==x,'bne':v!=x,'blt':v<x,'bge':v>=x,'bgt':v>x,'ble':v<=x}.get(m): k=follow(t);break
                else: k=follow(f)
            return k
        K=sorted(int(c[k].o[1]) for k in nodes); 
        if K[-1]-K[0]>200 or not any(m=='beq' for br,_ in nodes.values() for m,_t in br): return None
        d=target(K[0]-1)
        if target(K[-1]+1)!=d: return None
        cs=defaultdict(list)
        for v in range(K[0],K[-1]+1):
            t=target(v)
            if t!=d: cs[t].append(v)
        if min(cs,default=0)<max(nodes) or d<max(nodes): return None
        if len(cs)<2 and sum(map(len,cs.values()))<2: return None
        J=None;I=s.reach(d)
        for t in cs: I&=s.reach(t)
        if I: J=min(I)
        e=s.use(s.val(st,reg));order=sorted(cs)
        cp=lambda:dict(reg=dict(st['reg']),cr={},lr=None,ca=None)
        e0,m0=s.ep,s.stm;E=[];M=[];res=[]
        for t in order+([d] if d!=J else []):
            b=[];s.ep,s.stm=e0,m0
            r=s.walk(t,cp(),J,b) if t!=J else cp()
            E.append(s.ep);M.append(s.stm);res.append([cs.get(t),b,r])
        s.stmts=out;s.stm=max(M)+1;s.ep=e0 if all(x==e0 for x in E) else max(E)+1
        out.append(('sw',e,res))
        if J is None: return None,None
        S=[r[2] for r in res if r[2]]+([cp()] if d==J else [])
        if not S: return None,None
        new=cp()
        pre=[]
        for r in sorted({x for z in S for x in z['reg']}):
            if r not in s.L[J]: new['reg'].pop(r,None);continue
            V=[z['reg'].get(r) for z in S]
            if any(v is None or v.k in('ha','bad','lr') for v in V): raise Bail('half defined '+r)
            if all(v.same(V[0]) for v in V): new['reg'][r]=V[0];continue
            v='value%x%s'%(c[J].a,r);t='float' if r[0]=='f' else next((x.t for x in V if isp(x.t)),'int')
            s.vars[v]=t;sid=next((s.sid_or(x) for x in V if s.sid_or(x)),None);s.vsid[v]=sid
            for z in res:
                if z[2]: s.asg(z[1],v,z[2]['reg'][r])
            if d==J: pre.append(('=',v,s.use(st['reg'][r])))
            new['reg'][r]=N('var',t,[v,sid],v)
        out[-1:-1]=pre
        return new,J
    def conv(s,st,n):
        lv=s.o.get('sel',1)
        i=s.c[n]
        if not lv or i.t is None or i.m in('b','bdnz') or i.m.endswith('lr') or s.ix.get(i.t)!=n+2 or n+2>=len(s.c): return False
        j=s.c[n+1]
        if sum(1 for x in s.S if n+1 in x)!=1: return False
        if j.m in LOADS and not j.o[1].endswith('(r1)') and not(j.r): pass
        elif lv>1 and j.m in('li','mr','fmr'): pass
        else: return False
        d=j.o[0]; old=st['reg'].get(d)
        if old is None or old.k in('ha','lr','bad'): return False
        c=s.neg(s.cond(st,i)); cr=st['cr'];st['cr']=dict(cr); s.step(st,n+1);st['cr']=cr; new=st['reg'][d]
        if new.k=='var': raise Bail('converted temp')
        st['reg'][d]=N('sel',new.t,[c,new,old]); return True
    def asg(s,l,v,e):
        def go(x):
            if x.k in('call','vcall','fcall'): s.used[x.key]+=1
            for z in x.a:
                if isinstance(z,N): go(z)
        go(e);l.append(('=',v,e))
    def doret(s,st,out):
        if s.ret=='v': out.append(('r',None));return
        e=st['reg'].get('f1' if s.ret=='f' else 'r3')
        if e is None: raise Bail('no result')
        if e.k in('bad','ha','lr'): raise Bail('result')
        out.append(('r',s.use(e)))

def neg_(e): return Fn.neg(None,e) if False else NEG(e)
def NEG(e):
    if e.k=='!': return e.a[0]
    if e.k in('&&','||'): return N('||' if e.k=='&&' else '&&','int',[NEG(x) for x in e.a])
    if e.k in('==','!=') or (e.k in OPP and e.a[0].t!='float' and e.a[1].t!='float'): return N(OPP[e.k],e.t,e.a)
    return N('!','int',[e])
def isc(x,v): return x.k=='c' and x.t!='float' and x.a[0]==v
def tidy(B,rets=True):
    """joins nested tests, and turns 'return 1 or 0' into the condition"""
    R=[]
    for x in B:
        if x[0]=='if': 
            a=tidy(x[2] or [],rets);b=tidy(x[3],rets) if x[3] else None
            c=x[1]
            if len(a)==1 and not b and a[0][0]=='if' and not a[0][3]: c=N('&&','int',[c,a[0][1]]);a=a[0][2]
            x=('if',c,a,b)
        elif x[0]=='loop': x=x[:3]+(tidy(x[3],rets),)+x[4:]
        elif x[0]=='sw': x=('sw',x[1],[[v,tidy(b,rets),r] for v,b,r in x[2]])
        R.append(x)
    def ends(b): return b and b[-1][0] in('r','brk')
    ch=True
    while ch:
        ch=False
        for n,x in enumerate(R):
            if x[0]!='if': continue
            a,b=x[2],x[3]
            if not b and a and any(y[0]=='loop' for y in a) and wh(R,n,x,a): ch=True;break
            if b and ends(a) : R[n:n+1]=[('if',x[1],a,None)]+b;ch=True;break
            nx=R[n+1:n+2]
            # v = 0; if (c) v = 1;  ->  v = c
            if n and not b and len(a)==1 and a[0][0]=='=' and R[n-1][0]=='=' and R[n-1][1]==a[0][1] and isc(R[n-1][2],0) and isc(a[0][2],1):
                R[n-1:n+1]=[('=',a[0][1],N('bool','int',[x[1]]))];ch=True;break
            if rets and not b and len(a)==1 and a[0][0]=='r' and a[0][1] is not None and nx and nx[0][0]=='r' and nx[0][1] is not None:
                u,v=a[0][1],nx[0][1];r=None
                if isc(u,1) and isc(v,0): r=N('bool','int',[x[1]])
                elif isc(u,0) and isc(v,1): r=N('bool','int',[NEG(x[1])])
                elif isc(u,1) and v.k=='bool': r=N('bool','int',[N('||','int',[x[1],v.a[0]])])
                elif isc(u,0) and v.k=='bool': r=N('bool','int',[N('&&','int',[NEG(x[1]),v.a[0]])])
                elif u.k=='bool' and isc(v,1): r=N('bool','int',[N('||','int',[NEG(x[1]),u.a[0]])])
                elif u.k=='bool' and isc(v,0): r=N('bool','int',[N('&&','int',[x[1],u.a[0]])])
                if r: R[n:n+2]=[('r',r)];ch=True;break
        if not ch:
            for n in range(len(R)-1):
                if R[n][0]=='=' and R[n][2].k=='bool' and R[n+1][0]=='r' and R[n+1][1] is not None and R[n+1][1].k=='var' and R[n+1][1].a[0]==R[n][1]:
                    R[n:n+2]=[('r',R[n][2])];ch=True;break
    return R

def simple(x): return x[0] in('s','g','=')
def same(a,b):
    try: return a.same(b)
    except Exception: return False
def first(e,k):
    if e.k==k: return e
    for x in e.a:
        if isinstance(x,N):
            r=first(x,k)
            if r is not None: return r
    return None
def swapped(e,z,v):
    if e is z: return v
    y=N(e.k,e.t,[swapped(x,z,v) if isinstance(x,N) else x for x in e.a],e.key,e.ep);y.pr=getattr(e,'pr',None);return y
def mutants(B):
    """equivalent or nearly equivalent forms of a body, one change each"""
    B=tidy(B); out=[]
    def rec(B,wrap):
        for n,x in enumerate(B):
            put=lambda new,k=1:out.append(wrap(B[:n]+new+B[n+k:]))
            if x[0]=='if':
                # a conditional value of the test in a local variable
                z=first(x[1],'sel')
                if z is not None:
                    v=N('var','float' if z.t=='float' else 'int',['state%d'%n,None],'state%d'%n)
                    put([('=',v.a[0],z),('if',swapped(x[1],z,v),x[2],x[3])])
                # both sides set the result: return it there
                r=B[n+1] if n+1<len(B) else None
                if r and r[0]=='r' and r[1] is not None and r[1].k=='var' and x[2] and x[3] and all(q[-1][0]=='=' and q[-1][1]==r[1].a[0] for q in(x[2],x[3])):
                    a,b=x[2][:-1]+[('r',x[2][-1][2])],x[3][:-1]+[('r',x[3][-1][2])]
                    put([('if',x[1],a,None)]+b,2);put([('if',NEG(x[1]),b,None)]+a,2)
            if x[0]=='r' and x[1] is not None and x[1].k=='sel':
                c,a,b=x[1].a;put([('if',c,[('r',a)],None),('r',b)]);put([('if',NEG(c),[('r',b)],None),('r',a)])
            if x[0]=='loop':
                rec(x[3],lambda q,n=n,x=x:wrap(B[:n]+[x[:3]+(q,)+x[4:]]+B[n+1:]))
                if x[1]=='while' : put([('if',x[2],[('loop','do')+x[2:]],None)])
                if x[1]=='do': put([('loop','while')+x[2:]])
            if x[0]=='r' and x[1] is not None and x[1].k=='bool': put([('=','result',x[1]),('r',N('var','int',['result',None],'result'))])
            if x[0]=='=' and n+1<len(B) and B[n+1][0]=='=': put([B[n+1],x],2)
            if n+1<len(B) and x[0] in('s','g') and B[n+1][0] in('s','g'): put([B[n+1],x],2)
            if n+2<len(B) and all(y[0] in('s','g') for y in B[n:n+3]): put([B[n+2],x,B[n+1]],3);put([B[n+1],B[n+2],x],3)
            if n+1<len(B) and x[0]=='s' and B[n+1][0]=='s' and x[4].k=='c' and same(x[4],B[n+1][4]):
                k=1
                while n+k<len(B) and B[n+k][0]=='s' and same(x[4],B[n+k][4]) : k+=1
                put([('chain',B[n:n+k][::1],x[4])],k);put([('chain',B[n:n+k][::-1],x[4])],k)
                if k>2: put([('chain',B[n:n+2],x[4])],2);put([('chain',[B[n+1],x],x[4])],2)
            if x[0]=='if':
                a,b=x[2],x[3]
                if b: put([('if',NEG(x[1]),b,a)])
                rest=B[n+1:]
                if a and a[-1][0]=='r' and rest and rest[-1][0]=='r' and not b: out.append(wrap(B[:n]+[('if',NEG(x[1]),rest,None)]+a))
                if a and not b and a[-1][0]=='r' and a[-1][1] is None and rest: out.append(wrap(B[:n]+[('if',NEG(x[1]),rest,None)]));out.append(wrap(B[:n]+[('if',x[1],a[:-1],rest)]))
                if x[1].k=='&&' and not b: put([('if',x[1].a[0],[('if',x[1].a[1],a,None)],None)])
                if not b and n==len(B)-1 and not(a and a[-1][0]=='r'): out.append(wrap(B[:n]+[('if',NEG(x[1]),[('r',None)],None)]+a)) 
                rec(a or [],lambda q,n=n,x=x:wrap(B[:n]+[('if',x[1],q,x[3])]+B[n+1:]))
                if b: rec(b,lambda q,n=n,x=x:wrap(B[:n]+[('if',x[1],x[2],q)]+B[n+1:]))
            if x[0]=='r' and x[1] is not None and x[1].k=='bool':
                e=x[1].a[0]; put([('if',e,[('r',C(1))],None),('r',C(0))]);put([('if',NEG(e),[('r',C(0))],None),('r',C(1))])
                if e.k=='&&' and len(e.a)>1:
                    put([('if',NEG(e.a[0]),[('r',C(0))],None),('r',N('bool','int',[e.a[1] if len(e.a)==2 else N('&&','int',e.a[1:])]))])
                if e.k=='||': put([('if',e.a[0],[('r',C(1))],None),('r',N('bool','int',[e.a[1] if len(e.a)==2 else N('||','int',e.a[1:])]))])
    rec(B,lambda q:q)
    return out

def subst(e,m):
    if e.k=='var' and e.a[0] in m: return m[e.a[0]]
    y=N(e.k,e.t,[subst(z,m) if isinstance(z,N) else z for z in e.a],e.key,e.ep);y.pr=getattr(e,'pr',None);return y
def like(a,b):
    """same expression, wherever its loads were made"""
    if a.k!=b.k or len(a.a)!=len(b.a): return False
    if a.k in('var','param','gld','gaddr','saddr') and a.a[0]!=b.a[0]: return False
    return all(like(x,y) if isinstance(x,N) and isinstance(y,N) else (x==y or a.k in('var',)) for x,y in zip(a.a,b.a))
def wh(R,n,x,a):
    k=[i for i,y in enumerate(a) if y[0]=='loop'][0];L=a[k]
    if L[1]=='count' or not all(y[0]=='=' for y in a[:k]): return False
    m={y[1]:y[2] for y in a[:k]}
    if L[1]!='do' or not like(subst(L[2],m),x[1]): return False
    if a[k+1:]:
        return False
    R[n:n+1]=a[:k]+[('loop','while')+L[2:]]
    return True
