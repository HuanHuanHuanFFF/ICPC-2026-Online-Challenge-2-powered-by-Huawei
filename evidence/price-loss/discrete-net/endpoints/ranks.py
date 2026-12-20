"""Integer checks for the 39 named cost triples left by the lower-angle tests."""
from collections import Counter
from itertools import combinations_with_replacement,permutations,product
from math import gcd

import prices
from outer import L0,H0


def invert(L,H,M):
    # Recover j, Z and the pair (V',G') directly from the three amounts.
    for d in range(70,108):
        for s in range(12):
            for e in range(18):
                for E in range(16):
                    j=L-L0+14*d+13*s+e+E
                    if not 0<=j<=12*s:
                        continue
                    if 42955*d+145924*s+92900*e+107700*E+100000*j>=4600000:
                        continue
                    Z=H-H0+4860001*d+4870013*s+e*(650001-s)+E*(700001-d-s)
                    if not 0<=Z<=12*s:
                        continue
                    for k in range(14):
                        X=min(486,(2343-k)//(k+1))
                        for f in range(E+1):
                            rem=M-L-50000*(23430000-k*(1+e))-(k+f)*d+j
                            V=rem%10000
                            G=(V-rem)//10000
                            if V>(12+e+E)*s:
                                continue
                            if j==0 and s and (Z%s or V%s or V<s*min(e+f,k)):
                                continue
                            use=max(0,V-(e+E)*s)
                            bound=d*X+min(487*s,639*s-38*use)+5*(14*f+(E-f)*k)
                            if G<=bound:
                                yield d,s,e,E,j,k,f,Z,V,G


def weights(s,j):
    # Here j<=2: only ordinary hot labels 2,3,4 can have a positive deficit.
    assert 0<=j<=2
    for z in range(s+1):
        y=j-2*z
        x=s-y-z
        if min(x,y,z)>=0:
            yield tuple(t for t in (x,y,z) if t>0)


def possible_by_chord(vec,n,I,required):
    assert 4*n<I<5*n
    for a in range(5):
        for b in range(5,15):
            if (n*b-I)*vec[a]+(I-n*a)*vec[b]>=(b-a)*required:
                return True
    return False


def classify(row):
    d,s,e,E,j,k,f,Z,V,G=row
    assert s in (2,3) and E==3
    counts=Counter()
    low=combinations_with_replacement(range(k+1),E-f)
    high=combinations_with_replacement(range(k+1,15),f)
    marked=[a+b for a,b in product(low,high)]
    for w in weights(s,j):
        assert 1<=len(w)<=2
        rates=list(permutations(range(13),len(w)))
        if not any(sum(u*x for u,x in zip(w,z))==Z for z in rates):
            counts['no_high_ranks']+=1
            continue
        unit=gcd(d,*w)
        for ranks in rates:
            early=sum(u*(x<k) for u,x in zip(w,ranks))
            v0=sum(u*x for u,x in zip(w,ranks))+e*early
            # prefix[h] = total deficit of the first h hot jobs in M.
            prefix=[0]*15
            for h in range(15):
                prefix[h]=d*(k<h)+sum(u for u,x in zip(w,ranks) if x+1+(x>=k)<=h)
            assert prefix[0]==0 and prefix[14]==d+s
            for marks in marked:
                counts['trials']+=1
                if V!=v0+sum(prefix[h] for h in marks)-d*f:
                    counts['offset']+=1
                    continue
                want=G-early-5*sum(marks)
                if want%unit:
                    counts['gcd']+=1
                    continue
                if not possible_by_chord(prefix,486,2343-k,want):
                    counts['unreserved']+=1
                    continue
                # Different prefix lengths require different cold jobs.
                # Coincident price units may share one cold job.
                taken=set(marks)
                n=486-len(taken)
                I=2343-k-sum(taken)
                left=want-sum(prefix[h] for h in taken)
                assert not possible_by_chord(prefix,n,I,left),(row,w,ranks,marks)
                assert (w,ranks,marks)==((2,1),(3,12),(14,14,14))
                assert (n,I,left)==(485,2329,40695)
                assert all(2*v<=164+h-1 for h,v in enumerate(prefix))
                counts['reserved']+=1
    assert counts['trials']==sum(counts[k] for k in ('offset','gcd','unreserved','reserved'))
    return counts


def verify(rows):
    bills=sorted(set(v[:3] for v in rows))
    assert len(bills)==39
    summary=Counter()
    groups=Counter()
    cases=[]
    need_reservation=[]
    for bill in bills:
        decoded=list(invert(*bill))
        assert decoded
        counters=Counter()
        for row in decoded:
            groups[row[1],row[4]]+=1
            counters.update(classify(row))
        summary.update(counters)
        if counters['reserved']:
            need_reservation.append(bill)
        cases.append(dict(bills=bill,profiles=decoded,counts=dict(counters)))
    assert sum(groups.values())==104
    return dict(counts=dict(summary),s_j_count=[[*k,v] for k,v in sorted(groups.items())],
                requires_reservation=need_reservation,cases=cases)
