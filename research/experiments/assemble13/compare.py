"""python compare.py BASELINE OTHER1 ... ; intersect cases to compare like with like."""
from pathlib import Path
import sys,csv
b=Path(__file__).resolve().parents[3]/'build/cf2291/assemble13'
names=sys.argv[1:] or ['v7','tile1']
data=[]
for name in names:
    with (b/name/'result.csv').open() as f:
        data.append({row['case']:float(row['score']) for row in csv.DictReader(f)})
cases=sorted(set.intersection(*(set(d) for d in data)))
print('%-16s'%'case',*(f'{n:>11}' for n in names))
for c in cases:
    print(f'{c:<16} {data[0][c]:>11.6f}',*(f'{d[c]-data[0][c]:+11.6f}' for d in data[1:]))
for subset in ['bench0','bench1','bench']:
    keys=[k for k in cases if k.startswith(subset)]
    if not keys: continue
    nums=[sum(d[k] for k in keys) for d in data]
    print(f"{subset+' '+str(len(keys)):<16} {nums[0]:>11.6f}",*(f'{n-nums[0]:+11.6f}' for n in nums[1:]))
    def rec(d):
        delta=[d[k]-data[0][k] for k in keys]
        w=sum(v>1e-9 for v in delta)
        l=sum(v<-1e-9 for v in delta)
        return f'{w}/{len(delta)-w-l}/{l}'
    print(f'{"w/t/l":<28}',*(f'{rec(d):>11}' for d in data[1:]))
