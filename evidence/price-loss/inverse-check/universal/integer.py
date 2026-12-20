"""Integer audit with a nearest multiple of 10000 and direct absolute costs."""
from hashlib import sha256
from verify import L0,H0,TICKS,CANDIDATE,HERE
import json
import sys


def scalar(m,l,W,N,A):
    assert all(1+min(486,2343//(p+1))<=613-36*p for p in range(13))
    lb,ub,co = (-42300,2953600,65638) if l>0 else (788600,2412400,37700)
    steps=[0]*5
    accepted=[]
    rejected=[]
    minrank=10**10
    for d in range(74,108):
        for s in range(10):
            for lost in range(13):
                if 3200000*(d+s)+700000*lost<=266500000:
                    continue
                for e in range(lost+1):
                    E=lost-e
                    Hbase=H0-d*4860001-s*4870013-e*(650001-s)-E*(700001-d-s)
                    low=L0-lost-14*d-13*s
                    for j in range(min(10,12*s)+1):
                        L=low+j
                        jmin=L*H0-L0*(Hbase+12*s)
                        if jmin>=46*H0:
                            break
                        steps[0]+=1
                        for k in range(5):
                            Mbase=low+50000*(23430000-k*(1+e))+k*d
                            # Ignore outside terms b'd and V', and the rank Z in H.
                            diff0=(Mbase-L)*W-A*(Hbase-L)
                            G=(diff0+5000*W)//(10000*W)
                            rest=diff0-G*10000*W
                            # If possible, |rest/W|<=12*107+24*9+108+110=1718.
                            if abs(rest)>1718*W:
                                continue
                            steps[1]+=1
                            # Z,V' determine the bounded remaining adjustment.
                            for b in range(E+1):
                                pre=rest+b*d*W
                                if pre-12*s*A>110*W or pre+(12+lost)*s*W< -110*W:
                                    continue
                                steps[2]+=1
                                first=s*min(e+b,k)
                                stride=s if j==0 and s else 1
                                for Z in range(0,12*s+1,stride):
                                    H=Hbase+Z
                                    Jnum=L*H0-L0*H
                                    for V in range(first,(12+lost)*s+1,stride):
                                        M=Mbase-10000*G+b*d+V
                                        Tnum=(M-L)*W-(H-L)*A
                                        assert Tnum==pre+V*W-Z*A
                                        if 100000*Tnum<=lb*W:
                                            continue
                                        if 100000*Tnum*H0+co*Jnum*W>=ub*H0*W:
                                            break
                                        steps[3]+=1
                                        resid=max(0,V-lost*s)
                                        U=d*min(486,(2343-k)//(k+1))+min(487*s,613*s-36*resid)
                                        U+=5*(14*b+k*(E-b))
                                        item=[d,s,e,E,j,k,b,Z,V,G,U,L,H,M,Tnum,Jnum]
                                        if G>U:
                                            minrank=min(minrank,G-U)
                                            if len(rejected)<3:
                                                rejected.append(item)
                                            continue
                                        steps[4]+=1
                                        accepted.append(item)
    return dict(risk=m,counts=steps,rows=accepted,first_excluded=rejected,
                min_excess_rank=minrank if rejected else None)


if __name__=="__main__":
    # With V'=0 all deficient ordinary output belongs to the first ordinary
    # task of M, with all cold price reductions before it. Then K' equals 1.
    spots=[(487-x,488-y) for x in range(487) for y in range(x+1)
           if 87*x+2*y+5==42387 and x+13*y>=2343]
    assert spots==[(9,90),(7,177),(5,264)]
    rows=[scalar(*t) for t in TICKS]
    print([r["counts"] for r in rows])
    print([r["rows"][:3] for r in rows])
    assert [len(r["rows"]) for r in rows]==[3,0]
    assert all(tuple(v[11:14])==(CANDIDATE[0],CANDIDATE[1]+6,CANDIDATE[2]+2) for v in rows[0]["rows"][1:])
    assert tuple(rows[0]["rows"][0][11:14])==CANDIDATE
    text=json.dumps(rows,indent=2)+"\n"
    dst=HERE/"integer.json"
    if "--record" in sys.argv:
        with dst.open("x",encoding="ascii",newline="\n") as dest:
            dest.write(text)
    assert dst.read_bytes()==text.encode("ascii")
    print(sha256(text.encode()).hexdigest())
