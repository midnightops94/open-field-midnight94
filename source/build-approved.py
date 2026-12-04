#!/usr/bin/env python3
"""Build and verify the twelve approved pack updates against packs/."""
from pathlib import Path
import os, subprocess, sys
root=Path(__file__).resolve().parent.parent
out=Path(sys.argv[1]).resolve();out.mkdir(parents=True,exist_ok=True)
a=Path(os.environ['SDK20']).resolve();b=Path(os.environ['SDK49']).resolve();tool=a/'open-xy/local/toolchain';s=root/'source'
cmds={
'bark':['python3',s/'main/src/bark/build.py','--sdk',a,'--out',out/'bark.pack'],
'fret':['sh',s/'main/src/fret/build.sh',a,out/'fret.pack'],
'plonk':['sh',s/'main/src/plonk/build.sh',a,out/'plonk.pack'],
'organ':['sh',s/'main/src/organ/build.sh',a,out/'organ.pack'],
'virus':['python3',s/'virus/tools/build_new.py','virus','--sdk',b,'--out',out/'virus.pack'],
'wave':['sh',s/'ui/src/wave/build.sh',b,out/'wave.pack'],
'cube':['python3',s/'main/src/cube/build.py',a,tool,out],
'orbit':['python3',s/'ui/tools/build_new.py','orbit','--sdk',b,'--out',out/'orbit.pack'],
'skatter':['python3',s/'main/src/skatter/build.py',a,tool,out],
'split':['python3',s/'main/src/split/build.py',a,tool,out],
'squash':['python3',s/'main/extra/squash/build.py',a,tool,out],
'syrup':['python3',s/'main/src/syrup/build.py','--sdk',a,'--toolchain',tool/'bin','--out',out/'syrup.pack','--build',out/'syrup-objects']}
for n,cmd in cmds.items():
    subprocess.run([str(x) for x in cmd],check=True)
    if (out/(n+'.pack')).read_bytes() != (root/'packs'/(n+'.pack')).read_bytes():
        raise SystemExit(n+' does not match the published pack')
    print(n+': exact match',flush=True)
