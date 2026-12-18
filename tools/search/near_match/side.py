"""usage: side.py <unit> <cand.cpp|cand.o>  -- aligned (difflib) retail vs candidate listing; '!!' marks diffs"""
import sys,os,re,subprocess,difflib
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import probe
ROOT=probe.ROOT
def dis(o):
    out=subprocess.run([probe.OD,'-dr',o],capture_output=True,text=True).stdout; ins=[]
    for l in out.split('\n'):
        m=re.match(r'\s+[0-9a-f]+:\t(?:[0-9a-f]{2} ){4}\t(.*)',l)
        if m: ins.append(re.sub(r'\s+',' ',m.group(1).split('<')[0]).strip())
        elif 'R_PPC' in l and ins: ins[-1]+='  ;'+l.split()[-1]
    return ins
u,c=sys.argv[1],sys.argv[2]
o=c if c.endswith('.o') else probe.compile_(u,open(c).read())[0]
a=dis(f'{ROOT}/build/GJXP51/obj/game/{u}.o'); b=dis(o)
n=lambda x:re.sub(r'^(b\S*) \S+',r'\1',x)
sm=difflib.SequenceMatcher(None,[n(x) for x in a],[n(x) for x in b],autojunk=False)
for t,i1,i2,j1,j2 in sm.get_opcodes():
    for k in range(max(i2-i1,j2-j1)):
        x=a[i1+k] if i1+k<i2 else ''; y=b[j1+k] if j1+k<j2 else ''
        print(f"{(i1+k)*4 if x else 0:4x} {x:42s} {'  ' if t=='equal' else '!!'} {y}")
