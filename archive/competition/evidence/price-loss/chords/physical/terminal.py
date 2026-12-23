"""Finite terminal-slot inequalities for the displayed 14+14 endpoint orders only."""
from collections import Counter
from itertools import combinations
import json

HOT=(8,7,9,6,10,5,11,4,12,3,13,2,14,1)
COLD=(7,8,6,9,5,10,4,11,3,12,2,13,1,14)
FULL=68169987


def run_patterns(edges):
    runs=[]
    for t in edges:
        if runs and runs[-1][-1]==t:
            runs[-1].append(t+1)
        else:
            runs.append([t,t+1])
    result=[]
    for r in runs:
        word=[HOT[i] for i in r]
        high=min(14-len(word)+1,min(x-i for i,x in enumerate(word)))
        assert any(x>=8 for x in word)
        result.append((high,word))
    return result


def permitted(pattern,ys):
    # Runs along the hot high path are ordered by their increasing large labels.
    # The latest positions only supply necessary inequalities.
    end=15
    placed=[]
    for upper,run in reversed(pattern):
        start=min(upper,end-len(run))
        while start>=0 and any(pos in ys for pos in range(start,start+len(run))):
            start-=1
        if start<0:
            return False
        placed.extend((start+i,t) for i,t in enumerate(run))
        end=start
    for h in range(15):
        if sum(pos<=h<label for pos,label in placed)>sum(x>h for x in ys):
            return False
    return True


def cold_rows(t):
    for first in combinations(range(1,14),t-1):
        group=set(first+(14,))
        if any(b>a and a in group and b not in group for i,a in enumerate(COLD) for b in COLD[i+1:]):
            continue
        count=sum(x in group and y in group for x,y in zip(COLD,COLD[1:]))
        yield count, 2*sum(14-x for x in group)


def report():
    patterns={i:[run_patterns(g) for g in combinations(range(13),i)] for i in range(1,14)}
    totals=Counter()
    possible=[]
    for size in range(1,15):
        table=list(cold_rows(size))
        for seq in combinations(range(15),size):
            ys=set(seq)
            hh=sum(h in ys and h+1 in ys for h in range(14))
            active=14-(size-1)
            totals["position_sets"]+=1
            row=min((2+497*10000*(sum(ys)+delay)//FULL-min(hh,count),delay,count)
                    for count,delay in table)
            # Find the first integer high-arc count at which the strict inequality can fail.
            need=min(2+(497*10000*(sum(ys)+delay)+FULL-1)//FULL-min(hh,count)
                     for count,delay in table)
            can=sum(h not in ys and h+1 not in ys for h in range(14))
            if need<=0:
                possible.append((seq,need,row,[]))
            elif need<=min(can,active-1,13):
                for runs in patterns[need]:
                    totals["specified_run_sets"]+=1
                    if permitted(runs,ys):
                        possible.append((seq,need,row,runs))
                        break
    return {"counts":dict(totals),"survivors":len(possible),"examples":possible[:10]}


if __name__=="__main__":
    print(json.dumps(report(),indent=2))
