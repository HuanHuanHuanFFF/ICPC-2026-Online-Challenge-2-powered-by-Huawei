"""Sequential run / restart: python bench.py GROUP PROGRAM [FILTER] [arg ...]
Standalone Windows scorer and case files are not copied. No case outside bench[01].
If argument X ends with '/@', replace it with build/cf2291/assemble13/X/<case>.out.
"""
from pathlib import Path
import subprocess as sp, sys, time, re, csv
root=Path(__file__).resolve().parents[3]
base=root/'build/cf2291'
here=base/'assemble13'
group, program=sys.argv[1:3]
filt=sys.argv[3] if len(sys.argv)>3 else '.'
folder=here/group
folder.mkdir(exist_ok=True)
summary=folder/'result.csv'
paired='--paired' in sys.argv[4:]
if paired:
    control=here/(group+'-ctrl')
    control.mkdir(exist_ok=True)
done=set()
if summary.exists():
    with summary.open() as f: done={r['case'] for r in csv.DictReader(f)}
for infile in sorted(base.glob('bench[01]-*.in')):
    name=infile.stem
    if name in done or not re.search(filt,name): continue
    cmd=[str(here/(program+'.exe'))]
    for x in sys.argv[4:]:
        if x=='--paired':
            cmd.append(str(control/(name+'.out')))
            continue
        cmd.append(str(here/x[:-2]/(name+'.out')) if x.endswith('/@') else x)
    out=folder/(name+'.out')
    start=time.perf_counter()
    with infile.open('rb') as src,out.open('wb') as dst,(folder/(name+'.log')).open('wb') as log:
        sp.run(cmd,stdin=src,stdout=dst,stderr=log,check=True,timeout=25)
    secs=time.perf_counter()-start
    if paired:
        if not (control/(name+'.out')).is_file():
            (control/(name+'.out')).write_bytes(out.read_bytes())
        r=sp.run([base/'score.exe',infile,control/(name+'.out')],capture_output=True,text=True)
        (control/(name+'.score')).write_text(r.stdout)
        fields={k:v for k,v in re.findall(r'^(\w+): (.*)$',r.stdout,re.M)}
        with (control/'result.csv').open('a',newline='') as f:
            w=csv.writer(f)
            if not f.tell():w.writerow('case program valid score'.split())
            w.writerow([name,program+'-ctrl',fields['valid'],fields['points']])
    r=sp.run([base/'score.exe',infile,out],capture_output=True,text=True)
    (folder/(name+'.score')).write_text(r.stdout)
    fields={k:v for k,v in re.findall(r'^(\w+): (.*)$',r.stdout,re.M)}
    row=[name,program,fields['valid'],fields['points'],f'{secs:.4f}',fields.get('cost'),fields.get('gain'),fields.get('risk')]
    print(*row,flush=True)
    with summary.open('a',newline='') as f:
        w=csv.writer(f)
        if not f.tell(): w.writerow('case program valid score secs cost gain risk'.split())
        w.writerow(row)
