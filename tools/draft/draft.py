"""Drafts C++ for the open functions of a unit, compiles each form and keeps those whose instructions equal retail.

    python3 tools/draft/draft.py UNIT [--cls NAME] [--show FN ...] [--no-search]
    python3 tools/draft/draft.py --all

Changes no source file without --write. Results go to build/draft/UNIT.json. See README.md in this folder.
"""
import argparse, json, os, shlex, subprocess, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.makedirs('build/draft', exist_ok=True)
A = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
A.add_argument('unit', nargs='?', help='unit name without game/')
A.add_argument('--all', action='store_true', help='every incomplete unit, four at a time')
A.add_argument('--cls', default='Enemy', help='name for the class that the unit works on')
A.add_argument('--show', nargs='*', default=[], help='print the draft and the differences of these functions')
A.add_argument('--write', action='store_true', help='write src/game/UNIT.cpp from the matches, with stubs for the rest')
A.add_argument('--merge', action='store_true', help='put the new matches into a file with code by hand; replaces only empty stubs')
A.add_argument('--no-search', action='store_true', help='skip the search over small variations')
A = A.parse_args()
if not A.unit and not A.all: sys.exit('give a unit or --all')
if A.all:
    from run_all import run_all
    sys.exit(run_all())
from emit import *
import score
from concurrent.futures import ThreadPoolExecutor
U=A.unit;CLS=A.cls;DBG=set(A.show)
obj=f'build/GJXP51/obj/game/{U}.o';F={k:v for k,v in load(obj).items() if v and len(v)<500};RET=score.score(obj)
DONE=score.good(RET,score.score(f'build/GJXP51/src/game/{U}.o'))
CMD=sh('ninja','-t','commands',f'build/GJXP51/src/game/{U}.o').strip().split('\n')[-1].split(' && ')[0]
PS=['-mps-float' in CMD]
SEARCH_LIMIT=70 if A.write else 40  # seconds from the start of the run
def comp(text,tag):
    a=f'build/draft/t_{U[:20]}_{tag}.cpp';b=a[:-3]+'o';open(a,'w').write(text)
    if os.path.exists(b): os.remove(b)
    w=[a if x==f'src/game/{U}.cpp' else b if x==f'build/GJXP51/src/game/{U}.o' else x for x in shlex.split(CMD) if x not in('-MMD','-mps-float')]
    if PS[0]: w.insert([i for i,x in enumerate(w) if x.endswith('ngccc.exe')][0]+1 if any(x.endswith('ngccc.exe') for x in w) else -1,'-mps-float')
    r=subprocess.run(w,capture_output=True,text=True,timeout=100);
    # a crash of the compiler leaves an object without functions
    if os.path.exists(b) and re.search(r'(?m)^(void|int|float|\w+\*?) \w+\([^;]*\) \{$',text) and not score.score(b): os.remove(b);return None,'CRASH'
    return (b if os.path.exists(b) else None),r.stderr+r.stdout
def named(o,T):
    """instructions by retail name; sym_... names stand for names that C++ cannot spell"""
    back={v:k for k,v in T.ren.items()};return {back.get(n,n):c for n,c in score.score(o).items()}
def crashers(head,txt,tag):
    """functions that crash the compiler, found by halving"""
    def go(ns):
        if not ns or comp(head+'\n'.join(txt[n] for n in ns)+'}\n',tag)[1]!='CRASH': return set()
        if len(ns)==1: return set(ns)
        h=len(ns)//2; return go(ns[:h])|go(ns[h:])
    return go(list(txt))
# functions whose r3 is the object of the unit
selfs=set()
for n,c in F.items():
    p={'r3'}
    for i in c[:60]:
        if i.m in LOADS or i.m in STORES:
            try: o,b=mem(i.o[1])
            except Bail: continue
            if b in p and o>=256: selfs.add(n);break
        if i.m=='mr' and i.o[1] in p: p.add(i.o[0])
        elif i.m[0]!='b' and i.o and i.m[:2]!='st' and i.o[0] in p: p.discard(i.o[0])
        if i.m in('bl','blrl'): p.discard('r3')
ch=True
while ch:
    ch=False
    for n,c in F.items():
        for x,i in enumerate(c):
            if i.m=='bl' and i.r:
                g=i.r[1]
                pre=[j for j in c[:x] if 'r3' in defs(j)]
                own=(not pre and not any(j.m in('bl','blrl') for j in c[:x])) or (pre and pre[-1].m=='mr' and re.match(r'r(29|3[01]|2\d)$',pre[-1].o[1]) and c[x]is not None and any(j.m=='mr' and j.o==[pre[-1].o[1],'r3'] for j in c[:10]) and pre[-1].a>max([j.a for j in c[:x] if j.m in('bl','blrl')] or [-1]))
                if own and 'r3' in SIG.get(n,()) :
                    if g in selfs and n not in selfs: selfs.add(n);ch=True
                    if n in selfs and g in F and g not in selfs and 'r3' in SIG.get(g,()): selfs.add(g);ch=True
def pads(r):
    n=0
    for f,c in F.items():
        if f in r and any(i.m=='stfd' for i in c) and r[f][0]!=RET[f][0]: n+=1
    return n
OPTS=[{},{'tern':1},{'sel':0},{'sel':2,'tern':1},{'tidy':0,'sw':0,'loc':0},{'tern':1,'tidy':0,'loc':0},{'memb':0},{'sel':2,'tern':1,'test':1},{'sel':2,'tern':1,'test':2},{'sel':2,'tern':1,'test':3},{'emb':1},{'emb':1,'ord':1,'sel':2,'tern':1},{'emb':1,'ord':2,'tern':1},{'emb':2,'tern':1}]
won={};stat=Counter();best={}
def attempt(k,opts):
    T=Types();fns={};B={}
    for rnd in range(3):
        for n,c in F.items():
            try: f=Fn(n,c,T,lambda x:x in selfs,opts);b=f.run();fns[n]=f;B[n]=b
            except Bail as e:
                fns.pop(n,None);B.pop(n,None)
                if rnd==2 and k==0: stat[re.sub(r'[0-9a-f]{3,}|r\d+','',str(e))[:18]]+=1
            except Exception as e:
                fns.pop(n,None);B.pop(n,None)
                if rnd==2 and k==0: stat['!'+type(e).__name__+str(e)[:30]]+=1
    bad=set();o=None
    for rnd in range(14):
        P=Out(T,CLS,fns);txt={}
        for _ in range(2):
            P=Out(T,CLS,fns);txt={}
            for n in fns:
                if n in bad: continue
                try: txt[n]=P.func(fns[n],B[n])
                except Bail as e:
                    if _: bad.add(n);stat['print '+re.sub(r'[0-9A-Fa-f]{5,}','',str(e))[:18]]+=k==0
                except RecursionError: bad.add(n)
        D=P.decls();S=P.structs();D='extern "C" {\n'+'\n'.join(D)+'\n}\n'
        H=''.join(f'inline {t} {nm}(const {P.name(i)}* object) {{ return {"object ? object->"+fl+" : "+d if nm.endswith("Of") else "HasNone(object) ? "+d+" : object->"+fl}; }}\n' for i,nm,t,fl,d in sorted(P.helpers))
        if H: H='inline int HasNone(const void* object) { return object == 0; }\n'+H
        H+='\n'.join(P.inl)+'\n'
        head=S+'\n'+D+'\n'+H+'\nextern "C" {\n';src=head;ln={}
        for n,t in txt.items():
            a=src.count('\n')+1;src+=t+'\n';ln[n]=(a,src.count('\n'))
        src+='}\n';o,err=comp(src,k)
        if o: break
        L=[int(m[1]) for m in re.finditer(r'\.cpp:(\d+): (?!warning)',err)]
        hit={n for n,(a,b) in ln.items() for l in L if a<=l<=b} if err!='CRASH' else crashers(head,txt,f'c{k}')
        if err=='CRASH' and hit and k==0: print('crash',sorted(hit)[:5])
        if not hit:
            print('head error',k,[l for l in err.splitlines() if re.search(r'cpp:\d+:',l)][:4] or err[-300:]);break
        if rnd<2 and k==0: print('compile',[l.split('.cpp:')[-1][:150] for l in err.splitlines() if re.search(r'cpp:\d+: (?!warning|In)',l)][:5])
        bad|=hit; stat['compile']+=len(hit)*(k==0)
    if not o: return k,{},{},txt,None
    r=named(o,T);g=score.good(RET,r)
    return k,g,r,txt,(T,P,head)
t0=time.time()
k0=attempt(0,OPTS[0]);PF=None
if any(i.m=='stfd' for c in F.values() for i in c) and k0[2]:
    a=pads(k0[2]);PS[0]=not PS[0];k1=attempt(1,OPTS[0]);b=pads(k1[2]) if k1[2] else 999
    if b>=a: PS[0]=not PS[0]
    print('frames wrong',a,b,'ps-float now',PS[0], 'before','-mps-float' in CMD)
stat.clear()
with ThreadPoolExecutor(4) as X: R=[X.submit(attempt,k,o) for k,o in enumerate(OPTS)];R=[x.result() for x in R]
allg=set()
for k,g,r,txt,_ in R:
    print('variant',k,OPTS[k],'translated',len(txt),'match',len(g),'new',len(set(g)-DONE)); allg|=set(g)
print(U,'total',len(F),'done before',len(DONE),'match now',len(allg),'union',len(allg|DONE),'%.0fs'%(time.time()-t0));print(stat.most_common(16))
import difflib
def dist(a,b): return sum(max(y-x,w-z) for q,x,y,z,w in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes() if q!='equal')
TREE={}
def search(rounds=60):
    cand={}
    for n in F:
        if n in allg or n in DONE and not A.write: continue
        for k,g,r,txt,X in R:
            if n in r and n in txt and X:
                d=dist(RET[n],r[n])
                if n not in cand or d<cand[n][0]: cand[n]=(d,k)
    cand={n:v for n,v in cand.items() if v[0]<=max(8,len(RET[n])//3)}
    found={}
    for n,(d,k) in cand.items(): pass
    state={}
    for n,(d,k) in cand.items():
        T,P,head=R[k][4];f=P.fns[n]
        state[n]=[d,f.B,None,k]
    # functions that already match come first: a rewrite needs their forms again
    known={n:v for n,v in state.items() if n in DONE};later={n:v for n,v in state.items() if n not in DONE}
    for state,depth in [(q,d) for q in (known,later) for d in range(3)]:
        if not state: continue
        if time.time()-t0>SEARCH_LIMIT: print('search stopped at the time limit');break
        MU={n:mutants(v[1])[:40] for n,v in state.items() if n not in found}
        m=max(map(len,MU.values()),default=0);jobs=[]
        for j in range(m):
            for k in range(len(OPTS)):
                fs=[n for n in MU if j<len(MU[n]) and state[n][3]==k]
                if fs: jobs.append((j,k,fs))
        best={}
        def job(q):
            j,k,fs=q;T,P,head=R[k][4];tx={}
            for n in fs:
                f=P.fns[n];o=f.o;f.o=dict(o,tidy=0)
                try: tx[n]=P.func(f,MU[n][j])
                except Exception: pass
                f.o=o
            res=[]
            for tries in range(4):
                if not tx: break
                src=head;ln={}
                for n,t in tx.items(): a=src.count('\n')+1;src+=t+'\n';ln[n]=(a,src.count('\n'))
                o,err=comp(src+'}\n',f'm{j}_{k}')
                if o:
                    r=named(o,T);g=score.good(RET,r)
                    res=[(n,0 if n in g else max(1,dist(RET[n],r[n])),MU[n][j],tx[n]) for n in tx if n in r]
                    os.remove(o);break
                hit={n for n,(a,b) in ln.items() for x in re.finditer(r'\.cpp:(\d+): (?!warning)',err) if a<=int(x[1])<=b}
                if not hit: break
                for n in hit: tx.pop(n)
            try: os.remove(f'build/draft/t_{U[:20]}_m{j}_{k}.cpp')
            except OSError: pass
            return res
        for q in jobs:
            if time.time()-t0>SEARCH_LIMIT: break
            for n,d,b,t in job(q):
                if d==0 and n not in found: found[n]=(q[1],t);TREE[n]=b;state[n][1]=b
                elif d<best.get(n,(state[n][0],))[0]: best[n]=(d,b)
        for n,(d,b) in best.items(): state[n][0]=d;state[n][1]=b
        for n in list(state):
            if n in found or n not in best: state.pop(n)
    return found
found=search() if not A.no_search else {}
allg|=set(found)
print(U,'total',len(F),'done before',len(DONE),'match now',len(allg),'union',len(allg|DONE),'found by search',len(found),'%.0fs'%(time.time()-t0))
out={'ps_float':PS[0],'functions':{},'declarations':{}}
for k,g,r,txt,X in R:
    for n in set(g):
        if n in txt and n not in out['functions']: out['functions'][n]={'variant':k,'text':txt[n]}
for n,(k,t) in found.items(): out['functions'].setdefault(n,{'variant':k,'text':t})
for k in {v['variant'] for v in out['functions'].values()}: out['declarations'][k]=R[k][4][2]
json.dump(out,open(f'build/draft/{U}.json','w'),indent=1)
near=[]
for n in F:
    if n in allg or n in DONE: continue
    b=None
    for k,g,r,txt,_ in R:
        if n in r and n in txt:
            d=sum(max(b_-a,d_-c) for q,a,b_,c,d_ in difflib.SequenceMatcher(None,RET[n],r[n],autojunk=False).get_opcodes() if q!='equal')
            if b is None or d<b[0]: b=(d,k)
    if b: near.append((b[0],len(RET[n]),n,b[1]))
print('near',sorted(near)[:25])
for n in DBG:
    q=[x for x in near if x[2]==n]
    if q:
        k=q[0][3];_,g,r,txt,_=R[k];print(txt[n])
        for z,a,b,c,d in difflib.SequenceMatcher(None,RET[n],r[n],autojunk=False).get_opcodes():
            if z!='equal': print('  R',' ; '.join(RET[n][a:b]),'| O',' ; '.join(r[n][c:d]))

if A.write:
    from write import write
    write(U,CLS,F,RET,DONE,selfs,OPTS,out,TREE,comp,PS)
if A.merge:
    from merge import merge
    merge(U,CLS,F,RET,DONE,selfs,OPTS,out,TREE,comp,PS)
