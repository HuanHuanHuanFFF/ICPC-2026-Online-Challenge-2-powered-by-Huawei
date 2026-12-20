"""Cross-check of the adjacent-path note on predefined finite families only."""
from collections import Counter, deque
from itertools import combinations, permutations, product
from pathlib import Path
import json


def window_table(n):
    # Bits index candidate task words. A new graph distance is measured for
    # each individual interval assignment, without orienting the graph.
    ids = tuple(range(n))
    words = list(permutations(ids))
    index = {w:i for i,w in enumerate(words)}
    ranks = [tuple(w.index(i) for i in ids) for w in words]
    adj = []
    for w in words:
        adj.append(sum(1<<index[w[:j]+(w[j+1],w[j])+w[j+2:]] for j in range(n-1)))
    intervals = [{(lo,hi):sum(1<<j for j,p in enumerate(ranks) if lo<=p[i]<=hi)
                  for lo in range(i+1) for hi in range(i,n)} for i in ids]

    def distance(mask,target):
        reached = front = 1
        d = 0
        while front:
            if front & target:
                return d
            more = 0
            while front:
                bit = front & -front
                more |= adj[bit.bit_length()-1]
                front -= bit
            front = more & mask & ~reached
            reached |= front
            d += 1
        return None

    totals,extra = Counter(),Counter()
    for end,t in enumerate(ranks):
        target = 1<<end
        d = sum(t[i]>t[j] for i,j in combinations(ids,2))
        common = [(i,j) for i,j in combinations(ids,2) if t[i]<t[j]]
        p_mask = sum(1<<j for j,p in enumerate(ranks) if all(p[x]<p[y] for x,y in common))
        # Longest common subsequences with prescribed ends, explicitly listed.
        span = {}
        for size in range(1,n+1):
            for seq in combinations(ids,size):
                if all(t[x]<t[y] for x,y in zip(seq,seq[1:])):
                    span[seq[0],seq[-1]] = size-1
        candidates = []
        for a in range(1,n-1):
            for b in range(a,n-1):
                if max(t[:a])>b and sorted(t[a:b+1])==list(range(a,b+1)):
                    candidates.append((a,b))
        options = [[(bounds,mask) for bounds,mask in row.items() if mask & target] for row in intervals]
        for assignment in product(*options):
            allowed = (1<<len(words))-1
            for _,mask in assignment:
                allowed &= mask
            shortest = distance(allowed & p_mask,target)
            blocked = False
            for a,b in candidates:
                if all(max(assignment[x][0][0]+gap for (x,y),gap in span.items() if y==i)>=a
                       and min(assignment[y][0][1]-gap for (x,y),gap in span.items() if x==i)<=b
                       for i in range(a,b+1)):
                    blocked = True
                    break
            assert shortest==(None if blocked else d), (t,assignment)
            totals['windows'] += 1
            if blocked:
                totals['blocked'] += 1
                unrestricted = distance(allowed,target)
                if unrestricted is not None:
                    assert unrestricted>d and (unrestricted-d)%2==0
                    extra[unrestricted-d] += 1
    return dict(n=n,**totals,extra=extra)


def end_swap(n):
    start = tuple(range(n))
    target = (n-1,)+start[1:-1]+(0,)
    bounds = [(0,n-1)]*n
    for step in range(n-2):
        a,b = 1+step//2,n-2-(step+1)//2
        if step%2==0:
            bounds[b] = a-1,b
        else:
            bounds[a] = a,b+1
    path = {start:None}
    queue = deque([start])
    while queue:
        w = queue.popleft()
        if w==target:
            break
        for i,(x,y) in enumerate(zip(w,w[1:])):
            if bounds[x][1]<i+1 or bounds[y][0]>i:
                continue
            z = w[:i]+(y,x)+w[i+2:]
            if z not in path:
                queue.append(z)
                path[z]=w
    assert target in path
    count = Counter()
    z = target
    while z!=start:
        w = path[z]
        pair = [i for i in start if z.index(i)!=w.index(i)]
        assert len(pair)==2 and abs(z.index(pair[0])-z.index(pair[1]))==1
        assert all(bounds[x][0]<=i<=bounds[x][1] for i,x in enumerate(z))
        count[tuple(pair)] += 1
        z=w
    assert all(count[i,j]==(1 if i==0 or j==n-1 else 2) for i,j in combinations(start,2))
    length = sum(count.values())
    assert length==2*n-3+(n-2)*(n-3)
    return dict(n=n,shortest=length,inversions=2*n-3,extra=(n-2)*(n-3))


def large_end_swap():
    n = 500
    lo,hi = [0]*n,[n-1]*n
    left,right = 1,n-2
    stages = []
    while left<=right:
        stages.append(range(right-1,left-1,-1))
        lo[right],hi[right] = left-1,right
        right -= 1
        if left<=right:
            stages.append(range(left,right))
            lo[left],hi[left] = left,right+1
            left += 1
    first = [i for stage in reversed(stages) for i in stage]
    middle = list(range(n-1))+list(range(n-3,-1,-1))
    start = list(range(n))
    w = start.copy()
    touched = [bytearray(n) for _ in start]
    for j in first+middle+first[::-1]:
        x,y = w[j:j+2]
        assert lo[x]<=j+1<=hi[x] and lo[y]<=j<=hi[y]
        w[j],w[j+1]=y,x
        touched[min(x,y)][max(x,y)] += 1
    assert w==[n-1]+start[1:-1]+[0]
    assert all(touched[x][y]==(1 if x==0 or y==n-1 else 2)
               for x,y in combinations(start,2))
    length = 2*len(first)+len(middle)
    assert length==2*n-3+(n-2)*(n-3)
    return dict(n=n,witness_length=length,inversions=len(middle),extra=2*len(first))


def price_table(m):
    # Four equal categories. Input prices, output price, L0, positive output = 1.
    n = 4*m
    base = 4*m+2*m+5*m*m-m
    costs = {}
    for highs in combinations(range(n),2*m):
        word = bytes(i in highs for i in range(n))
        c,received = 0,1
        for output in word:
            c += received + output
            received += output
        costs[word]=c
    table = bytes.maketrans(bytes(range(4)),bytes([1,0,1,0]))
    s = bytes(i for i in range(4) for _ in range(m))
    t = s[2*m:]+s[:2*m]
    assert costs[s.translate(table)]==costs[t.translate(table)]==base
    data = {}
    for slack in (range(m*m+1) if m<=2 else [2,3]):
        # Undirected, unweighted, whole BFS layers. Equal labels give no change.
        left,right = {s},{t}
        seen_l,seen_r = {s},{t}
        steps = 0
        while left and right:
            if len(left)>len(right):
                left,right = right,left
                seen_l,seen_r = seen_r,seen_l
            steps += 1
            nxt = set()
            hit = False
            for w in left:
                for i in range(n-1):
                    if w[i]==w[i+1]:
                        continue
                    z = w[:i]+w[i:i+2][::-1]+w[i+2:]
                    if z in seen_r:
                        hit=True
                        break
                    if z not in seen_l and costs[z.translate(table)]<=base+slack:
                        nxt.add(z)
                if hit:
                    break
            if hit:
                break
            seen_l |= nxt
            left = nxt
        assert hit
        data[slack] = steps
    return dict(m=m,base=base,dist_by_slack=data)


if __name__=='__main__':
    table = dict(windows=[window_table(n) for n in range(1,6)],
                 swaps=[end_swap(n) for n in range(2,10)],
                 large_constructed_path=large_end_swap(),
                 prices=[price_table(m) for m in range(1,4)])
    assert table['prices'][-1]['dist_by_slack']=={2:42,3:40}
    print(json.dumps(table,indent=2))
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8') == json.dumps(table,indent=2)+'\n'
