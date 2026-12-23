"""Verify the inequalities for a single native tail fixture and its two free prices."""
import gzip
from hashlib import sha256
import json
from fractions import Fraction as F
from pathlib import Path
import sys
from tempfile import TemporaryDirectory

from bounds import continuous,diff,nexp,scale,show
from tail import BASE,QUALITY,X,Z,A,low,mid,high,prices,fold,data,physical,readouts

U=50000
H=10000
CAP=499000
D=22935370
W=66745688
r=14
m=243
TARGET=171468
C0=10043328
B=C0+U*W
G0=13314
GM=17155539
G1=49900000
P=[0]+prices
add=[0]*7+[468]+[2000]*7


def score(c,g,e):
    return scale(F(100*(QUALITY+g),QUALITY+G1),nexp(F(c,B)+F(e,500000)))


def amount(i,d):
    # i starts at one. d is the number of mobile receivers after X_i.
    return H*d+sum(P[m-d+i+1:])


def scalar_certificate():
    assert len(P)==m+1 and len(add)==r+1
    assert all(P[i]==H for i in range(m-r,m+1))
    v=lambda k: H*k+sum(P[1:k+1])
    for i in range(1,r+1):
        for d in range(m+1):
            assert amount(i,d)==v(m+i)-v(m-d+i)
    assert sum(amount(i,m) for i in range(1,r+1))==W
    assert sum(amount(i,86) for i in range(1,r+1))==D
    assert D*CAP-TARGET*W==16
    assert (G0-GM)*CAP+(G1-G0)*TARGET==48
    # If the last X has <14 receivers after it, the tail has no anchor.
    for x in range(1,14):
        assert CAP*sum(amount(i,m) for i in range(1,x+1))>W*(2000*x+13000+sum(add))
    assert CAP*7*86*H>W*(13000+sum(add))
    assert max(i+j for i,j in zip(fold,fold[1:]))==r+2
    # Include slot 486 (offset zero). A full Z-Z edge can straddle the boundary.
    # k receivers in these 15 slots, q of their consecutive pairs are full edges.
    floor_tail=None
    for k in range(2,r+1):
        for q in range(1,k):
            # With one edge neither endpoint gets charged twice.
            c=H*((r-2)*q*(2 if q==1 else 1)+k*(k-1)//2)
            assert c*CAP>W*q*1000
            floor_tail=min(floor_tail or c*CAP-W*q*1000,c*CAP-W*q*1000)
    # When y>=14, bound C below and E above simultaneously for all words.
    number=0
    closest=[]
    for x in range(r+1):
        for y in range(r,m+1):
            if (x==r)!=(y==m):
                continue
            for t in [0]+list(range(7,15)):
                if t and (x>=t or y>86 or (y==86)!=(t==14)):
                    continue
                if y==86 and t!=14:
                    continue
                d=[m]*x+[86]*max(t-x,0)+[y]*(r-max(x,t))
                assert len(d)==r
                c=sum(amount(i,v) for i,v in enumerate(d,1))
                e=1000*(2*x+2*y-r-1)+sum(add[x+1:t+1])
                number+=1
                z=CAP*c-e*W
                if x==r:
                    assert (y,t,c,e,z)==(m,0,W,CAP,0)
                    continue
                assert z>0,(x,t,y,z)
                closest.append((z,x,t,y,c,e))
    closest.sort()
    assert closest[0]==(16,0,14,86,D,TARGET)
    assert closest[1][0]>16 and floor_tail>16
    return {'regions':number,'lowest_positive_two':closest[:2],'tail_edge_lower':floor_tail}


def physical_certificate():
    raw=gzip.decompress((BASE/'tail.in.gz').read_bytes())
    assert raw==data()
    here=BASE.parent/'structural-discovery'/'scripts'
    assert sha256((here/'judge.py').read_bytes()).hexdigest()=='90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3'
    sys.path.insert(0,str(here))
    from judge import Instance
    with TemporaryDirectory() as f:
        path=Path(f)/'instance.in'
        path.write_bytes(raw)
        g=Instance(path)
    assert (g.n,g.L,g.B,g.Q)==(500,1,B,QUALITY)
    assert all(0<=q<=100000 and 0<=o<=U and 1<=p<=H and t==1 for q,o,p,t in g.items)
    assert all(0<=e<=1000 and 0<=h<=100000 for e,h in zip(g.R,g.S,strict=True))
    assert all(g.R[i*501]==g.S[i*501]==0 for i in range(500))
    assert all(g.windows[i-1]==(i,500) for i in Z)
    assert all(g.windows[i-1]==(i,i) for i in A)
    assert all(g.windows[i-1]==(1,500) for i in X)
    assert len(g.edges)==255
    report={'uncompressed_sha256':sha256(raw).hexdigest(),'output_sha256':{}}
    corner=physical(Z[:230]+X[:1]+Z[231:]+Z[230:231]+X[1:])
    for name,w,expect in [('low',low,(C0,G0,0)),('high',high,(B,G1,CAP)),
                          ('mid',mid,(C0+U*D,GM,TARGET)),('corner',corner,(C0+U*250000,100000,1000))]:
        word=(' '.join(map(str,w))+'\n').encode()
        mres=g.judge(word)
        assert readouts(w)==expect==(mres['cost'],mres['quality_milli']-g.Q,mres['risk_milli'])
        assert mres['valid']
        report[name]=mres
        report['output_sha256'][name]=sha256(word).hexdigest()
    return report


def optimality():
    # Majorant H(j) from E. Its derivative has the sign of a decreasing affine function.
    t=F(B-C0,B)+F(CAP,500000)
    critical=CAP*(1/t-F(QUALITY+G0,G1-G0))
    assert 171000<critical<172000
    def Henv(j):
        return scale(F(100,QUALITY+G1)*(QUALITY+G0+F(G1-G0,CAP)*j),nexp(F(C0,B)+t*j/CAP))
    left=Henv(171000)
    right=Henv(172000)
    midval=score(C0+U*D,GM,TARGET)
    lo=score(C0,G0,0)
    hi=score(B,G1,CAP)
    assert midval[0]>max(left[1],right[1]) and hi[0]>lo[1]
    best=diff(midval,hi)
    rho=F(10120013,3408509470013)
    upper=continuous(rho,F('1.998')-rho)[0]
    residual=diff(upper,best)
    assert 0<residual[0] and residual[1]<F('0.000000398')
    return {'endpoints':[show(*lo),show(*hi)],'winner':show(*midval),
            'critical_millirisk':show(critical,critical),'competitor_brackets':[show(*left),show(*right)],
            'loss':show(*best),'gap_to_upper_bound':show(*residual)}


if __name__=='__main__':
    print(json.dumps({'scalar':scalar_certificate(),'physical':physical_certificate(),
                      'true_score':optimality()},indent=2))
