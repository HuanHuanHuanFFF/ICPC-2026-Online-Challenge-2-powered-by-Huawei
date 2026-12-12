"""Resolution study: can more trajectories using this move family close the gap?"""
from checkpoints import instrument
from assemble import replace,raw
from probe import score
import argparse,subprocess as sp,csv,math

def run():
    p=argparse.ArgumentParser()
    p.add_argument('report')
    p.add_argument('version')
    p.add_argument('pattern')
    p.add_argument('--seconds',type=float,nargs='+',default=[4.2,42.,4.2])
    a=p.parse_args()
    folder=raw/a.report
    folder.mkdir()
    s=instrument(a.version)
    s=replace(s,'void optimizeRoute() {','double horizon;\nvoid optimizeRoute() {')
    s=replace(s,'    auto until = [&](double f)', '''    span=horizon-start;
    timeLimit=horizon;
    auto until = [&](double f)''')
    s=replace(s,'int main() {','''int main(int,char**argv) {
    horizon=atof(argv[1]);seed^=0x313476a1bcb6b801ULL*atoi(argv[2]);''')
    src=folder/'src.cpp'
    exe=folder/'test.exe'
    src.write_text(s,encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2',src,'-o',exe],check=True)
    with (folder/'horizon.csv').open('w',newline='') as f:
        wr=csv.writer(f)
        wr.writerow('name run duration points phase time cost quality risk dual pressure width open'.split())
        for i,case in enumerate(sorted(raw.parent.glob(a.pattern))):
            outputs=[]
            for j,d in enumerate(a.seconds):
                with case.open('rb')as inp:
                    r=sp.run([exe,str(d),str(j)],stdin=inp,capture_output=True,check=True,timeout=8+d)
                assert len(r.stdout.splitlines())==len(r.stderr.splitlines())==5
                points=[]
                for k,(line,info)in enumerate(zip(r.stdout.splitlines(),r.stderr.decode().splitlines())):
                    path=folder/f'{case.stem}.{j}.{k}.out'
                    path.write_bytes(line+b'\n')
                    pts=score(case,path)
                    wr.writerow([case.stem,j,d,pts,*info.split()])
                    points.append(round(pts,4))
                f.flush()
                outputs.append(points)
            print(case.stem,outputs,flush=True)

if __name__=='__main__':run()
