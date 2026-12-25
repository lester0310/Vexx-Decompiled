#!/usr/bin/env python3
"""Compare the order and the set of the functions in our object with retail. A unit can only be linked when both agree.

usage: python3 tools/match/order.py UNIT..."""
import re,subprocess,sys
from pathlib import Path
R=Path(__file__).resolve().parents[2]
def functions(path):
    t=subprocess.run([str(R/'build/binutils/powerpc-eabi-objdump'),'-t',str(path)],capture_output=True,text=True).stdout
    r=set()
    for l in t.split('\n'):
        m=re.match(r'([0-9a-f]{8}) .{7} \.text\t([0-9a-f]{8}) (?:\.hidden )?(.+)$',l)
        if m and int(m[2],16): r.add((int(m[1],16),m[3]))
    return [n for a,n in sorted(r)]
if __name__=='__main__':
    for u in sys.argv[1:]:
        u=u.split('/')[-1];a=functions(R/f'build/GJXP51/obj/game/{u}.o');b=functions(R/f'build/GJXP51/src/game/{u}.o')
        extra=[x for x in b if x not in a];missing=[x for x in a if x not in b]
        p=[x for x in a if x in b];q=[x for x in b if x in a];first=next((f'{x} (ours: {y})' for x,y in zip(p,q) if x!=y),None)
        if not(extra or missing or first): print(f'{u}: same order, {len(a)} functions');continue
        print(f'{u}: retail {len(a)}, ours {len(b)}; order '+(f'differs from {first}' if first else 'agrees'))
        for t,x in(('only in ours',extra),('only in retail',missing)):
            if x: print(f'  {t}: '+' '.join(x[:12])+(' ...' if len(x)>12 else ''))
