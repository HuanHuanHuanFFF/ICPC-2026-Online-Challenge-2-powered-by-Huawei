"""Exhaust and price the three unconstrained-cut cases not closed by a single recenter."""
from junction import *
from fractions import Fraction as F
def compare(z,a,b):
    # Return sign of log(score(a)/score(b)) by a rational enclosure.
    if a[:3]==b[:3]:return 0
    x=F(a[0]-b[0],a[0]+b[0])
    v=F(b[1]-a[1],500000)+F(b[2]-a[2],int(z.B))
    if not x:return 1 if v>0 else -1 if v<0 else 0
    assert abs(x)<1
    y=x
    for k in range(1,99,2):
        v+=2*y/k;y*=x*x
        err=2*abs(y)/((k+2)*(1-x*x))
        if abs(v)>err:return 1 if v>0 else -1
    raise ValueError('inconclusive')
def brute(z,root,cuts):
    b=[root[i:j] for i,j in zip(cuts,cuts[1:])]
    p={t:i for i,q in enumerate(b) for t in q};need=[0]*len(b)
    for u,v in z.edges:
        l=p.get(u+1,-1);r=p.get(v+1,-1)
        if l>=0 and r>=0 and l!=r:need[r]|=1<<l
    lo=[max(int(z.windows[x-1,0])-j for j,x in enumerate(q)) for q in b]
    hi=[min(int(z.windows[x-1,1])-j for j,x in enumerate(q)) for q in b]
    def visit(chosen,a):
        if chosen==(1<<len(b))-1:
            x=a+root[cuts[-1]:];y=sol(z,x);assert y
            if y[2]<=z.B:yield (x,y)
            return
        for i,q in enumerate(b):
            if (chosen>>i)&1 or need[i]&~chosen or not lo[i]<=len(a)<=hi[i]:continue
            yield from visit(chosen|1<<i,a+q)
    return list(visit(0,root[:cuts[0]]))
def validate():
    failed=[x for x in read(HERE/'evidence/junction-recenter.csv') if x['cert']=='0']
    assert len(failed)==3
    rows=[]
    for x in failed:
        c=x['case'];z,h,a,b,items=sections(c,17)
        q,o,u,cut=next(y for y in items if y[0]['index']==x['index'])
        raw=sol(z,o);v=sol(z,u)
        ranks=brute(z,o,cut);tops=raw;win=o
        for order,score in ranks:
            if compare(z,score,tops)>0:tops=score;win=order
        assert all(compare(z,tops,k)>=0 for _,k in ranks)
        opt=max(tangent(z,raw,k) for _,k in ranks)
        assert opt==tangent(z,raw,v)
        print(c,x['index'],len(ranks),v[-1],tops[-1],tops[-1]-v[-1])
        rows.append(dict(case=c,input_sha=h,index=x['index'],cuts=len(cut),valid=len(ranks),tangent=opt,oldD=v[0],oldE=v[1],oldC=v[2],newD=tops[0],newE=tops[1],newC=tops[2],old=v[-1],score=tops[-1],strict=compare(z,tops,v),root=' '.join(map(str,o)),original=' '.join(map(str,u)),order=' '.join(map(str,win))))
    write(HERE/'evidence/junction-resolved.csv',rows)
if __name__=='__main__':validate()
