from pathlib import Path
import csv, subprocess as sp, sys

work = Path(__file__).resolve().parent
build = work.parents[2]/'build'/'cf2291'
root = build/'core13'

def score(case, ans):
    return float(sp.check_output([build/'score.exe',case,ans]).split()[-1])

def run(tag):
    report=root/tag
    report.mkdir()
    exe=report/'probe.exe'
    sp.run(['g++','-std=gnu++23','-O3',work/'probe.cpp','-o',exe],check=True)
    totals=[0.]*5
    with (report/'table.csv').open('w',newline='') as f:
        out=csv.writer(f)
        out.writerow(['name','mode','base','trial','delta','calls','moves','tried','joined','secs','first_log','final_log'])
        for ref in sorted(root.glob('*.base.out')):
            name=ref.name.split('.')[0]
            if len(sys.argv)>2 and name not in sys.argv[2:]:continue
            case=build/(name+'.in')
            base=score(case,ref)
            with (report/(name+'.stderr')).open('wb') as err:
                lines=sp.check_output([exe,ref],stdin=case.open('rb'),stderr=err,timeout=10).splitlines()
            data=(report/(name+'.stderr')).read_text().splitlines()
            ds=[]
            for i,row in enumerate(lines):
                path=report/f'{name}.{i}.out'
                path.write_bytes(row+b'\n')
                trial=score(case,path)
                totals[i]+=trial-base
                ds.append(round(trial-base,4))
                out.writerow([name,i,base,trial,trial-base,*data[i].split()[1:]])
            print(name,ds,flush=True)
            f.flush()
    print('sum',totals)

if __name__=='__main__':
    run(sys.argv[1])
