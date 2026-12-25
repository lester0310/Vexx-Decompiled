#!/usr/bin/env python3
"""Compile a unit, count its exact functions and list the others as name:instructions:different.

usage: python3 tools/match/check.py UNIT [MAX] [FUNCTION ...]
With MAX, also print the differences of functions with at most MAX different instructions, and of the named functions.
R is retail, O is ours. A function with a wrong branch target or a call to another function is not exact.
Constants are not compared here: run constants.py.
"""
import difflib, os, re, subprocess, sys
sys.path.insert(0,'tools/draft')
import score
# The compiler can crash without a message and return success. ninja then keeps the old object, so remove an outdated one first.
obj='build/GJXP51/src/game/'+sys.argv[1]+'.o';src='src/game/'+sys.argv[1]+'.cpp'
if os.path.exists(obj) and os.path.exists(src) and os.path.getmtime(src)>os.path.getmtime(obj)-2: os.remove(obj)
r=subprocess.run(['ninja','build/GJXP51/src/game/'+sys.argv[1]+'.o'],capture_output=True,text=True).stdout
for l in [l for l in r.split('\n') if re.search(r'[ch]pp:\d+:',l) and 'warning' not in l][:15]: print(l[:220])
if 'FAILED' in r: sys.exit('does not compile')
if not os.path.exists(obj): sys.exit('the compiler crashed without a message: no object was written')

u=sys.argv[1];a=score.score(f'build/GJXP51/obj/game/{u}.o');b=score.score(f'build/GJXP51/src/game/{u}.o')
nb=lambda q:[re.sub(r'(lis r\d+),-32\d+',r'\1,K',re.sub(r'@\d+','@',str(x))) for x in q]
mx=int(sys.argv[2]) if len(sys.argv)>2 else 0
bad=[]
for f,q in a.items():
    x=nb(b.get(f,[]));q=nb(q);o=[z for z in difflib.SequenceMatcher(None,q,x,False).get_opcodes() if z[0]!='equal'];n=sum(max(j-i,l-k) for t,i,j,k,l in o)
    if n: bad.append(f'{f}:{len(q)}:{n}')
    if n and (n<=mx or f in sys.argv[3:]):
        print('##',f,len(q),len(x),n)
        for t,i,j,k,l in o[:40]: print(' R',i,'; '.join(q[i:j])[:260],'\n O','; '.join(x[k:l])[:260])
r=subprocess.run([sys.executable,os.path.join(os.path.dirname(os.path.abspath(__file__)),'branches.py'),u],capture_output=True,text=True).stdout.strip()
# a function with a wrong branch target is not exact
wrong={l.split(' 0x')[0] for l in r.split('\n')[:-1]}-{x.rsplit(':',2)[0] for x in bad}
bad+=[f'{f}:{len(a.get(f,[]))}:branch' for f in sorted(wrong)]
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import calls
other=calls.sort(u)[0]
bad+=[f'{f}:{len(a.get(f,[]))}:call' for f in sorted({c[0] for c in other}-{x.rsplit(':',2)[0] for x in bad})]
print(len(a)-len(bad),'of',len(a),'exact');print(' '.join(bad))
if r: print('WRONG BRANCH TARGETS (branches.py):',r[:1500])
for f,k,x,y in other[:15]: print('WRONG CALL (calls.py):',f,'instruction',k,'retail',x,'ours',y)
