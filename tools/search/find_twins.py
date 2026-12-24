"""Lists open functions whose instructions equal those of a function that already matches.

Use: python3 tools/search/find_twins.py   (needs an up-to-date build/GJXP51/report.json)
"""
import re,subprocess,sys,json,collections,glob
sys.path.insert(0,'tools/draft');import score
R=json.load(open('build/GJXP51/report.json'))
st={}
for u in R['units']:
    n=u['name'].split('/')[-1]
    for f in u.get('functions',[]): st[n,f['name']]=(f.get('fuzzy_match_percent',0)==100,int(f['size']),u['metadata'].get('complete',False))
nm=lambda q:'|'.join(re.sub(r'-?\d+(?=\(r1?\d+\))',lambda m:m[0],re.sub(r'@\d+','@',re.sub(r'(lis r\d+),-32\d+',r'\1,K',str(x)))) for x in q)
from concurrent.futures import ThreadPoolExecutor
us=sorted({u for u,f in st})
def g(u):
    try: return u,score.score(f'build/GJXP51/obj/game/{u}.o')
    except Exception: return u,{}
with ThreadPoolExecutor(6) as ex: A=dict(ex.map(g,us))
done=collections.defaultdict(list);opn=collections.defaultdict(list)
for u,q in A.items():
    for f,x in q.items():
        if (u,f) not in st: continue
        (done if st[u,f][0] else opn)[nm(x)].append((u,f,len(x)))
json.dump({'done':done,'open':opn},open('analysis-notes/runs/twins.json','w'))
c=collections.Counter();b=collections.Counter()
for k,v in opn.items():
    if k in done:
        for u,f,n in v: c[u]+=1;b[u]+=n*4
for k, v in sorted(opn.items(), key=lambda x: x[1][0]):
    if k in done:
        for u, f, n in v: print(u, f, n, '<-', *done[k][0][:2])
