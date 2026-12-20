"""Two-valued loss on all submenus retaining L,H,M,V,Q."""
from check import (HERE,ROOT,CL,CH,T,W,I,G0,D,rV,thermal,Z,L,H,U,M,read,
                   block,bounds,cut,moved)
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations,pairwise
from unittest.mock import patch
import json
import sys
sys.path.insert(0,str(ROOT/"chords/rigidity"))
import planes


def qword():
    w=U.copy()
    for j,h in ((463,487),(481,488),(483,489)):
        w[j-1]=h
    w[484:]=[490,494,493,495,492,496,491,497,481,463,483,485,486,498,499,500]
    return w


Q=qword()
V=moved(L,232)
xq,rq,gq=read(Q)
_,rv,gv=read(V)
hscore=bounds(read(H))
tE=F(gq*D-W*xq-gv*(D-xq),rq*D-I*xq-rv*(D-xq))
aE=F(W-gv-(I-rv)*tE,D)
lines=[(0,F(gq-gv,xq),gv),(0,F(W-gq,D-xq),W-F(W-gq,D-xq)*D),
       (tE,aE,gv-rv*tE),(rV,F(W-I*rV,D),0)]


def setup():
    assert F(19)<tE<20<rV<cut
    assert lines[0][1]>lines[1][1]>0
    for i,(t,a,b) in enumerate(lines):
        roots=[v for v in (L,V,Q,H) if (lambda x,r,g:g==a*x+t*r+b)(*read(v))]
        assert roots==([V,Q],[Q,H],[V,Q,H],[L,V,H])[i]
        assert a>0 and t>=0 and b>=0
    for w in (V,Q,U):
        assert bounds(read(w))[1]<hscore[0]
    for w in (V,Q):
        x,r,g=read(w)
        assert cut*r+(W-cut*I)*x/D>g

def ordinary():
    reports=[]
    for t,a,offset in lines[1:]:
        # Floor each positive coefficient in the lower bounds.
        off=int(1000*offset)
        step=int(T*a)
        risk=int(t*1000)
        assert 22800-234*t>2*step and 47200-2000*t>0
        rep={}
        def record(table,name,desc,h,f,marks,extra,n):
            if name in ("zero","bare"):
                return
            if name=="marked_tail" and desc[0]<=4:
                h-=2
            assert T*f-450000000>=xq
            g=100000*h+marks[0]+22800*extra[0]+47200*n
            r=1000*h+marks[1]+234*extra[0]+2000*n
            if t>20:
                g-=1600*extra[1]
                r-=80*extra[1]
            val=off+100*step*(10*f-9)-(g-G0)*1000+risk*r
            assert val>0
            rep[name]=min(rep.get(name,(10**20,None)),(val,desc))
        with patch.object(planes,"record",record):
            planes.ordinary({})
            planes.terminal({})
        assert len(rep)==4
        reports.append(rep)
    return reports


def bare():
    # Include every possible hot-edge count, so score bounds require no monotonicity in h.
    caps=thermal()
    active=[]
    tests=0
    k=10**13
    lower=[tuple(int(v*k) for v in row) for row in lines]
    for b in range(14):
        z=b+2
        debt={}
        for rest in combinations(range(1,14),b):
            ys=set(rest)|{14,15}
            count=sum(i in ys and j in ys for i,j in pairwise(Z))
            for v in range(count+1):
                debt[v]=min(debt.get(v,10**6),2*sum(14-j for j in rest))
        for v,e in debt.items():
            for a in range(min(7,z)+1):
                for u in range(caps[b][a]+1):
                    f=8*a+a*(a-1)//2+(z-a)*(z-a-3)//2+z-1+e
                    if z in (5,6) and a==4 and u==6:
                        f+=7
                    tail=100000*(u+v-2-(a>0 and v==z-1))-76839*b
                    for n in range(218):
                        for late in (False,True):
                            if late and n<217 and not b or not late and n>216:
                                continue
                            f0=f
                            if late and n<217:
                                f0=max(f+2*(221-n),487-(17+2*n))
                            x=max(0,f0*T-450000000)
                            bonus=0 if late else 8000 if n<=14 else -200000
                            g=tail+47200*n+bonus
                            r=1000*(u+v)+2000*n
                            tests+=1
                            if any(g*k>=p+q*r+h*x for q,h,p in lower):
                                cap=bounds((x,r,g))[1]
                                assert cap<hscore[0]
                                active.append((cap,[z,a,u,v,f,n,late]))
    maximum,where=max(active)
    assert maximum<F("13.311")
    return dict(tests=tests,remaining=len(active),highest=str(maximum),where=where)


if __name__=="__main__":
    setup()
    result=dict(Q=read(Q),V=read(V),lines=[[str(x) for x in row] for row in lines],
                ordinary=ordinary(),bare=bare())
    data=(json.dumps(result,indent=2)+"\n").encode()
    for tag,buf in (("all_or_zero.json",data),("Q.txt",block(Q))):
        path=HERE/tag
        if "--record" in sys.argv:
            with path.open("xb") as f:
                f.write(buf)
        assert path.read_bytes()==buf
        print(sha256(buf).hexdigest(),tag)
