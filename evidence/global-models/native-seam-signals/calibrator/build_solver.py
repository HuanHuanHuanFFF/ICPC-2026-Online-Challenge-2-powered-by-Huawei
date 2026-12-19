#!/usr/bin/env python3
import argparse,json,subprocess,hashlib
from pathlib import Path
H=Path(__file__).resolve().parent;sha=lambda b:hashlib.sha256(b).hexdigest();p=argparse.ArgumentParser();p.add_argument('--out',type=Path,required=True);a=p.parse_args();a.out.parent.mkdir(exist_ok=True,parents=True);q=json.loads((H/'weights.json').read_text());names=q['feature_names'];models=['static_trained','relational_no_clock','relational'];head='static constexpr double CAL_WEIGHTS[3][22]={\n'+',\n'.join('{'+','.join(repr(q['models'][m][n])for n in names)+'}'for m in models)+'};\n'
base=(H.parent/'duplex.cpp').read_text();i=base.rfind('\nint main(');assert i>0
src=H/'native-edge-calibrator.cpp';src.write_text(base[:i]+ '\n'+head+(H/'solver_core.inc').read_text());subprocess.run(['g++','-std=gnu++23','-O2','-pipe',str(src),'-o',str(a.out)],check=True)
print('single source',src.stat().st_size,sha(src.read_bytes()),'binary',sha(a.out.read_bytes()))
