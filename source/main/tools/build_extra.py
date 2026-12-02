import argparse, hashlib, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
cli=argparse.ArgumentParser()
cli.add_argument('tree', type=Path)
cli.add_argument('output', type=Path)
cli.add_argument('--sdk20', type=Path, required=True)
cli.add_argument('--sdk49', type=Path, required=True)
cli.add_argument('--compare', type=Path)
cli.add_argument('devices', nargs='+', choices=('ampig','squash'))
a=cli.parse_intermixed_args()
src=a.tree.resolve(); out=a.output.resolve(); s20=a.sdk20.resolve();s49=a.sdk49.resolve()
bf=s20/'open-xy/local/toolchain'
def build(d):
 root=src/'extra'/d
 dest=out/d
 dest.mkdir(parents=True,exist_ok=True)
 pack=dest/(d+'.pack')
 cmd=['python','build.py',s20,bf,dest]
 with (dest/'build.log').open('w') as f:
  r=subprocess.run(cmd,cwd=root,stdout=f,stderr=f)
  if r.returncode: return d+' BUILD FAILED'
  subprocess.run(['python','-I',s49/'tools/pack_build.py','check','--pack',pack],stdout=f,stderr=f,check=True)
 blob=pack.read_bytes()
 exact='' if a.compare is None else ' exact' if (a.compare/pack.name).read_bytes()==blob else ' DIFFERENT'
 return f'{d} {len(blob)} {hashlib.sha256(blob).hexdigest()}{exact}'
with ThreadPoolExecutor(6) as pool:
 for x in pool.map(build,a.devices):print(x,flush=True)
