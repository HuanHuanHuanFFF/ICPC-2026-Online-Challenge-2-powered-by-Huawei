"""Rerun V35 or the final V44.3 variant on the archived rescue13 suite."""
import argparse
from pathlib import Path
import sys
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
import subprocess as sp
from time import perf_counter
from audit import d, cp, a

root = cp.parent / 'build/cf2291'
cases = sorted((root/'rescue13').glob('*.in'))
assert [c.stem for c in cases] == [x.split()[0] for x in (a/'extreme33.txt').read_text().splitlines()]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('version', choices=['35','44_3_nounroll'], nargs='?', default='35')
v = parser.parse_args().version
work = root/'follow14'/('verify'+v)
work.mkdir(exist_ok=True, parents=True)
exe = work/'solve.exe'
sp.run(['g++','-std=gnu++23','-O2',cp/'solvers'/source_name(v),'-o',exe],check=True)
records = []
for case in cases:
    start = perf_counter()
    data = sp.run([exe],input=case.read_bytes(),capture_output=True,check=True,timeout=9)
    elapsed = perf_counter()-start
    out = work/(case.stem+'.out')
    out.write_bytes(data.stdout)
    report = sp.run([root/'score.exe',case,out],capture_output=True,text=True,timeout=8)
    message = ' '.join((report.stdout+report.stderr).split())
    assert 'valid: yes' in message or 'token-cost budget exceeded' in message, message
    records.append(f'{case.stem} {data.returncode} {elapsed:.3f} {report.returncode} {message[:100]}')
(d/f'extreme{v}.txt').write_text('\n'.join(records)+'\n',encoding='utf8',newline='\n')
print('V'+v,sum('valid: yes' in s for s in records),len(records))
