"""Fork each branch from the same saved V5 route. This is diagnostic extra time."""
import argparse, time, subprocess as sp, csv, shutil
from probe import work, build, root, score
parser=argparse.ArgumentParser()
parser.add_argument('tag')
parser.add_argument('--src',default='fan_test.cpp')
parser.add_argument('--modes',type=int,default=63)
parser.add_argument('--duration',type=float,default=.67)
parser.add_argument('--names',nargs='*')
parser.add_argument('--source-dir',default=str(root))
parser.add_argument('--route-suffix',default='.base.out')
parser.add_argument('--input-dir',default=str(build))
args=parser.parse_args()
d=root/args.tag
d.mkdir()
exe=d/'probe.exe'
shutil.copyfile(work/args.src,d/(work/args.src).name)
for file in work.glob('*.hpp'):shutil.copyfile(file,d/file.name)
sp.run(['g++','-std=gnu++23','-O2','-Wno-return-type',work/args.src,'-o',exe],check=True)
modes=[i for i in range(30) if args.modes>>i&1]
summary=[0.]*len(modes)
with (d/'table.csv').open('w',newline='') as f:
    rows=csv.writer(f)
    rows.writerow(['case','mode','start','finish','gain','metrics'])
    for ref in sorted(type(work)(args.source_dir).glob('*'+args.route_suffix)):
        name=ref.name.split('.')[0]
        if args.names and name not in args.names:continue
        case=type(work)(args.input_dir)/(name+'.in')
        start=score(case,ref)
        with (d/(name+'.stderr')).open('wb') as err:
            lines=sp.check_output([exe,ref,str(args.duration),str(args.modes)],stdin=case.open('rb'),
                                  stderr=err,timeout=10+len(modes)*args.duration).splitlines()
        logs=(d/(name+'.stderr')).read_text().splitlines()
        assert len(logs)==len(lines)==len(modes)
        values=[]
        for z,i in enumerate(modes):
            path=d/f'{name}.{i}.out'
            path.write_bytes(lines[z]+b'\n')
            trial=score(case,path)
            rows.writerow([name,i,start,trial,trial-start,logs[z]])
            values.append(round(trial-start,4))
            summary[z]+=trial-start
        f.flush()
        print(name,values,flush=True)
print('total',summary)
