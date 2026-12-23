"""Finite certificates for the four named re-pairings of the 500-position input only."""
from collections import Counter
from itertools import product
from random import Random
import json

from regions import inputs, regions, P, O, price, encode

D,CENTER = 125,11265


def record(word,segments):
    # Slots with the same parity have a common slope in their one-site charge.
    facts = []
    matrices = []
    for region in segments:
        signs=[]
        for other in segments:
            a,b,_ = region[0]
            c,d,_ = other[0]
            signs.append(int(a<c<b<d)-int(c<a<d<b))
        matrices.append(signs)
        types = []
        for parity in (1,0):
            alpha,w = [],[]
            for x,y,i in region:
                if i%2 != parity:
                    continue
                assert word[x]==i and word[y]==i+250
                s,t = sorted(((P[i],O[i]),(P[i+250],O[i+250])))
                assert s==(1,0) and t[0]==126
                v=t[1]-CENTER
                w.append(v)
                d = sum(P[word[j]] for j in range(x,y))
                o = sum(O[word[j]] for j in range(x,y))
                alpha.append((-1 if parity else 1)*((v+CENTER)*d-125*o))
            assert all(x==w[0]+i for i,x in enumerate(w))
            slope=alpha[1]-alpha[0]
            assert all(x==alpha[0]+slope*i for i,x in enumerate(alpha))
            types.append((len(w),w[0],alpha[0],slope))
        facts.append(types)
    return price(word),facts,matrices


def signed_lower(facts,q,z):
    if q==0:
        return 0,0
    n,w,a,b = facts[q>0]
    t = abs(q)
    sign = 1 if q>0 else -1
    a += sign*D*z*w
    b += sign*D*z
    # Consecutive subset at the beginning; shifting its last j ranks to
    # the right boundary changes the cost by (n-t)*j*(b-D*(t-j)).
    j = max(0,min(t,(D*t-b+D)//(2*D)))
    value = t*a+b*t*(t-1)//2-D*t*(t*t-1)//6+(n-t)*j*(b-D*(t-j))
    return value,j


def interval(facts):
    return -facts[0][0],facts[1][0]


def corners(facts):
    return product(*((interval(f)[0],0,interval(f)[1]) for f in facts))


def total(base,facts,matrix,q):
    changes=[]
    for i,row in enumerate(matrix):
        z=sum(x*y for x,y in zip(row,q))
        changes.append(signed_lower(facts[i],q[i],z)[0])
    return base+sum(changes)


def box(base,facts,matrix,limits):
    bound=base
    for i,row in enumerate(matrix):
        low=sum(k*(l if k>0 else h) for k,(l,h) in zip(row,limits))
        high=sum(k*(h if k>0 else l) for k,(l,h) in zip(row,limits))
        u,v=limits[i]
        bound+=min(signed_lower(facts[i],q,z)[0] for z in {low,high} for q in range(u,v+1))
    return bound


def verify_signed_count(word,segments,edges,base,facts,matrix,rng):
    # Check one named nonuniform assignment and the charge attaining its rankwise lower bound.
    copy=word[:]
    q=[]
    for positions in segments:
        count=0
        for x,y,i in positions:
            if rng.randrange(2):
                copy[x],copy[y]=copy[y],copy[x]
                count+=(-1 if i%2 else 1)
        q.append(count)
    encode(copy,edges)
    lower=total(base,facts,matrix,q)
    assert price(copy)>=lower
    corrected=word[:]
    for i,(count,g) in enumerate(zip(q,segments)):
        if not count:
            continue
        z=sum(x*y for x,y in zip(q,matrix[i]))
        intended,j=signed_lower(facts[i],count,z)
        n,w,a,b=facts[i][count>0]
        sign=1 if count>0 else -1
        # Check each coefficient directly, without the closed sum or nearest-integer formula.
        coeff=[b+sign*D*z-D*(2*t-abs(count)-1) for t in range(1,abs(count)+1)]
        exact=abs(count)*(a+sign*D*z*w)
        exact+=sum(c*(t+(n-abs(count) if c<0 else 0)) for t,c in enumerate(coeff))
        assert intended==exact
        cells=[(x,y) for x,y,v in g if v%2==(count<0)]
        for x,y in cells[:abs(count)-j]+cells[len(cells)-j:]:
            corrected[x],corrected[y]=corrected[y],corrected[x]
    assert price(corrected)==lower
    encode(corrected,edges)


def classify(word,segments,edges,summary,examples):
    base,facts,matrix = record(word,segments)
    for q in corners(facts):
        copy=word[:]
        for c,g in zip(q,segments):
            for x,y,i in g:
                if (i%2 and c<0) or (not i%2 and c>0):
                    copy[x],copy[y]=copy[y],copy[x]
        assert total(base,facts,matrix,q)==price(copy)
    def cover(limits):
        lower = box(base,facts,matrix,limits)
        summary["boxes"] += 1
        if lower > 0:
            summary["positive"] += 1
            return
        if any(x<y for x,y in limits):
            split=[]
            for u,v in limits:
                t=(u+v)//2
                split.append([(u,t),(t+1,v)] if u<v else [(u,v)])
            for child in product(*split):
                cover(child)
            return
        q = tuple(u for u,v in limits)
        assert lower == total(base,facts,matrix,q)
        summary["nonpositive_singletons"] += 1
        copy = word[:]
        for i,(c,g) in enumerate(zip(q,segments)):
            if c:
                z=sum(x*y for x,y in zip(q,matrix[i]))
                _,right=signed_lower(facts[i],c,z)
                changes=[(x,y) for x,y,v in g if v%2 == (c<0)]
                for x,y in changes[:abs(c)-right]+changes[len(changes)-right:]:
                    copy[x],copy[y]=copy[y],copy[x]
        assert price(copy)==lower
        bits=encode(copy,edges)
        if bits.bit_count()==len(edges):
            assert all(c in interval(f) for c,f in zip(q,facts))
            summary["new"]+=1
        elif not bits:
            assert lower==0 and not any(q)
            summary["old"]+=1
        else:
            summary["other"]+=1
            if len(examples)<3:
                examples.append((q,lower,hex(bits)))
    cover(tuple(map(interval,facts)))


def check():
    result=[]
    rng=Random(202612200938)
    for label,changed,normal,bounds in inputs():
        edges=changed+sum(normal,[])
        summary=Counter()
        examples=[]
        for mask,word,segments in regions(changed,normal,bounds):
            assert sum(map(len,segments))==242
            args=record(word,segments)
            for _ in range(5):
                verify_signed_count(word,segments,edges,*args,rng)
            if mask & 7 == 0:
                summary["old_support"]+=1
                continue
            summary["changed_support"]+=1
            classify(word,segments,edges,summary,examples)
        assert summary["old_support"]==16 and summary["changed_support"]==40 and summary["new"]==1
        assert (summary["other"]>0)==(label[1][0]==114)
        result.append(dict(label=label,summary=summary,examples=examples))
    return result


if __name__=="__main__":
    print(json.dumps(check(), indent=2))
