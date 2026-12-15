"""Summarize action transfer by size; the following counts are not deduplicated."""
from probe import root
from collections import defaultdict
import csv,sys

rows=list(csv.DictReader((root/sys.argv[1]/'table.csv').open()))
gains=defaultdict(float)
counts=defaultdict(list)
for r in rows:
    info=[float(x)for x in r['metrics'].split()]
    k=int(info[0]);gains[k]+=float(r['gain'])
    for j in range(4):counts[k,j].append(info[9+9*j:18+9*j])
print('mode sum | size group | saved requested matched legal cross flip step record normalized gain')
for k in sorted(gains):
    print(k,'%.6f'%gains[k])
    if not k:continue
    for j in range(4):
        col=[sum(x)for x in zip(*counts[k,j])]
        print('   ',j,*map(int,col[:-1]),round(col[-1],5))
