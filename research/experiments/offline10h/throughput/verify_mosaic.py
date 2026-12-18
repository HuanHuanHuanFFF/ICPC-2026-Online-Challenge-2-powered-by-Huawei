"""Verify segment decomposition, exact deltas and the sign of every positive P19 witness."""
from verify_positive import *
def split(a,b):
    ranks={x:i for i,x in enumerate(a)};s=[ranks[x] for x in b]
    n=len(a);assert len(s)==n
    i=0;segments=[];adjacent=0
    while i<n:
        if s[i]==i:i+=1;continue
        j=s[i];assert j>i
        k=i
        while k<n and s[k]==j+k-i:k+=1
        d=j+k-i;assert d<=n
        assert s[k:d]==list(range(i,j))
        if segments and segments[-1][2]==i:adjacent+=1
        segments.append((i,j,d));i=d
    return segments,adjacent
def audit():
    s=time.process_time();p,_=prepare()
    original={}
    with p.open() as file:
        for raw in file:
            c,_=raw.split()
            for ix in range(3):
                stage,*a=next(file).split()
                original[c,stage]=list(map(int,a))
    archive={}
    with (HERE/'mosaic-orders.txt').open() as file:
        assert next(file).split()[0]=='tiny'
        for row in file:
            case,stage,*out=row.split()
            archive[case,stage]=list(map(int,out))
    base={(r['case'],r['stage']):r for r in read(HERE/'whole.csv')}
    rows=read(HERE/'mosaic.csv');previous=None;signs=0;largest=0
    assert len(rows)==192
    for row in rows:
        n,key=row['case'],row['stage'];src=base[n,key]
        assert row['rows']==src['rows'] and row['rotations']==src['structural']
        if previous!=n:
            limit,exact=info(OLD/'cases'/(n+'.in'));previous=n
        root=original[n,key];before=exact(root)
        after=archive.get((n,key),root)
        score=exact(after)
        assert tuple(x-y for x,y in zip(score,before))==tuple(int(row[x]) for x in ['dg','de','dc'])
        assert int(row['legal'])==1
        moves,border=split(root,after)
        assert len(moves)==int(row['parts']) and border==int(row['contacts'])
        order,h=cmp(score,before,limit);assert order>=0 and (order>0)==(float(row['tangent'])>0)
        signs+=order>0;largest=max(largest,h)
    assert signs==len(archive)
    print('terms',len(rows),'strict',signs,'highest power',largest)
    for stage in ['warm','short','long']:
        sub=[r for r in rows if r['stage']==stage]
        times=[float(r['whole_us']) for r in sub]
        print(stage,len(sub),sum(int(r['parts']) for r in sub),sum(int(r['contacts']) for r in sub),sum(float(r['delta']) for r in sub),statistics.median(times),max(times))
    print('controller CPU',time.process_time()-s)
if __name__=='__main__':audit()
