#!/usr/bin/env python3
"""Compile many source variants of one function in parallel and count the instructions that differ from retail.

usage: python3 tools/search/variants.py UNIT FUNC VARIANTS.py [show]
VARIANTS.py defines V = [(name, [(file, old text, new text[, count]), ...]), ...]; `file` is relative to src/game.
The source files are not changed. "others open" counts the other functions of the unit that are not exact.
Branch targets and constants are not compared: run tools/match/check.py and constants.py on the result."""
import sys,os,re,subprocess,shutil,difflib
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..'))
sys.path.insert(0,'tools/draft');import score
u,f,vf=sys.argv[1:4];show=len(sys.argv)>4
g={};exec(open(vf).read(),g)
cmd=subprocess.run(['ninja','-t','commands',f'build/GJXP51/src/game/{u}.o'],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
nb=lambda q:[re.sub(r'(lis r\d+),-32\d+',r'\1,K',re.sub(r'@\d+','@',str(x))) for x in q]
ref=score.score(f'build/GJXP51/obj/game/{u}.o')
def run(v):
    n,ed=v;d=f'build/tmp/pv/{n}';shutil.rmtree(d,ignore_errors=True);os.makedirs(d+'/game');os.makedirs(d+'/build/GJXP51/src/game')
    files={}
    for e in ed:
        p='src/game/'+e[0];s=files.get(e[0]) or open(p).read()
        if e[1] not in s: return n,'NOTFOUND '+e[1][:40]
        files[e[0]]=s.replace(e[1],e[2],e[3] if len(e)>3 else 1)
    files.setdefault(u+'.cpp',open(f'src/game/{u}.cpp').read())
    for k,s in files.items():
        open(d+'/game/'+k,'w').write(s)
        if k.endswith('.hpp'): open(d+'/'+k,'w').write(s)
    o=f'{d}/build/GJXP51/src/game/{u}.o'
    c=cmd.replace(f'src/game/{u}.cpp',f'{d}/game/{u}.cpp').replace('-I include ',f'-I {d} -I {d}/game -I src/game -I include ',1).replace(f'-o build/GJXP51/src/game/{u}.o',f'-o {o}')
    try: r=subprocess.run(c,shell=True,capture_output=True,text=True,timeout=25)
    except subprocess.TimeoutExpired: return n,"TIMEOUT"
    if not os.path.exists(o): return n,'FAIL '+(r.stdout+r.stderr)[-300:]
    b=score.score(o);q=nb(ref[f]);x=nb(b.get(f,[]))
    ops=[z for z in difflib.SequenceMatcher(None,q,x,False).get_opcodes() if z[0]!='equal']
    k=sum(max(z[2]-z[1],z[4]-z[3]) for z in ops)
    oth=sum(1 for ff in ref if ff!=f and nb(ref[ff])!=nb(b.get(ff,[])))
    t=f'{k} differ, {len(q)}/{len(x)}, others open {oth}'
    if show:
        for tt,i,j,kk,l in ops[:30]: t+=f'\n  R {i} '+'; '.join(q[i:j])[:300]+'\n  O   '+'; '.join(x[kk:l])[:300]
    return n,t
with ThreadPoolExecutor(6) as ex:
    for n,t in ex.map(run,g['V']): print(n,':',t)
