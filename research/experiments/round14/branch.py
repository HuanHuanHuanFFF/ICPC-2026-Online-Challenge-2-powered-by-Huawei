"""Counterfactual trajectory experiment, conditional on reaching solve()."""
import concurrent.futures as futures, csv, subprocess, sys
from pathlib import Path

root = Path(__file__).resolve().parents[3]
p = root/'build/cf2291'
d = p/'r14'/'probe'
d.mkdir(exist_ok=True)
code = (root/'research/solvers/CF2291A-Fusion-Prefix-Codex-V42.cpp').read_text(encoding='utf8')
code = code.replace('void solve(double end) {','''int lane;
void solve(double end) {
    double t0=seconds();
    double span=end-t0;
    if(lane) {
        end-=span*.14;
        seed^=lane==1?0x41783319u:0x4abcc549u;
    }
    int snap=0;
''').replace('if(seconds()>end) return;',r'''if(seconds()>end) return;
                if(snap<2 && seconds()-t0>=span*(snap==0?.07:.14)){
                    fprintf(stderr,"%d %.8f %.10f %lld",snap++,seconds()-t0,record*100/(Q+100000.*(n-1)),best.c);
                    for(int j=1;j<=n;j++)fprintf(stderr," %d",best.a[j]);
                    fprintf(stderr,"\n");
                }''').replace('int main() {','int main(int argc,char**argv){lane=atoi(argv[1]);')
(d/'probe.cpp').write_text(code,encoding='utf8')
subprocess.run(['g++','-O2','-std=gnu++23',d/'probe.cpp','-o',d/'probe.exe'],check=True)

def trial(args):
    f,i=args
    key=f.stem+'_'+str(i)
    r=subprocess.run([d/'probe.exe',str(i)],input=f.read_bytes(),capture_output=True,check=True,timeout=7)
    out=d/(key+'.out')
    out.write_bytes(r.stdout)
    (d/(key+'.log')).write_bytes(r.stderr)
    score=subprocess.check_output([p/'score.exe',f,out],text=True)
    assert 'valid: yes' in score
    return float(score.split()[-1]),[line.split() for line in r.stderr.decode().splitlines()]

cases = sorted(Path(sys.argv[1]).glob('*.in'))
jobs = [(f,(j+k)%3) for j,f in enumerate(cases) for k in range(3)]
with futures.ThreadPoolExecutor(max_workers=3) as pool, (d/'summary.csv').open('w',newline='') as h:
    w=csv.writer(h,lineterminator='\n')
    w.writerow('case,mono,a,b,early_a,early_b,chosen,headroom,regret,gain,avg_position_diff'.split(','))
    tasks={key:pool.submit(trial,key) for key in jobs}
    for f in cases:
        (mono,_),(a,u),(b,v)=[tasks[f,i].result() for i in range(3)]
        if len(u)<2 or len(v)<2:continue
        x,y=float(u[1][2]),float(v[1][2])
        chosen=a if x>=y else b
        p1={e:i for i,e in enumerate(u[1][4:])}
        dist=sum(abs(i-p1[e]) for i,e in enumerate(v[1][4:]))/len(p1)
        w.writerow([f.stem,mono,a,b,x,y,chosen,max(a,b)-mono,max(a,b)-chosen,chosen-mono,dist])
        h.flush()
