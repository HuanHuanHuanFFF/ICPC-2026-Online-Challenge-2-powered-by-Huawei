"""Stage quality and residual headroom on unrestricted synthetic development data."""
from assemble import auto, raw, replace
from probe import score,build
import argparse, subprocess as sp, csv

def lens():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V9.cpp').read_text(encoding='utf8')
    s=replace(s,'void optimizeRoute() {',r'''
double logbudget;
int mode;
void checkpoint(int stage) {
    if(best.cost>budget)exit(2);
    if(!rescue13::valid(best))exit(3);
    Route r=best;
    r.measure();
    if(r.cost!=best.cost||r.risk!=best.risk||r.quality!=best.quality)exit(4);
    double f=0,g=0;
    for(int i=0;i<=n;++i) {
        int x=r.a[i],y=r.a[i+1];
        f+=globalSearch::loss[x][y];
        g+=globalSearch::charge[x][y];
    }
    cerr<<stage<<' '<<elapsed()<<' '<<best.cost/double(budget)<<' '<<best.quality<<' '<<best.risk
        <<' '<<f<<' '<<g<<' '<<costScale*n/edgeScale<<' '<<chainPath::chains.size()<<' '<<moved<<'\n';
    for(int i=1;i<=n;++i)cout<<r.a[i]<<(i==n?'\n':' ');
}
void optimizeRoute() {''')
    s=replace(s,'    chainPath::solve(false, 76, start + 0.080 * span);',
              '    checkpoint(0);\n    chainPath::solve(false, 76, start + 0.080 * span);')
    s=replace(s,'    chainPath::solve(true, 76, start + 0.160 * span);',
              '    chainPath::solve(true, 76, start + 0.160 * span);\n    checkpoint(1);')
    s=replace(s,'    double end = until(mix);','''    if(!tight && mode==1)mix=.08;
    if(!tight && mode==2)mix=.77;
    if(!tight && mode==3)mix=.35;
    if(!tight && mode==4)mix=.17;
    if(mode==5)span=logbudget;
    if(mode>=1&&mode<5)routeEnd=.982;
    double end = until(mix);''')
    s=replace(s,'    defect::campaign(until(routeEnd),policy.bridgeWidth);','''    checkpoint(2);
    defect::campaign(until(routeEnd),policy.bridgeWidth);
    checkpoint(3);
    if(mode==5)timeLimit=until(1);''')
    s=replace(s,'    slot13::tail(timeLimit);','''    checkpoint(4);
    slot13::tail(timeLimit);
    checkpoint(5);''')
    s=s[:s.index('int main() {')]+'''
int main(int,char **argv) {
    mode=atoi(argv[1]);
    logbudget=atof(argv[2]);
    readInput();
    solve();
}
'''
    return s

def main():
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--extra',type=int,default=30)
    p.add_argument('--modes',default='05')
    p.add_argument('--inputs',default='bench0-*.in')
    a=p.parse_args()
    d=raw/a.name
    d.mkdir()
    source=d/'probe.cpp'
    source.write_text(lens(),encoding='utf8')
    exe=d/'probe.exe'
    sp.run(['g++','-std=gnu++23','-O2',source,'-o',exe],check=True)
    with (d/'table.csv').open('w',newline='') as f:
        w=csv.writer(f)
        w.writerow('name mode points stage elapsed fraction quality risk dual charge pressure chains moves'.split())
        for i,c in enumerate(sorted(build.glob(a.inputs))):
            for m in a.modes[::1-2*(i%2)]:
                with c.open('rb') as inp:r=sp.run([exe,m,str(a.extra)],stdin=inp,capture_output=True,check=True,timeout=a.extra+8)
                scores=[]
                logs=r.stderr.decode().splitlines()
                for j,s in enumerate(r.stdout.splitlines()):
                    dest=d/f'{c.stem}.{m}.{j}.out'
                    dest.write_bytes(s+b'\n')
                    value=score(c,dest)
                    scores.append(round(value,4))
                    w.writerow([c.stem,m,value,*logs[j].split()])
                assert len(scores)==len(logs)==6
                f.flush()
                print(c.stem,m,scores,flush=True)

if __name__=='__main__':main()
