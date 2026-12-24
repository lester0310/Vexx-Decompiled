#!/usr/bin/env python3
"""List the functions of a unit that do not match yet, shortest first, one line of instructions each.

    python3 tools/diff/list_open_functions.py <unit> [max instructions] [min instructions]

Functions with the same instructions are grouped, so one source form can finish a whole group. Local
branches are resolved and relocated operands print as K, so constants and names are NOT compared:
confirm every function with verify_unit.py or the report.
"""
import subprocess,re,sys
OD='build/binutils/powerpc-eabi-objdump'
def score(o):
    x=subprocess.run([OD,'-dr','-M','broadway',o],capture_output=True,text=True).stdout.splitlines()
    R={};f=None;b=0
    for l in x:
        m=re.match(r'([0-9a-f]+) <(.*)>:',l)
        if m: f=m[2];b=int(m[1],16);R[f]=[];continue
        m=re.match(r'\s*([0-9a-f]+):\t((?:[0-9a-f]{2} ){4})\t(.*)',l)
        if m:
            a=int(m[1],16); s=re.sub(r'\s+',' ',m[3]).strip()
            q=re.match(r'(b\S*) (.*?)([0-9a-f]+) <.*>$',s)
            s=re.sub(r'^(b\w+)[+-] ',r'\1 ',s); q=re.match(r'(b\S*) (.*?)([0-9a-f]+) <.*>$',s)
            if q: s=q[1]+' '+q[2]+'@%d'%(int(q[3],16)-b)
            R[f].append(s);continue
        m=re.match(r'\s*[0-9a-f]+: (R_PPC\S+)\s+(\S+)',l)
        if m and R[f]:
            s=R[f][-1]; t=m[2]
            if s.startswith('b') and '@' in s:
                h=s.split('@')[0]
                if h=='bl ': R[f][-1]='bl SYM'
                elif t.startswith('.text'): R[f][-1]=h+'@%d'%(int(t[6:] or '0',16)-b)
                else: R[f][-1]=h+'SYM'
            else: R[f][-1]=re.sub(r'-?\d+(\(r\d+\))?$',lambda k:'K'+(k[1] or ''),s)
    return R
def good(ret,our):
    return {f for f in ret if f in our and ret[f]==our[f]}

def callees(o):
    x=subprocess.run([OD,'-dr',o],capture_output=True,text=True).stdout.splitlines()
    N={};f=None
    for l in x:
        m=re.match(r'[0-9a-f]+ <(.*)>:',l)
        if m: f=m[1];N[f]=[]
        m=re.search(r'R_PPC_REL24\s+(\S+)',l)
        if m and '.text' not in m[1]: N[f].append(m[1])
    return N

def main():
    if len(sys.argv)<2: sys.exit(__doc__)
    unit=sys.argv[1].split('/')[-1]; hi=int(sys.argv[2]) if len(sys.argv)>2 else 40; lo=int(sys.argv[3]) if len(sys.argv)>3 else 0
    target=f'build/GJXP51/obj/game/{unit}.o'
    ret=score(target); ours=score(f'build/GJXP51/src/game/{unit}.o'); done=good(ret,ours); names=callees(target)
    print(f'{len(done)} of {len(ret)} functions have the same instructions')
    groups={}
    for f in ret:
        if f not in done and lo<=len(ret[f])<=hi: groups.setdefault(tuple(ret[f]),[]).append(f)
    for code,fs in sorted(groups.items(),key=lambda g:(len(g[0]),g[1][0])):
        print(f'## {len(code)} instructions, {len(fs)} functions')
        for f in fs: print('  ',f,' '.join(names[f]))
        print('  ',' ; '.join(code))

if __name__=='__main__': main()
