"""T103. Exact single-tour multiplicity of a changed-edge histogram.
No windows, DAG or budget here. The integer determinant includes fixed-point exclusion.
"""
from junction import *
from coarse import given
from traffic import quota,f0
import angles
from math import factorial as fact,comb
E=HERE/'evidence'
def det_abs(a):
    """Fraction-free integer elimination, common row factors tracked exactly."""
    r=[{j:x for j,x in enumerate(row) if x} for row in a]
    num=den=1
    while r:
        if any(not t for t in r):return 0
        i=min(range(len(r)),key=lambda h:len(r[h]))
        row=r.pop(i);p=min(row,key=lambda j:abs(row[j]));d=row[p]
        num*=abs(d)
        for t in r:
            y=t.get(p,0)
            if not y:continue
            g=math.gcd(y,d);m=d//g;b=y//g
            if m!=1:
                den*=abs(m)
                for j in t:t[j]*=m
            for j,c in row.items():
                v=t.get(j,0)-b*c
                if v:t[j]=v
                elif j in t:del t[j]
            if t:
                z=math.gcd(*t.values())
                if z>1:
                    for j in t:t[j]//=z
                    num*=z
        u=math.gcd(num,den);num//=u;den//=u
    assert num%den==0
    return num//den
def count(n,w,entries,dual=False):
    # n actual tasks, n+1 old gaps. Entries encode changed pairs only.
    row=collections.Counter();col=collections.Counter();m={}
    for a,b,t in entries:
        assert 0<=a<=n//w and 0<=b<=n//w and t>0 and (a,b) not in m
        m[a,b]=t;row[a]+=t;col[b]+=t
    assert row==col
    active=total=closed=den=1
    labels=[];W=[];V=[];T=[]
    for a,d in sorted(row.items()):
        size=min(w,n+1-w*a);h=m.get((a,a),0)
        assert d<=size and 0<=h<=d
        active*=comb(size,d)
        # Number of unrestricted designated row/column permutations before the single-cycle gate.
        total*=sum((-1)**s*comb(d,s)*(fact(d-s)**2//fact(h-s)) for s in range(h+1))
        if h==d:
            closed*=sum((-1)**s*comb(d,s)*fact(d-s-1) for s in range(d))+(-1)**d
            continue
        # The tree minor is affine in each number of locally retained gaps.
        coeff=[(-1)**s*comb(d,s)*(fact(d-s-1)**2//fact(h-s)) for s in range(h+1)]
        labels.append(a);W.append(sum(coeff));V.append(sum(i*v for i,v in enumerate(coeff)))
        T.append(d*W[-1]-V[-1])
    for (a,b),t in m.items():
        if a!=b:den*=fact(t)
    assert total%den==0
    k=len(labels)
    if not k:return active,active*total//den,active*closed
    assert k>=2
    # Fix L0 as the deleted vertex of the Eulerian cofactor.
    # Contract the k-1 unit rows u_i-u_(i+1)+T_i v_i = 0 from 0 to k-2.
    small=[T.copy()];large=[]
    for i,a in enumerate(labels):
        if not i:continue
        L=[(row[a] if j==i else 0)-m.get((a,b),0) for j,b in enumerate(labels)]
        R=[-m.get((a,b),0)*W[j]+(V[j] if i==j else 0) for j,b in enumerate(labels)]
        if dual:large.append(L[1:]+R)
        suffix=0
        for j in range(k-1,-1,-1):
            R[j]+=T[j]*suffix;suffix+=L[j]
        small.append(R)
    H=det_abs(small)
    if dual:
        for i in range(k):
            L=[int(j==i)-int(j==(i+1)%k) for j in range(k)]
            large.append(L[1:]+[int(j==i)*T[j] for j in range(k)])
        assert H==det_abs(large)
    assert closed*H%den==0 and 0<=closed*H<=total,(row,m,W,V,H,den,closed)
    return active,active*total//den,active*closed*H//den
def audit():
    rows=[]
    for n in range(1,9):
        for w in [2,3,4,6]:
            direct=collections.Counter()
            for p in itertools.permutations(range(1,n+1)):
                f=[0]*(n+1)
                for a,b in zip((0,)+p,p+(n+1,)):f[a]=b-1
                direct[tuple(quota(f,w))]+=1
            raw=collections.Counter()
            if n<=7:
                for f in itertools.permutations(range(n+1)):raw[tuple(quota(f,w))]+=1
            for pattern in set(direct)|set(raw):
                a,b,c=count(n,w,pattern,True)
                assert c==direct[pattern] and (not raw or raw[pattern]==b),(n,w,pattern,direct[pattern],(a,b,c),raw[pattern])
            rows.append(dict(n=n,w=w,orders=fact(n),flows=len(direct),head_permutations=sum(raw.values()),notours=len(set(raw)-set(direct))))
            print(n,w,len(direct),len(raw),flush=True)
    write(E/'t103-tiny.csv',rows)
def real():
    stats=[]
    for c in dev():
        z,h=run.readcase(c);jobs,meta=given(c,z)
        for (x,order,cuts),(tag,key) in zip(jobs,meta):
            y=angles.spell(x,order,cuts);f=f0(x,y)
            for w in (1,2,4,8,16):
                edges=quota(f,w)
                begin=time.perf_counter_ns()
                if w==1:t,b,q=1,1,1
                else:t,b,q=count(z.n,w,edges)
                clock=time.perf_counter_ns()-begin
                assert t<=q<=b and q%t==0
                stats.append(dict(case=c,group=tag,key=key,width=w,k=len(cuts),entries=len(edges),cuts=t,assignments=b,
                                paths=q,cut_bits=math.log2(t),additional=math.log2(q//t),path_bits=math.log2(q),
                                assignment_bits=math.log2(b),ns=clock))
        print(c,len(stats),flush=True)
    write(E/'t103-volume.csv',stats)
    summary=[]
    for tag in ('late','strong'):
        for width in (1,2,4,8,16):
            sub=[x for x in stats if x['group']==tag and x['width']==width]
            y=dict(group=tag,width=width,n=len(sub),**{k:float(np.median([x[k]for x in sub]))for k in ('k','entries','cut_bits','additional','path_bits','assignment_bits','ns')})
            summary.append(y);print(y)
    write(E/'t103-summary.csv',summary)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--test',action='store_true');a.add_argument('--run',action='store_true');p=a.parse_args()
    if p.test:audit()
    if p.run:real()
