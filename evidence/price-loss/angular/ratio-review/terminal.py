"""A finite deadline certificate for the fifteen physical seats 486..500."""
from collections import defaultdict
from hashlib import sha256
from itertools import accumulate,pairwise

from input_audit import D,G0,U,W,X,Y,F


RATE=49913*9999*W


def displacement(a):
    # Allocate each 1-shift cold pair to the first hot job before it.
    # Allocate each 2-shift pair half to each of the first two hot jobs.
    extra=[]
    for p in range(1,250):
        one=max(0,min(60,74-p))
        two=max(0,min(109,184-p))
        paid=RATE*max(0,460-U[p])
        gift=270000*(p<=14)+170000*(p in a.special)
        charged=D*(23500*one+11750*two+gift)
        assert charged<=paid
        if p<=236:
            extra.append((paid-charged,p))
    assert 0<100000-F(1000*W,499000)<3004
    assert 0<23500-F(235*W,499000)<706
    assert all(0<g-F(W*r,499000)<78000 for g,r in a.special.values())
    jr=G0-13*99917-169*706-13*3004
    assert jr>41600 and 78000+3004<99917
    return dict(minimum_paid_above_prefix=min(extra),uniform_risk_floor=jr)


def block_deadlines(order,late,used,due,later):
    blocks=[]
    for i,x in enumerate(order):
        if x not in late:
            continue
        if i and (used>>(i-1))&1:
            blocks[-1].append(x)
        else:
            blocks.append([x])
    starts={}
    counts=[0]*15
    for block in reversed(blocks):
        # A predecessor in an earlier block must be entirely before a later
        # block, even if only one ordered pair connects the two blocks.
        bound=min(due[x]-k for k,x in enumerate(block))
        for x in block:
            for y in later[x]:
                if y in starts:
                    bound=min(bound,starts[y]-len(block))
        if bound<0:
            return None
        for x in block:
            starts[x]=bound
        counts[bound+len(block)-1]+=len(block)
    need=tuple(accumulate(counts))
    if any(v>t+1 for t,v in enumerate(need)):
        return None
    return need


def blocks(a,order):
    due={x:a.win[x][1]-486 for x in order}
    later={x:{j for i,j in a.dag if i==x} for x in order}
    assert all(later[x]<=set(order[i+1:]) for i,x in enumerate(order))
    closed=masks=0
    out=[]
    for bits in range(1<<14):
        late=frozenset(x for i,x in enumerate(order) if bits>>i&1)
        if any(not later[x]<=late for x in late):
            continue
        closed+=1
        allowed=sum(1<<i for i,(x,y) in enumerate(pairwise(order)) if x in late and y in late)
        use=allowed
        while True:
            masks+=1
            counts=block_deadlines(order,late,use,due,later)
            if counts is not None:
                out.append((tuple(sorted(late)),use,counts))
            if use==0:
                break
            use=(use-1)&allowed
    return out,dict(closed=closed,adjacency_sets=masks,admissible=len(out))


def later_cold_pairs(h,need):
    # At least this many hot jobs must have occupied seats through offset t,
    # otherwise the required number at some later offset cannot be met.
    taken=[max(0,t+1-(15-h),v) for t,v in enumerate(need)]
    for t in range(13,-1,-1):
        taken[t]=max(taken[t],taken[t+1]-1)
    return sum(taken)-h*(h+1)//2


def review(a):
    hot,summary=blocks(a,X)
    assert summary['closed']==218 and summary['adjacency_sets']==65725
    worst={}
    loose={}
    trace=sha256()
    for chosen,used,need in hot:
        h=len(chosen)
        if not h:
            continue
        q=14-h
        e=used.bit_count()
        inv=later_cold_pairs(h,need)
        assert inv>=0
        low=(13-q)*99917
        base=G0-low-100000*(q+e)
        earliest=3*q*(q+1)//2
        weak=base*D+RATE*(earliest+inv)
        loose[q]=min(loose.get(q,weak),weak)
        for full in ([True] if q==0 else [False,True]):
            if full:
                before=sum(486-x+i for i,x in enumerate(sorted(Y[-q-1:-1]),1))
            else:
                before=earliest
            num=(base+100000*int(not full))*D+RATE*(before+inv)
            assert num>62000*D,(chosen,used,num)
            rec=[num,chosen,used,e,full,before,inv]
            if q not in worst or rec<worst[q]:
                worst[q]=rec
            trace.update(f'{q},{used},{e},{full},{before},{inv},{num}\n'.encode())
    assert set(worst)==set(range(14))
    assert sorted(q for q,v in loose.items() if v<5000*D)==[2,3]
    return dict(checks=summary,cost_denominator=D,minima_by_q=worst,
                without_cold_suffix=loose,sha256=trace.hexdigest()),hot


def joint(a,hot):
    # Longer cross-check. Repeat the same necessity test with both kinds of
    # label. The proof in the text needs only review() above.
    cold,summary=blocks(a,Y)
    by_size=defaultdict(list)
    for chosen,used,need in cold:
        if not chosen:
            continue
        assert chosen[-1]==486
        before=sum(486-x+i for i,x in enumerate(chosen[:-1],1))
        low=sum(a.arcs[x-1,x][0] for x in Y if x not in chosen)
        by_size[len(chosen)].append((before,low,used.bit_count(),need))
    worst={}
    count=0
    for chosen,used,need in hot:
        if not chosen:
            continue
        q=14-len(chosen)
        inv=max(int(q==0),later_cold_pairs(len(chosen),need))
        for before,low,s,other in by_size[q+1]:
            if any(u+v>t+1 for t,(u,v) in enumerate(zip(need,other))):
                continue
            count+=1
            value=(G0-low-100000*(s+used.bit_count()))*D+RATE*(before+inv)
            assert value>99230*D
            if q not in worst or value<worst[q]:
                worst[q]=value
    assert set(worst)==set(range(14))
    return dict(cold=summary,joint_rows=count,cost_denominator=D,minima_by_q=worst)
