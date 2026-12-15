from prepare import a,r
import csv,statistics,sys,itertools
fd=sys.argv[1]
rows=list(csv.DictReader((r/fd/'submissions.csv').open(encoding='utf8')))
res=[]
for h,it in itertools.groupby(rows,key=lambda z:z['handle']):
    ss=[z for z in it if float(z['score'] or 0)>0]
    k=next(i for i,z in enumerate(ss) if float(z['score'])>=910)
    best=ss[k]
    inc=[]
    for j,z in enumerate(ss[k+1:],k+1):
        delta=round(float(z['score'])-float(best['score']),3)
        if delta<=0:continue
        inc.append((delta,j,z,best))
        best=z
    big,i,z,b=max(inc,key=lambda q:q[0])
    after=ss[i+1:i+6]
    follow=statistics.median([float(t['score']) for t in after]) if len(after)>=3 else None
    res.append(dict(rank=z['rank'],handle=h,first=ss[k]['score'],peak=best['score'],records=len(inc),maxstep=big,before=b['id'],after=z['id'],ms1=b['ms'],ms2=z['ms'],mem1=b['bytes'],mem2=z['bytes'],nextmedian=follow,small_net=round(sum(t[0] for t in inc if t[0]<.5),3),exclmax=round(sum(t[0] for t in inc)-big,3)))
with (a/(fd+'-increments.csv')).open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=res[0],lineterminator='\n');w.writeheader();w.writerows(res)
for x in res: print(x['rank'],x['records'],x['maxstep'],x['small_net'],x['exclmax'])

