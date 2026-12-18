"""usage: batch.py <unit> <dir>  -- probes every .cpp in dir in parallel"""
import sys,os,glob,concurrent.futures as cf
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import probe
u=sys.argv[1]; fs=sorted(glob.glob(sys.argv[2]+'/*.cpp'))
with cf.ThreadPoolExecutor(6) as ex: res=list(ex.map(lambda p:(os.path.basename(p),probe.run(u,open(p).read()).splitlines()[-1]),fs))
for n,r in res: print(n,r)
