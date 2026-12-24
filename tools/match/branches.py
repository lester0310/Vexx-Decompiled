"""List the branches whose target differs from retail (check.py does not compare targets).

usage: python3 tools/match/branches.py UNIT
Only functions with the same number of instructions are compared."""
import subprocess,re,sys
from pathlib import Path
R=str(Path(__file__).resolve().parents[2])+'/'
UNIT=sys.argv[1].split('/')[-1]
def F(p):
    t=subprocess.run([R+'build/binutils/powerpc-eabi-objdump','-dr','-M','broadway',p],capture_output=True,text=True).stdout
    o={};f=None
    for l in t.split('\n'):
        m=re.match(r'([0-9a-f]+) <(.*)>:',l)
        if m: f=m[2];b=int(m[1],16);o[f]=[];continue
        m=re.match(r'\s+([0-9a-f]+):\s+(?:[0-9a-f]{2} ){4}\s*(\S+)\s*(.*)',l)
        if m and f:
            a=int(m[1],16)-b; o[f].append([a,m[2].rstrip('+-'),m[3],None,b])
            q=re.search(r'([0-9a-f]+) <',m[3])
            if q: o[f][-1][3]=int(q[1],16)-b
            continue
        m=re.search(r'R_PPC_REL(14|24)\s+\.text\+0x([0-9a-f]+)',l)
        if m and f: o[f][-1][3]=int(m[2],16)-b
        elif 'R_PPC_REL24' in l and f: o[f][-1][3]=None
    return o
A=F(R+'build/GJXP51/obj/game/'+UNIT+'.o')
def cmpr(path):
    B=F(path);r=[]
    for f in A:
        a,b=A[f],B.get(f,[])
        if len(a)!=len(b): continue
        for x,y in zip(a,b):
            if x[1][0]=='b' and x[3]!=y[3] and x[3] is not None and x[1] not in('bl',): r.append((f[:24],hex(x[0]),x[1],x[3] and hex(x[3]),y[3] and hex(y[3])))
    return r
if __name__=='__main__':
    r=cmpr(R+'build/GJXP51/src/game/'+UNIT+'.o')
    for x in r: print(*x)
    print(len(r),'branch targets differ')
