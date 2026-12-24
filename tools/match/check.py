#!/usr/bin/env python3
"""Compile a unit, count its exact functions and list the others as name:instructions:different.

usage: python3 tools/match/check.py UNIT [MAX] [FUNCTION ...]
With MAX, also print the differences of functions with at most MAX different instructions, and of the named functions.
R is retail, O is ours. Names of relocated symbols are not compared here; verify_unit.py does that.
"""
import difflib, re, subprocess, sys
sys.path.insert(0,'tools/draft')
import score
r=subprocess.run(['ninja','build/GJXP51/src/game/'+sys.argv[1]+'.o'],capture_output=True,text=True).stdout
for l in [l for l in r.split('\n') if re.search(r'[ch]pp:\d+:',l) and 'warning' not in l][:15]: print(l[:220])
if 'FAILED' in r: sys.exit('does not compile')

u=sys.argv[1];a=score.score(f'build/GJXP51/obj/game/{u}.o');b=score.score(f'build/GJXP51/src/game/{u}.o')
nb=lambda q:[re.sub(r'(lis r\d+),-32\d+',r'\1,K',re.sub(r'@\d+','@',str(x))) for x in q]
mx=int(sys.argv[2]) if len(sys.argv)>2 else 0
bad=[]
for f,q in a.items():
    x=nb(b.get(f,[]));q=nb(q);o=[z for z in difflib.SequenceMatcher(None,q,x,False).get_opcodes() if z[0]!='equal'];n=sum(max(j-i,l-k) for t,i,j,k,l in o)
    if n: bad.append(f'{f}:{len(q)}:{n}')
    if n and (n<=mx or f in sys.argv[3:]):
        print('##',f,len(q),len(x),n)
        for t,i,j,k,l in o[:10]: print(' R',i,'; '.join(q[i:j])[:260],'\n O','; '.join(x[k:l])[:260])
print(len(a)-len(bad),'of',len(a),'exact');print(' '.join(bad))
