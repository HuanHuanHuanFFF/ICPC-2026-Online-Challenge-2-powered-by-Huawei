"""Check the four closures around the unique development five-cut move."""
from junction import *
import check
def main():
    rows=read(HERE/'evidence/t48front-records.csv')
    roots={x['case']:x for x in read(HERE/'evidence/front2-valid.csv')}
    assert len(rows)==len(roots)*8
    assert sum(int(x['pos']) for x in rows)==1
    v=next(x for x in rows if int(x['pos']))
    assert v['shape']=='2143'
    name=v['case'];z,h=run.readcase(name);p=list(map(int,roots[name]['order'].split()))
    a,b,c,d,e=[int(v[k]) for k in 'abcde'];q=sol(z,p)
    results=[];ex=check.scorer()
    for i,j in [(0,0),(0,1),(1,0),(1,1)]:
        l=p[b:c]+p[a:b] if i else p[a:c];r=p[d:e]+p[c:d] if j else p[c:e]
        y=p[:a]+l+r+p[e:]
        o=sol(z,y);assert o and o[2]<=z.B
        data=bench.score(z,[x-1 for x in y])
        status=check.check_record(dict(case=name,input_sha=h,version='T48',order=y,**data),ex)
        assert status['verdict']=='valid'
        m,k=arcs(np.stack([p,y]))
        if i and j:assert abs(o[3]-float(v['score']))<1.e-9
        else:assert o[3]<=q[3]+1.e-10
        results.append(dict(case=name,left=i,right=j,cuts=int(np.sum(m!=k)),quality=o[0],risk=o[1],cost=o[2],tangent=tangent(z,q,o),score=o[3],gain=o[3]-q[3],**status))
    write(HERE/'evidence/t48-fork.csv',results)
    for s in results:print(s)
if __name__=='__main__':main()
