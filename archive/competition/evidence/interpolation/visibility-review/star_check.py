"""Evaluate the published star inputs by reading their physical edge tables directly."""
from decimal import Decimal as D,getcontext
from fractions import Fraction as F
from itertools import product
from pathlib import Path
from hashlib import sha256
import gzip,json,sys

getcontext().prec=78
HERE=Path(__file__).resolve().parent
SOURCE=HERE.parent/'visibility'


def text(m):
    return f'{m//1000}.{m%1000:03d}'


class Star:
    def __init__(self,k):
        self.k=k
        self.n=2*k
        self.budget=round(F(50000*10000)*F(500000,1248)/F(2*k-3,2))
        cut=250*(2*k-3)
        total=200000-cut
        self.quality=[0]*(2*k)
        for j in range(2*k):
            self.quality[j]=min(total,100000)
            total-=self.quality[j]
        self.denom=sum(self.quality)+100000*(2*k-1)
        self.G={(1,2):min(100000,cut)}
        if cut>100000:
            self.G[2,3]=self.G[2,4]=cut-100000
        self.R={}
        for i in range(3,2*k,2):
            self.G[i+1,i]=500
            self.R[i+1,i]=1000
            self.R[i-1,i+1]=self.R[i-2,i+1]=248
        assert all(0<=x<=100000 for x in self.quality)
        assert all(0<=x<=100000 and i!=j for (i,j),x in self.G.items())
        assert all(0<=x<=1000 and i!=j for (i,j),x in self.R.items())
        assert 0<self.budget<=10**15
        # The two slots of each group are isolated by the specified windows.
        # Read the internal arc and all four possible cross-arcs at each seam.
        for i in range(2,2*k,2):
            for matrix in (self.G,self.R):
                x,y=[matrix.get((i,j),0) for j in (i+1,i+2)]
                u,v=[matrix.get((i-1,j),0) for j in (i+1,i+2)]
                assert x+v==y+u
                assert x==u or x==y

    def bytes(self):
        """Reconstruct just the fixed source format, including the 0.5 convention."""
        lines=[f'{self.n} 1 {self.budget}']
        for j,q in enumerate(self.quality,1):
            lines.append(f'{text(q)} {50000*int(j==1)} {10000 if j==2 else 1} 1')
        for matrix in [self.G,self.R]:
            for i in range(1,self.n+1):
                row=['0']*self.n
                for (x,y),v in matrix.items():
                    if i==x:
                        if matrix is self.G: row[y-1]=text(v) if i<=2 else '0.5'
                        else: row[y-1]='1' if v==1000 else '0.248'
                lines.append(' '.join(row))
        lines.append('0')
        for i in range(1,self.n+1,2):
            lines.extend([f'{i} {i+1}']*2)
        return ('\n'.join(lines)+'\n').encode('ascii')

    def raw(self,mask):
        prev=None
        tokens=1
        C=R=0
        H=sum(self.quality)
        for j in range(self.k):
            low=2*j+1
            pair=(low+1,low) if mask>>j&1 else (low,low+1)
            for x in pair:
                o=50000 if x==1 else 0
                C+=o+tokens*(10000 if x==2 else 1)
                tokens+=o
                if prev is not None:
                    H+=self.G.get((prev,x),0)
                    R+=self.R.get((prev,x),0)
                prev=x
        assert C<=self.budget
        return H,C,R

    def points(self,bill):
        h,c,r=bill
        return D(100)*h/self.denom*(-D(c)/self.budget).exp()*(-D(r)/500000).exp()

    def enclosure(self,item):
        h,c,r=item
        z=F(c,self.budget)+F(r,500000)
        assert 0<=z<2
        ratio=F(100*h,self.denom)
        upper=term=F(1)
        for i in range(1,29):
            term*=-z/i
            upper+=term
        return (upper-term*z/29)*ratio,upper*ratio


def run():
    observed=json.loads((SOURCE/'star.json').read_bytes())
    assert len(observed)==248
    tight=[]
    ranges=[]
    traced=small=rows=0
    for k,rec in enumerate(observed,3):
        assert rec['k']==k
        w=Star(k)
        if 'sha256' in rec:
            data=w.bytes()
            assert sha256(data).hexdigest()==rec['sha256']
            if k==250:
                assert gzip.decompress((SOURCE/'star.in.gz').read_bytes())==data
            traced+=1
        # Enumerate both states of the first coordinate and all possible
        # positive counts. Materialize a genuine word for every such pair.
        signed={}
        for lead,t in product((0,1),range(k)):
            key=lead | (((1<<t)-1)<<1)
            h,c,r=w.raw(key)
            signed[lead,t]=h,c,r
            assert h==sum(w.quality)+(1-lead)*250*(2*k-3)+500*t
            assert r==1248*t
            assert c==w.n+9999+50000*(w.n+(1-lead)*9999-lead)
            rows+=1
        if k<=8:
            for mask in range(1<<k):
                assert w.raw(mask)==signed[mask&1,(mask>>1).bit_count()]
                small+=1
        def bound(x):return w.enclosure(signed[x])
        def pts(x):return w.points(signed[x])
        candidates={'full':(1,k-1),'base':(0,0),'next':(0,1),
                    'rest':max(((0,2),(1,k-2)),key=pts)}
        for label,idx in candidates.items():
            assert abs(D(rec[label])-pts(idx))<D('1e-55')
        other=((0,2),(1,k-2))
        gaps=(bound((1,k-1))[0]-bound((0,1))[1],
              bound((0,1))[0]-bound((0,0))[1],
              bound((0,0))[0]-max(bound(x)[1] for x in other))
        assert min(gaps)>F(1,10**8)
        tight.append((min(gaps),k,gaps.index(min(gaps))))
        # Track both directions so the minimizing size is certified, too.
        for i,(u,v) in enumerate([((1,k-1),(0,1)),((0,1),(0,0)),((0,0),(0,2)),((0,0),(1,k-2))]):
            ranges.append((k,i,bound(u)[0]-bound(v)[1],bound(u)[1]-bound(v)[0]))
        # All k+1 good words are fixed. Terminal to any positive singleton
        # changes all pairs but one. Check both isolated edge sets.
        full=(1<<k)-1
        for bit in range(1,k):
            singleton=1<<bit
            changed=full^singleton
            internal=changed.bit_count()
            links=sum(bool((3<<j)&changed) for j in range(k-1))
            assert internal==k-1 and internal+links==2*k-2
    x,k,stage=min(tight)
    chosen,=[q for q in ranges if q[0]==k and q[1]==stage]
    assert all(q==chosen or q[2]>chosen[3] for q in ranges)
    return {'sizes_checked':len(tight),'materialized_tables':traced,
            'count_class_replays':rows,'masks_through_eight':small,
            'lower_bound_min_step':str(D(x.numerator)/x.denominator),
            'strict_floor_1e20':(x*10**20)//1,'attained_at_k':k,
            'comparison':['full-next','next-base','base-rest'][stage]}


if __name__=='__main__':
    result=run()
    print(result)
    raw=(json.dumps(result,indent=2)+'\n').encode()
    file=HERE/'star_check.json'
    if sys.argv[1:]==['--record'] and not file.exists():file.write_bytes(raw)
    else:assert file.read_bytes()==raw
    print(file.name,sha256(raw).hexdigest())
