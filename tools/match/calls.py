#!/usr/bin/env python3
"""List the calls that go to another function than in retail (check.py does not compare the names of call targets).

usage: python3 tools/match/calls.py UNIT...
Only functions with the same instruction count are compared. WRONG: our name is another function in symbols.txt.
NAME: our name is not in symbols.txt. Usually that is the same function and needs a pair in tools/sym_fixups.json, but look at it."""
import re,subprocess,sys
from pathlib import Path
R=Path(__file__).resolve().parents[2]
def calls(path):
    t=subprocess.run([str(R/'build/binutils/powerpc-eabi-objdump'),'-dr','-M','broadway',str(path)],capture_output=True,text=True).stdout
    start={};out={};size={};f=None
    for l in t.split('\n'):
        m=re.match(r'([0-9a-f]+) <(.*)>:',l)
        if m: f=m[2];b=int(m[1],16);start[b]=f;out[f]={};size[f]=0;continue
        if not f: continue
        m=re.match(r'\s+([0-9a-f]+):\s+(?:[0-9a-f]{2} ){4}\s*(\S+)\s*(.*)',l)
        if m:
            size[f]+=1;at=(int(m[1],16)-b)//4
            if m[2]=='bl':
                q=re.match(r'([0-9a-f]+)',m[3]);out[f][at]=int(q[1],16) if q else None
            continue
        m=re.search(r'R_PPC_REL24\s+(\S+)',l)
        if m and at in out[f]:
            q=re.match(r'\.text\+0x([0-9a-f]+)$',m[1]);out[f][at]=int(q[1],16) if q else 0 if m[1]=='.text' else m[1]
    for f in out:
        for k,v in out[f].items():
            if isinstance(v,int): out[f][k]=start.get(v,hex(v))
    return out,size
def compare(unit):
    a,n=calls(R/f'build/GJXP51/obj/game/{unit}.o');b,m=calls(R/f'build/GJXP51/src/game/{unit}.o');r=[]
    for f in a:
        if n[f]!=m.get(f): continue
        r+=[(f,k,a[f].get(k),b[f].get(k)) for k in sorted(set(a[f])|set(b[f])) if a[f].get(k)!=b[f].get(k)]
    return r
def addresses():
    r={}
    for l in open(R/'config/GJXP51/symbols.txt'):
        m=re.match(r'(.+?) = \.\w+:0x([0-9A-Fa-f]+);',l)
        if m: r[m[1]]=int(m[2],16)
    return r
def sort(unit):
    """(wrong calls, calls with an unknown name); a call at another place of the function is left to check.py"""
    ad=addresses();wrong=[];name=[]
    for x in compare(unit):
        if x[2] is None or x[3] is None or (x[2] in ad and ad[x[2]]==ad.get(x[3])): continue
        (wrong if x[3] in ad else name).append(x)
    return wrong,name
if __name__=='__main__':
    for u in sys.argv[1:]:
        u=u.split('/')[-1];w,n=sort(u)
        for t,q in(('WRONG',w),('NAME',n)):
            for f,k,x,y in q: print(f'  {t} {f} instruction {k}: retail {x}, ours {y}')
        print(f'{u}: {len(w)} wrong calls, {len(n)} unknown names')
