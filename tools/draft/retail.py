"""Reads retail objects: instructions, control flow, live registers, and the argument registers of every function."""
import subprocess,re,sys,struct,pickle,os
from collections import defaultdict,Counter
OD='build/binutils/powerpc-eabi-objdump'
class Bail(Exception): pass
def sh(*a): return subprocess.run(a,capture_output=True,text=True).stdout
_secs=None;_elf=None
def image(a,n):
    global _secs,_elf
    if _secs is None:
        _elf=open('build/GJXP51/main.elf','rb').read(); _secs=[]
        for l in sh(OD,'-h','build/GJXP51/main.elf').splitlines():
            p=l.split()
            if len(p)>6 and p[0].isdigit(): _secs.append((p[1],int(p[2],16),int(p[3],16),int(p[5],16)))
    for s,z,v,o in _secs:
        if v<=a<v+z: return s,_elf[o+a-v:o+a-v+n]
    return None,b''
class I:
    __slots__=('a','m','o','r','t')
    def __repr__(s): return f'{s.a:x} {s.m} {s.o} {s.r or ""}'
def load(obj):
    F={};f=None
    for l in sh(OD,'-dr','-M','broadway',obj).splitlines():
        m=re.match(r'([0-9a-f]+) <(.*)>:',l)
        if m: f=m[2];F[f]=[];b=int(m[1],16);continue
        m=re.match(r'\s*([0-9a-f]+):\t(?:[0-9a-f]{2} ){4}\t(.*)',l)
        if m:
            i=I();i.a=int(m[1],16)-b;s=re.sub(r'\s+',' ',m[2]).strip();q=s.split(' ',1);i.m=q[0].rstrip('+-');i.o=q[1] if len(q)>1 else '';i.r=None;i.t=None
            z=re.match(r'(.*?)([0-9a-f]+) <.*>$',i.o)
            if z and i.m[0]=='b': i.t=int(z[2],16)-b;i.o=z[1].rstrip(',')
            i.o=[x for x in i.o.split(',') if x] if i.o else []
            F[f].append(i);continue
        m=re.match(r'\s*[0-9a-f]+: (R_PPC\S+)\s+(\S+)',l)
        if m and F.get(f):
            i=F[f][-1];i.r=(m[1],m[2])
            if i.m[0]=='b' and m[2].startswith('.text'): i.t=int(m[2][6:] or '0',16)-b;i.r=None
    return F
def mem(x):
    m=re.match(r'(-?\d+)\((r\d+)\)$',x)
    if not m: raise Bail('mem '+x)
    return int(m[1]),m[2]
LOADS={'lwz':('int',4),'lha':('short',2),'lhz':('ushort',2),'lbz':('uchar',1),'lfs':('float',4)}
STORES={'stw':('int',4),'sth':('short',2),'stb':('char',1),'stfs':('float',4)}
CT={'int':'int','uint':'unsigned int','short':'short','ushort':'unsigned short','uchar':'unsigned char','char':'char','float':'float','void':'void'}
def ctype(t): return CT.get(t) or (t[1:]+'*' if t!='*' else 'void*')
def isp(t): return t[0]=='*'
class N:
    """expression: k kind, t type, a args, key address, ep epoch"""
    __slots__=('k','t','a','key','ep','pr','n')
    def __init__(s,k,t,a,key=None,ep=None):
        s.k=k;s.t=t;s.a=a;s.key=key;s.ep=ep
        s.n=1+sum(x.n for x in a if isinstance(x,N))
        if s.n>300: raise Bail('expression too large')  # shared parts would be printed again and again
    def same(s,o): return isinstance(o,N) and s.k==o.k and s.key==o.key and len(s.a)==len(o.a) and all((x.same(y) if isinstance(x,N) else x==y) for x,y in zip(s.a,o.a))
def C(v,t='int'): return N('c',t,[v])
# live-in registers and results of all functions
def uses(i):
    m=i.m;o=i.o
    R=lambda L:{x for x in L if re.fullmatch(r'[rf]\d+',x)}
    if m[:2]=='st' or m in('mtlr','mtctr') or m[:3] in('cmp','fcm') :
        s=set()
        for x in o:
            s|=set(re.findall(r'\b[rf]\d+\b',x))
        return s
    s=set()
    for x in o[1:]: s|=set(re.findall(r'\b[rf]\d+\b',x))
    if m in('addi','addis','lis','li'): s-={'r0'} if len(o)>1 and o[1]=='r0' else set()
    if m in('rlwimi',): s.add(o[0])
    return s
def defs(i):
    m=i.m
    if m[:2]=='st':
        return {re.search(r'\((r\d+)\)',i.o[1])[1]} if m.endswith('u') and '(' in i.o[1] else set()
    if m[:3] in('cmp','fcm') or m[0]=='b' or m in('mtlr','mtctr','crclr','cror','mtcrf','sync','isync'): return set()
    s={x for x in i.o[:1] if re.fullmatch(r'[rf]\d+',x)}
    if m in('lwzu','lfsu','lbzu'): s.add(re.search(r'\((r\d+)\)',i.o[1])[1])
    return s
ARGS=['r%d'%k for k in range(3,11)]+['f%d'%k for k in range(1,9)]
VOL={'r%d'%k for k in range(0,13)}|{'f%d'%k for k in range(0,14)}
def flow(c):
    ix={i.a:n for n,i in enumerate(c)};S=[]
    for n,i in enumerate(c):
        if i.m=='blr' or (i.m=='b' and (i.t is None or i.t not in ix)): S.append([])
        elif i.m=='b': S.append([ix[i.t]])
        elif i.m[0]=='b' and i.m not in('bl','blrl','bctrl') and i.t is not None: S.append([x for x in(n+1,ix.get(i.t)) if x is not None and x<len(c)])
        elif n+1<len(c): S.append([n+1])
        else: S.append([])
    return S
_live={}
def livein(c,sig,ret=frozenset()):
    """live registers before each instruction; callers must not change the result"""
    k=(id(c),ret,tuple(tuple(sig.get(i.r[1],())) for i in c if i.m=='bl' and i.r))
    if k not in _live: _live[k]=(c,livein_(c,sig,ret))
    return _live[k][1]
def livein_(c,sig,ret):
    S=flow(c);L=[set() for _ in c];ch=True
    while ch:
        ch=False
        for n in range(len(c)-1,-1,-1):
            i=c[n];o=set()
            for s in S[n]: o|=L[s]
            if i.m=='blr' or (i.m.endswith('lr') and i.m[0]=='b' and i.m!='blrl'): o|=ret
            if i.m=='bl': o=(o-VOL)|set(sig.get(i.r[1] if i.r else '',()))
            elif i.m in('blrl','bctrl'): o=(o-VOL)|{'r3'}
            else: o=(o-defs(i))|uses(i)
            if o!=L[n]: L[n]=o;ch=True
    return L
def world():
    p='build/draft/world.pkl'
    if os.path.exists(p): return pickle.load(open(p,'rb'))
    A={}
    for r,_,fs in os.walk('build/GJXP51/obj'):
        for x in fs:
            if x.endswith('.o'):
                for k,v in load(os.path.join(r,x)).items(): A.setdefault(k,v)
    sig={k:() for k in A}; callers=defaultdict(set)
    for k,c in A.items():
        for i in c:
            if i.m=='bl' and i.r: callers[i.r[1]].add(k)
    todo={k for k in A if A[k]}
    for _ in range(12):
        nxt=set()
        for k in todo:
            l0=livein(A[k],sig)[0]; l=tuple(x for x in ARGS if x in l0)
            if l!=sig[k]: sig[k]=l; nxt|=callers[k]
        todo=nxt
        if not todo: break
    ret=defaultdict(Counter)
    for k,c in A.items():
        if not c: continue
        L=livein(c,sig)
        for n,i in enumerate(c[:-1]):
            if i.m=='bl' and i.r:
                a=L[n+1]; ret[i.r[1]]['f' if 'f1' in a else 'i' if 'r3' in a else 'v']+=1
    R={k:('v' if v['f']+v['i']==0 else 'f' if v['f']>v['i'] else 'i') for k,v in ret.items()}
    pickle.dump((sig,R),open(p,'wb'));return sig,R
