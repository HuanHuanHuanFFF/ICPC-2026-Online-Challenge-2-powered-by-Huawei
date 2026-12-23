"""Number of one-extra-risk words on each standard grid point of this frame."""
from collections import Counter
from hashlib import sha256
from itertools import permutations
from pathlib import Path
import json

from contact_shell import N, R, S, arcs, tasks

HERE = Path(__file__).resolve().parent


def prefix_count():
    # Insert the ordinary F tokens in descending order into the three markers.
    # At length n there are n insertion positions before the last marker.
    # Of these, 1+d preserve a count d of descents. The others add one.
    distribution = [1]
    for n in range(3,23):
        nxt = [0]*(len(distribution)+1)
        for d,a in enumerate(distribution):
            nxt[d] += a*(d+1)
            nxt[d+1] += a*(n-1-d)
        distribution = nxt
    assert distribution[0]==1 and distribution[1]==3*2**20-23
    return distribution[1]


def count():
    base = prefix_count()
    assert N==500
    marker_arcs = [(a,b) for a,b in arcs if a in range(25,51) or b in range(25,51)]
    assert set(marker_arcs)=={(48,49),(49,50)}
    assert all(R[i][j]==int(i>j) and S[i][j]==0 for i in range(25,51) for j in range(25,51))
    assert all(S[i][51]==0 and R[i][51]==int(i<50) for i in range(25,51))
    contacts = Counter()
    exceptions = []
    for a,b,c in permutations(range(25,51),3):
        tail = (a,b,c)
        prefix = [i for i in range(25,51) if i not in tail]
        seq = prefix + list(tail)
        if any(seq.index(i)>seq.index(j) for i,j in marker_arcs):
            continue
        ends = [(a,499),(499,b),(b,500),(500,c)]
        units = sum(S[i][j] for i,j in ends) // 100
        if sum(tasks[i][2]-1 for i in tail) != 5*units:
            continue
        unpaid = sum(R[i][j] for i,j in ends)-units+R[prefix[-1]][51]
        # Prefix sorted is the only way to add zero descents. When 50
        # is absent from the prefix, the seam to 51 always costs one.
        if unpaid==0:
            assert 50 in prefix
            contacts[units]+=base
        elif unpaid==1:
            contacts[units]+=1
            exceptions.append([units,*tail])
        else:
            assert unpaid>1
    amounts = Counter()
    for y in range(134):
        for units,k in contacts.items():
            amounts[2000*y+units] += k
    stream = sha256()
    histogram = Counter()
    for m in range(53600):
        y,v = divmod(m,400)
        e,v = divmod(v,40)
        f,d = divmod(v,8)
        surplus = (int(d==0)*(int(e>0)+int(f>0))+int(f==0)*(int(d>0)+int(e>0))
                   + int(y>=1 and e==5 and f==0)+int(y>=2 and d==e==f==0))
        number = amounts[5*m-m%2]
        assert number==base+surplus, (m,number,base,surplus)
        histogram[number]+=1
        stream.update(f"{m},{number}\n".encode())
    return dict(one_descent=base,counts=sorted(histogram.items()),extra_tails=sorted(exceptions),
                stream_sha256=stream.hexdigest())


if __name__=="__main__":
    assert __debug__
    info = count()
    (HERE/"runners.json").write_bytes((json.dumps(info,separators=(",",":"))+"\n").encode())
    print(info["one_descent"],info["counts"],len(info["extra_tails"]),info["stream_sha256"])
