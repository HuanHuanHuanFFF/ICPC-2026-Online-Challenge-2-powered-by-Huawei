"""Inspect visible pretests. The per-test envelope is not an attainable solution."""
from pathlib import Path
import csv
import statistics
p = Path(__file__).resolve().parents[2]
f=list(csv.DictReader((p/'review/by_test32.csv').open()))
n=list(csv.DictReader((p/'experiments/round14/online.csv').open()))
def best(i,start,end):
 return max((round(float(v['points']),3),v['version']) for v in n[start:end] if int(v['test'])==i)
data=[]
for i,row in enumerate(f[:25],1):
 orig=max(float(row['max32']),best(i,0,50)[0])
 val,version=best(i,50,None)
 data.append([i,orig,val,version,round(val-orig,3),max(orig,val)])
with (p/'experiments/round14/front.csv').open('w',newline='',encoding='utf8') as out:
 w=csv.writer(out,lineterminator='\n')
 w.writerow(['test','before','round14','version','delta','all'])
 w.writerows(data)
print([round(sum(row[k] for row in data),3) for k in [1,2,4,5]])
for r in data:
 if abs(r[4])>=.04:print(*r)
# 报告逐点缺口集中度。
reports = {}
for row in n[50:]:
    v = reports.setdefault(row['submission'], [])
    v.append(row)
out = []
for sid, group in reports.items():
    x = [data[i][-1] - float(row['points']) for i,row in enumerate(group)]
    gap = sorted(x, reverse=True)
    out.append([sid,group[0]['version'],group[0]['official'],round(sum(x),4),
                round(statistics.median(x),5),round(sum(gap[2:]),4),
                1+x.index(gap[0]),round(gap[0],4)])
with (p/'experiments/round14/deficits.csv').open('w',newline='',encoding='utf8') as h:
    w=csv.writer(h,lineterminator='\n')
    w.writerow(['submission','version','points','deficit','median','without_two_largest','largest_case','largest'])
    w.writerows(sorted(out,key=lambda r:-float(r[2])))
