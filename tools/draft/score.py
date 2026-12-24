"""score(obj) -> {fn: instructions}: local branches resolved, relocs as type only (names listed apart)"""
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
