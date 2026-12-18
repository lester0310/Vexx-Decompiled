"""usage: probe.py <unit> <cand.cpp> [-s]   (unit e.g. fn_801b13b0, no game/ prefix)

Compiles cand.cpp with the stock ProDG flags into a private run dir and verifies it
against the retail object with verify_unit (--all). Prints `OK SYM N/N` or `FAIL ...`.
-s appends an objdump of the candidate.  Run dir: $NEAR_MATCH_RUN or build/near_match_run.
Safe to call from parallel processes (the run dir key includes the pid)."""
import os, sys, subprocess, hashlib
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
sys.path.insert(0, ROOT + '/tools/search'); import probe_shapes as P
OD = ROOT + '/build/binutils/powerpc-eabi-objdump'
RUN = os.environ.get('NEAR_MATCH_RUN', ROOT + '/build/near_match_run')

def compile_(unit, src):
    h = hashlib.md5((unit + src).encode()).hexdigest()[:10]
    d = f'{RUN}/{unit}/{h}-{os.getpid()}'; os.makedirs(d, exist_ok=True)
    s = f'{d}/x.cpp'; o = f'{d}/{unit}.o'; open(s, 'w').write(src)
    if os.path.exists(o): os.remove(o)
    flags = [a if a not in ('include', 'src') else ROOT + '/' + a for a in P.FLAGS]
    c = subprocess.run([ROOT + '/tools/wibo', P.PRODG_DIR + '/ngccc.exe', *flags, '-c', '-o', o, s],
                       cwd=d, env=dict(os.environ, SN_NGC_PATH=P.PRODG_DIR), capture_output=True, text=True)
    return (o if os.path.exists(o) else None), (c.stdout + c.stderr)

def run(unit, src, show=False):
    o, err = compile_(unit, src)
    if not o: return 'COMPILE_ERROR ' + err[-800:]
    v = subprocess.run(['python3', ROOT + '/tools/verify_unit.py', f'{ROOT}/build/GJXP51/obj/game/{unit}.o', o, '--all'],
                       cwd=ROOT, capture_output=True, text=True)
    r = '\n'.join((v.stdout + v.stderr).strip().splitlines()[-3:])
    if show: r += '\n' + subprocess.run([OD, '-dr', o], capture_output=True, text=True).stdout
    return r

if __name__ == '__main__':
    print(run(sys.argv[1], open(sys.argv[2]).read(), show='-s' in sys.argv))
