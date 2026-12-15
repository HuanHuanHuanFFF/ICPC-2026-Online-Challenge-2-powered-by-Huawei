"""Record observational scores at phase boundaries on a development set."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from probe import root,score,work
from assemble import auto,replace
import argparse,csv,subprocess as sp

def instrument(v):
    s=(auto/'solvers'/source_name(v)).read_text(encoding='utf8')
    s=replace(s,'void optimizeRoute() {',r'''
void logStage(int step) {
    double f=0;
    for(int j=0;j<=n;++j)f+=globalSearch::loss[best.a[j]][best.a[j+1]];
    cerr<<step<<" "<<elapsed()<<" "<<best.cost/double(budget)<<" "<<best.quality<<" "
        <<best.risk<<" "<<f<<" "<<costScale*n/edgeScale<<" "
        <<(double(chainPath::chains.size())/n)<<" "<<double(globalSearch::numArcs)/n/(n-1)<<"\n";
    for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
}
void optimizeRoute() {''')
    s=replace(s,'    // 用预处理后仍可能相邻的有向边比例分配各阶段时间。',
                 '    logStage(0);\n    // 用预处理后仍可能相邻的有向边比例分配各阶段时间。')
    if s.index('    bool broad=open>.85')<s.index('    if(!tight && !pins) twin::run(end);'):
        s=replace(s,'    int width=policy.bridgeWidth;','    logStage(1);\n    int width=policy.bridgeWidth;')
    else:
        s=replace(s,'    bool broad=open>.85','    logStage(1);\n    bool broad=open>.85')
    slot='    if(!tight)defect::'+('orbit' if 'if(!tight)defect::orbit' in s else 'surge')
    s=replace(s,slot,'    logStage(2);\n'+slot)
    s=replace(s,'    slot13::tail(timeLimit);','    logStage(3);\n    slot13::tail(timeLimit);\n    logStage(4);')
    s=s[:s.index('    const auto &ans = best.cost <= budget ?')]+'''    return 0;
}
'''
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('inputs')
    p.add_argument('--version',default='v10')
    a=p.parse_args()
    folder=root/a.name
    folder.mkdir()
    source=folder/'stages.cpp'
    exe=folder/'test.exe'
    source.write_text(instrument(a.version),encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2',source,'-o',exe],check=True)
    with (folder/'stages.csv').open('w',newline='') as f:
        w=csv.writer(f)
        w.writerow('name points phase time cost quality risk dual pressure width open'.split())
        for case in sorted((root/a.inputs).glob('*.in')):
            with case.open('rb') as fin:
                r=sp.run([exe],stdin=fin,capture_output=True,check=True,timeout=6)
            assert len(r.stdout.splitlines())==len(r.stderr.splitlines())==5
            vs=[]
            for i,(line,diag) in enumerate(zip(r.stdout.splitlines(),r.stderr.decode().splitlines())):
                dest=folder/f'{case.stem}.{i}.out'
                dest.write_bytes(line+b'\n')
                pts=score(case,dest)
                vs.append(pts)
                w.writerow([case.stem,pts,*diag.split()])
            print(case.stem,*[round(v,4)for v in vs],flush=True)
            f.flush()
