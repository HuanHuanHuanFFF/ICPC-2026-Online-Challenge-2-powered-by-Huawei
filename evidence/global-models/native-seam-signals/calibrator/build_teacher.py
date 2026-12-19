#!/usr/bin/env python3
"""Byte-checked original owned teacher. A pseudo-clock counts RNG calls and native deadlines,
so two replays with the same input/seed have the identical packet trace independent of CPU speed."""
import argparse,hashlib,json,subprocess
from pathlib import Path
H=Path(__file__).resolve().parent;repo=H.parents[3];p=argparse.ArgumentParser();p.add_argument('--tmp',type=Path,required=True);a=p.parse_args();a.tmp.mkdir(parents=True,exist_ok=True)
base=repo/'solvers/submitted/402677798-GaleBarge.cpp';data=base.read_text();sha=lambda b:hashlib.sha256(b).hexdigest()
assert sha(base.read_bytes())=='1f530676f841925e1b7d2f4e32ca1070b8981ae4b12101cf8dc2fe3106e30de3';src=a.tmp/'fixed-teacher.cpp';exe=a.tmp/'fixed-teacher'
one='qj X zh{F clock()*(1./CLOCKS_PER_SEC zl';two='static uint64_t calRngTicks=0,calQueries=0;struct CalReceipt{~CalReceipt(){fprintf(stderr,"CAL_TEACHER %llu %llu\\n",(unsigned long long)calRngTicks,(unsigned long long)calQueries);}}calReceipt;qj X zh{++calQueries;return 4.52*(calRngTicks+24.*calQueries)/4200000.;}'
three='uint64_t dP=14536031621304249141ULL;';four='uint64_t dP=[](){const char*s=std::getenv("CF_CAL_TEACHER_SEED");if(!s)std::abort();return (uint64_t)std::strtoull(s,nullptr,10);}();'
five='qj uint32_t ek(){dP^=';six='qj uint32_t ek(){++calRngTicks;dP^='
for a0,b0 in [(one,two),(three,four),(five,six)]:assert data.count(a0)==1;data=data.replace(a0,b0)
src.write_text(data);subprocess.run(['g++','-std=gnu++23','-O2','-pipe',str(src),'-o',str(exe)],check=True)
(H/'teacher-build.json').write_text(json.dumps(dict(base_sha256=sha(base.read_bytes()),diagnostic_source_sha256=sha(src.read_bytes()),binary_sha256=sha(exe.read_bytes()),generator_sha256=sha(Path(__file__).read_bytes()),flags='-std=gnu++23 -O2 -pipe',epsilon='native 4.52 pseudo-seconds = 4200000 RNG + 24*clock-query work ticks, event counts recorded; actual CPU differs by case'),sort_keys=True,indent=1)+'\n')
