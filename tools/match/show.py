#!/usr/bin/env python3
"""Print retail functions of a unit in a compact form, with the symbol of each relocation in braces.

usage: python3 tools/match/show.py UNIT FUNCTION [FUNCTION ...]
Float constants of .rodata are shown with their value.
"""
import re,struct,subprocess,sys
D=open('orig/GJXP51/sys/main.dol','rb').read();H=struct.unpack('>18I18I18I',D[:216])
def val(n,double=False):
    m=re.match(r'lbl_(80[0-9A-F]{6})$',n)
    if not m: return ''
    a=int(m[1],16)
    for i in range(18):
        if H[18+i]<=a<H[18+i]+H[36+i]: return '=%.7g'%struct.unpack('>d' if double else '>f',D[H[i]+a-H[18+i]:][:8 if double else 4])[0]
    return ''
u=sys.argv[1];pick=sys.argv[2:]
t=subprocess.run(['build/binutils/powerpc-eabi-objdump','-dr','-M','broadway','--no-show-raw-insn',f'build/GJXP51/obj/game/{u}.o'],capture_output=True,text=True).stdout
for b in re.split(r'\n\n',t):
    m=re.match(r'[0-9a-f]+ <(.*)>:',b.strip())
    if not m or not any(m[1]==p or (p.endswith('*') and m[1].startswith(p[:-1])) for p in pick): continue
    base=int(b.strip().split()[0],16);o=[]
    for l in b.strip().split('\n')[1:]:
        r=re.search(r'R_PPC_(\S+)\s+(\S+)',l)
        if r: o[-1]+=' {'+r[2]+(val(r[2],' lfd' in o[-1]) if ' lf' in o[-1] else '')+'}';continue
        q=re.match(r'\s*([0-9a-f]+):\s+(.*)',l)
        if q: o.append('%x: '%(int(q[1],16)-base)+re.sub(r'\s+',' ',re.sub(r'([0-9a-f]+) <.*?>',lambda z:'@%x'%(int(z[1],16)-base),q[2])))
    print('##',m[1],len(o));print('; '.join(o))
