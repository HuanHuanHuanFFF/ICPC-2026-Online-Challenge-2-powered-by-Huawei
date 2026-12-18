from scan import *
from fractions import Fraction
def checker():
    path=out/(sys.argv[1] if len(sys.argv)>1 else 'pareto.csv')
    rows=read(path)
    assert len(rows)==2*(3*64+116)
    unresolved=collections.Counter();mx=0
    for line in path.with_suffix('.csv.leaves').read_text().splitlines():
        c,m,r,*x=line.split()
        key=c,m,r;unresolved[key]+=1
        a,g,e,b,h,d,B=map(int,x)
        u=Fraction(b-a,B)+Fraction(d-e,500000)
        s=y=Fraction(1)
        for j in range(1,81):
            y*=u/j;s+=y
            if j%2 and g*s>=h:break
        else:raise ValueError('could not certify '+line)
        mx=max(mx,j)
    print('extra Taylor certificates',sum(unresolved.values()),'highest degree',mx)
    for r in rows:assert unresolved[r['case'],r['mode'],r['rev']]==int(r['unresolved'])
    ans=[]
    for m in [51,52,53,100]:
        items=[r for r in rows if int(r['mode'])==m]
        best=collections.defaultdict(float)
        for r in items:
            assert int(r['cost'])<=int(r['budget'])
            best[r['case']]=max(best[r['case']],float(r['gain']))
        val=lambda key:np.array([float(r[key]) for r in items])
        info=dict(mode=m,total=len(items),complete=int(val('ok').sum()),improved=sum(t>1.e-8 for t in best.values()),sum=sum(best.values()),maxlabel=int(val('largest').max()),mean=val('labels').mean(),maxStored=int(val('labels').max()),dominated=int(val('dominated').sum()),price=int(val('price').sum()),us=val('ns').mean()/1000)
        print(info);ans.append(info)
    save(out/(path.stem+'-summary.csv'),ans)
if __name__=='__main__':checker()
