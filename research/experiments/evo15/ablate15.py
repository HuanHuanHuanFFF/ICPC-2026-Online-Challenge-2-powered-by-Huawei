"""Single-factor test for the initial acceptance target. Generate only diagnostic code."""
from pathlib import Path
import argparse
import hashlib
import csv
import json
import statistics

source = Path(__file__).resolve().parents[2] / 'solvers'/'CF2291A-EvoX-FullA-Astra-V62.cpp'
version = 'b09f86d95a584b4ecc46a38ed7d98498b6e8714e693dbe49165bf95d5e444776'


def once(s, old, new):
    if s.count(old)!=1:
        raise ValueError(old)
    return s.replace(old,new)


def program(mode, cold):
    s=source.read_text(encoding='utf8')
    if hashlib.sha256(s.encode()).hexdigest()!=version:
        raise ValueError('V62 has changed')
    if cold:
        s=once(s, 'style == 0 ? 0.115 :','style == 0 ? 0.035 :')
    if mode=='full':
        return s
    a=s.index('    double start = elapsed();',s.index('static void optimizeScore()'))
    b=s.index('\n}',a)
    s=s[:a]+r'''    // 不做退火前的窗口重排。核对起点排列和随机数状态。
    fprintf(stderr,"%llu", (unsigned long long)rng.state);
    for(int j=1;j<=n;j++) fprintf(stderr," %d",bestRoute[j]);
    fprintf(stderr,"\n");
    anneal(false,0,elapsed()+500.0);
    fprintf(stderr,"%d\n",opportunityBatches);
'''+s[b:]
    s=once(s,'static void anneal(bool','static int opportunityBatches;\nstatic void anneal(bool')
    s=once(s,'        double progress = (now - start) / duration;',r'''        ++opportunityBatches;
        double progress = (now - start) / duration;''')
    if mode=='fixed':
        s=once(s,'''        if (now >= deadline) break;

        ++opportunityBatches;
        double progress = (now - start) / duration;''','''        if (opportunityBatches >= 4096) break;

        double progress = opportunityBatches++ / 4096.0;''')
    return s


def verify(folder,mode):
    result=folder/'result'
    settings=json.loads((result/'run.json').read_bytes())
    rows=[]
    for i,name in enumerate(settings['cases']):
        for rep in range(settings['repeats']):
            runs=[]
            for role in ('base','trial'):
                lines=(result/f'{i}-{rep}.{role}.stderr').read_text().splitlines()
                if len(lines)!=2:
                    raise ValueError('missing start record '+name)
                state,*order = map(int,lines[0].split())
                if sorted(order)!=list(range(1,len(order)+1)):
                    raise ValueError(name)
                runs.append((hashlib.sha256(lines[0].encode()).hexdigest(),int(lines[1])))
            if runs[0][0]!=runs[1][0]:
                raise ValueError('different starts '+name)
            if mode=='fixed' and any(r[1]!=4096 for r in runs):
                raise ValueError('different counts '+name)
            rows.append([name,rep,runs[0][0],runs[0][1]*1024,runs[1][1]*1024])
    with (folder/'starts.csv').open('x',newline='') as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow(['case','repeat','initial_rng_order_sha256','base_attempts','trial_attempts'])
        w.writerows(rows)
    print(mode,len(rows),'same starts. Mean proposals',*[statistics.mean(r[i] for r in rows) for i in [3,4]])


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('mode',choices=['fixed','clock','full'])
    p.add_argument('folder',type=Path)
    p.add_argument('--verify',action='store_true')
    args=p.parse_args()
    if args.verify:
        verify(args.folder,args.mode)
    else:
        args.folder.mkdir()
        for trial in [False,True]:
            f=args.folder/('trial.cpp' if trial else 'base.cpp')
            f.write_text(program(args.mode,trial),encoding='utf8',newline='\n')
