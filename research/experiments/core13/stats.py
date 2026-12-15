"""Per-family evidence, resampling whole independent inputs rather than repeats."""
from pathlib import Path
import argparse, csv, statistics as stat, math, random
from collections import defaultdict
from probe import root

def group(name):
    if name.startswith('bind'):return name.split('-')[0]
    return name
def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('reports',nargs='+')
    parser.add_argument('--brief',action='store_true')
    args=parser.parse_args()
    for name in args.reports:
        cases=defaultdict(list)
        with (root/name/'pairs.csv').open() as f:
            rows=list(csv.DictReader(f))
        for r in rows:cases[r['case']].append(float(r['delta']))
        family=defaultdict(list)
        print(name,'N',len(cases),'pairs',len(rows))
        for key,vals in cases.items():
            avg=stat.mean(vals)
            family[group(key)].append(avg)
            if not args.brief:print(f'{key:24} {avg:+.4f}  {min(vals):+.4f}..{max(vals):+.4f}')
        grouped=[stat.mean(q) for q in family.values()]
        rng=random.Random(1)
        boot=sorted(math.fsum(rng.choices(grouped,k=len(grouped))) for _ in range(5000))
        tot=math.fsum(grouped)
        print('by map %.4f w/l %d/%d, omit best %.4f, worst %.4f, bootstrap descriptive %.4f..%.4f'%(
            tot,sum(t>1e-8 for t in grouped),sum(t<-1e-8 for t in grouped),
            tot-max(grouped),min(grouped),boot[125],boot[-126]))
        variance=[stat.variance(v) for v in cases.values() if len(v)>1]
        if variance: print('pair pooled within-case sd %.4f'%math.sqrt(stat.mean(variance)))
        print('sum by repetition',*[round(math.fsum(float(r['delta']) for r in rows if r['repeat']==str(i)),4)
                                    for i in range(max(map(len,cases.values())))])

if __name__=='__main__':main()
