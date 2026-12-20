"""Universal bounds on the high arcs in the last sixteen slots of the displayed graph."""
from itertools import combinations,permutations
import json
from many import HOT,ORDER


def assignments(arcs):
    # Connected segments of chosen arcs must be read intact in some order.
    runs=[]
    for i in arcs:
        if runs and runs[-1][-1]==HOT[i]:
            runs[-1].append(HOT[i+1])
        else:
            runs.append([HOT[i],HOT[i+1]])
    for sequence in permutations(runs):
        ranks=[0 if v==8 else 1 if v<=10 else 2 for run in sequence for v in run if v>=8]
        if ranks!=sorted(ranks):
            continue
        # All arcs have at least a low label, so their end offset is at most eight.
        right=9
        placed=[]
        for run in reversed(sequence):
            first=min(right-len(run),min(label-i for i,label in enumerate(run)))
            if first< -1:
                break
            placed.extend((first+i,v) for i,v in enumerate(run))
            right=first
        else:
            needed=0
            for t in range(8):
                forced={v for w,v in placed if w<=t}
                upper={v for w,v in placed if w<=t+1 and v>=8}
                if any(v>10 for v in upper):
                    forced.update((8,9,10))
                if 9 in upper or 10 in upper:
                    forced.add(8)
                count=sum(v>t for v in forced)
                needed=max(needed,count-2)
            yield needed,count


def run():
    assert set(ORDER)=={(494,495),(494,496)}|{(i,j) for i in (495,496) for j in range(497,501)}
    assert all((u<=7)!=(v<=7) for u,v in zip(HOT,HOT[1:]))
    table=[]
    for size in range(1,8):
        rows=[pair for group in combinations(range(13),size) for pair in assignments(group)]
        for b,a in rows:
            assert size<=6 and size<=max(2,2*a-1) and a>=1
            assert size<=2 if b==0 else size<=4 if b<=2 else True
        table.append({"arcs":size,"orders":len(rows),"b_min":min((b for b,a in rows),default=None),
                      "a_min":min((a for b,a in rows),default=None)})
    assert table[-1]["orders"]==0
    return table


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
