"""Independent checks on the fixed marker contacts, their windows and their grid shifts."""
from hashlib import sha256
from fractions import Fraction as F
import json

from bounds import neg, show
from direct import Fixture


K=99800


def limits(B,p,m):
    low=499*p-1+12500250
    high=low+50000*(499*p-1)
    assert high<=B<=10**15
    L=1/(F(1,100000)+F(250*p,B))
    t=F(499,500)+F(high-low,B)
    eps=abs(F(m)-L)
    assert m-1<K/t<m or (m==53124 and B==118996121939 and m<K/t<m+1)
    assert 0<eps<F('0.39')
    assert F(100000,L)>F('1.14')
    nearest=(1-eps)**2/(2*L*(L+1-eps))-eps**2/(2*L*(L-eps))
    decreasing=eps/(m*L) if m>=L else (m+1-L)/((m+1)*L)
    drift=eps**2/(2*L*(L-eps))
    weak=F(50000*p//1000,B) # one 0.1 unit of missing gain
    assert min(nearest,decreasing)>F('3e-11')
    assert 0<drift<F('4e-11') and weak>F('2e-7')
    assert F(low,B)<F('0.002')
    return L,t,min(nearest,decreasing),weak


def peak(B,p,m):
    low=499*p-1+12500250
    high=low+50000*(499*p-1)
    L,t,margin,_=limits(B,p,m)
    eh=neg(F(high,B)+F(499,500))
    el=neg(F(low,B))
    a,b=neg(t)
    j0=K*a/(1-a)
    j1=K*b/(1-b)
    k=int(j0)
    assert 0<k<j0<=j1<k+1<m
    def adjacent(j):
        e=neg(F(low,B)+F(m-j,L))
        w=tuple(100*F(m,K+j)*v for v in e)
        l=tuple(100*F(j,K+j)*v for v in el)
        h=tuple(100*v for v in eh)
        return (w[0]-max(l[1],h[1]),w[1]-max(l[0],h[0])),[show(x[0]) for x in [l,h,w]]
    left,right=adjacent(k),adjacent(k+1)
    assert left[0][0]>right[0][1] or left[0][1]<right[0][0]
    j,chosen=(k,left) if left[0][0]>right[0][1] else (k+1,right)
    a,b=chosen[0]
    assert b-a<F(1,10**28)
    return dict(M=m,B=B,penalty_span=show(t),contact_bound=show(K/t),L=show(L),minimum_log_lower=show(margin),
                peak_j=j,s=m-j,scores=chosen[1],D_floor_12=a*10**12//1,D_ceil_12=-(-b*10**12//1))


def sweep():
    assert 100*49953*neg(F('1.003'))[0]/K>18
    alpha,y=F('0.99799'),F('0.14')
    assert (1+y)/(1+alpha*y+(alpha*y)**2/2)<F('.995')
    result=[]
    seen=set()
    for name,p,begin,end in [('dense',4200,49954,50399),('long',400,49982,87599)]:
        sample=[]
        digest=sha256()
        worst=F(10)
        for m in range(begin,end+1):
            B=-(-(100000*250*p*(4*m-1))//(400001-4*m))
            L,t,margin,_=limits(B,p,m)
            assert m-F(1,4)<=L<m-F('0.24999')
            assert K/t-L<F('.126')
            worst=min(worst,margin)
            seen.add(m)
            digest.update(f'{m},{B},{L},{t}\n'.encode())
            if m in [begin,end,50000,60000,70000,80000]:
                sample.append(peak(B,p,m))
        result.append(dict(name=name,from_M=begin,to_M=end,checked=end-begin+1,budget_sha256=digest.hexdigest(),
                           min_log_margin=show(worst),selected=sample))
    assert seen==set(range(49954,87600))
    assert result[0]['selected'][0]['D_floor_12']>8212466273434
    return dict(unique_M=len(seen),families=result)


def prove(name,p,d,k,m):
    graph=Fixture(name)
    B=graph.B
    b0=graph.Q//500
    assert graph.Q==500*b0 and all(job[0]==b0 for job in graph.jobs)
    assert [x[1] for x in graph.jobs]==[50000]+[0]*499
    assert graph.P[:250]==[1]*250
    nprice=graph.P[249:]
    assert sum(nprice[1:])==499*p-1
    assert nprice[1]==2*p-1 and nprice[2:130]==[2*p]*128
    assert nprice[140:251-k]==[2*p]*(111-k)
    assert all(v>2*p for v in nprice[251-k:250]) and nprice[-1]>p
    assert all(nprice[i]<2*p for i in range(130,140))
    assert (sum(nprice[251-k:])-p*(2*k-1)==sum(2*p-v for v in nprice[130:140]))
    assert all(x==(1,500) for x in graph.win[:250])
    assert graph.win[250:]==[(1,2*i+2*int(name=='eight' and d<i<=129) if i<=139 else 500)
                             for i in range(1,251)]
    assert all(graph.win[249+i][1]<2*i+k for i in range(d+1,130))
    assert max(graph.win[249+i][1] for i in range(1,130))<=260
    dag=set(graph.edges)
    assert len(dag)==len(graph.edges)<=5000
    assert all((i,i+1) in dag for i in range(249))
    assert all((250,i) in dag for i in range(251,500))
    assert all((249+i,500-k) in dag for i in range(1,d+1))
    assert all((i,i+1) in dag for i in range(500-k,499))
    heavy=list(range(d+1,130))+list(range(140,251-k))
    assert all((249+i,249+j) in dag for i,j in zip(heavy,heavy[1:]))
    fine=set(range(130,140))
    restrictions=[(a-249,b-249) for a,b in dag if a-249 in fine and b-249 in fine]
    assert len(restrictions)==4
    # Recover each physical contact from the actual matrices.
    assert all(graph.g[i][j]==graph.r[i][j]==0 for i in range(250) for j in range(250))
    surplus={}
    for i in range(1,251):
        task=249+i
        for j in range(1,251):
            assert graph.g[task][249+j]==0
            assert graph.r[task][249+j]==int(j<i)
        assert graph.g[task][0]==0 and graph.r[task][0]==int(i!=250)
        before={j+1:graph.r[j][task] for j in range(250) if graph.r[j][task]}
        after={j:graph.r[task][j] for j in range(1,250) if graph.r[task][j]}
        assert before.pop(i)==1000
        if i!=250:
            assert after.pop(i)==1000
        for j in range(250):
            assert graph.g[j][task]==100*graph.r[j][task]
            if j:
                assert graph.g[task][j]==100*graph.r[task][j]
        if d<i<=139:
            assert len(before)==len(after)==1
            loc,=before
            assert loc in after and loc<i
            value=before[loc]+after[loc]
            assert nprice[i]*1000==p*value
            assert (value==2000)==(i<=129)
            surplus[i]=(loc,value)
        else:
            assert not before and not after
    assert len({a for a,v in surplus.values()})==len(surplus)
    assert max(a for a,v in surplus.values())<140
    residues={}
    for mask in range(1024):
        chosen={i for i in fine if mask>>(i-130)&1}
        if any(i in chosen and j not in chosen for i,j in restrictions):
            continue
        mass=sum(surplus[i][1] for i in chosen)
        assert mass%5==0 and mass//5 not in residues
        residues[mass//5]=chosen
    assert set(residues)==set(range(400))
    cold=list(range(250,500))+list(range(250))
    hot=[i//2 if not i%2 else 250+i//2 for i in range(500)]
    cl=graph.read(cold)
    ch=graph.read(hot)
    assert cl==(12500250+499*p-1,0,0)
    assert ch==(cl[0]+50000*(499*p-1),49900000,499000)
    top=400*len(heavy)+399
    assert m<=top
    digest=sha256()
    selected=peak(B,p,m)
    assert selected['peak_j']==b0
    example=None
    # Canonical cases: all 400 fine subsets and all suffix sizes. The first
    # exploratory layout is kept as a smaller direct control.
    indices=range(top+1) if name!='first' else sorted({0,1,top,selected['s'],*range(0,top,400)})
    for s in indices:
        units,residue=divmod(s,400)
        late=set(heavy[len(heavy)-units:])|residues[residue]
        gaps={surplus[i][0] if i<=139 else i:249+i for i in late}
        assert len(gaps)==len(late)
        word=[249+i for i in range(1,251) if i not in late]
        for y in range(250):
            word.append(y)
            if y+1 in gaps:
                word.append(gaps[y+1])
        c,g,r=graph.read(word)
        assert c==cl[0]+250*p*s and g==500*s and r==5*s
        digest.update(f'{s},{c},{g},{r}\n'.encode())
        if selected['s']==s:
            example=dict(bill=[c,g,r],word_hash=sha256((' '.join(str(i+1) for i in word)+'\n').encode()).hexdigest())
    return dict(fixture=name,source_sha256=graph.sha,baseline=cl,high=ch,
                direct_words=len(indices),row_sha256=digest.hexdigest(),sample=selected,physical=example)


if __name__=='__main__':
    assert __debug__
    print(json.dumps(dict(sweep=sweep(),physical=[prove('dense',4200,70,45,49954),
         prove('long',400,21,1,87599),prove('first',400,113,1,49982)]),indent=2))
