"""Independent interval-union, changed-pair and seam tests on the raw TSV."""
import csv
import gzip
from collections import Counter
from hashlib import sha256
from itertools import combinations
import json
from pathlib import Path


HERE = Path(__file__).resolve().parent
E = HERE.parents[1]


def fixed():
    tokens = gzip.decompress((HERE/'dev-chain-braid-02.in.gz').read_bytes()).decode('ascii').split()
    n,initial,budget = map(int,tokens[:3])
    def mills(s):
        a,_,b = s.partition('.')
        return int(a)*1000+int((b+'000')[:3])
    start = 3+4*n
    quality = sum(map(mills,tokens[3:start:4]))
    jobs = {i+1:tuple(map(int,tokens[4+4*i:7+4*i])) for i in range(n)}
    g = list(map(mills,tokens[start:start+n*n]))
    r = list(map(mills,tokens[start+n*n:start+2*n*n]))
    def arcs(i,j):
        k = (i-1)*n+j-1
        return (g[k],r[k]) if i*j else (0,0)
    start += 2*n*n
    m = int(tokens[start])
    bounds = list(map(int,tokens[start+1:]))
    edges = list(zip(bounds[:2*m:2],bounds[1:2*m:2]))
    windows = dict(enumerate(zip(bounds[2*m::2],bounds[2*m+1::2]),1))
    ends = {tag:list(map(int,(E/f'window-rigidity/other-words/worked/{tag}.txt').read_text().split()))
            for tag in 'AB'}
    return n,initial,budget,quality,jobs,arcs,edges,windows,ends


def run():
    n,initial,budget,quality,jobs,arcs,edges,windows,ends = fixed()
    report = {}
    with gzip.open(HERE/'physical.tsv.gz','rt',encoding='ascii') as f:
        records = list(csv.DictReader(f,delimiter='\t'))
    for tag in 'AB':
        a, b = ends[tag],ends['B' if tag=='A' else 'A']
        left = {task:i for i,task in enumerate(a)}
        y = [b.index(task) for task in a]
        # Form the forbidden union at the other outer limit: extend the
        # interval on its left and union the complete set of internal edges.
        forward = [[] for _ in a]
        for u,v in edges:
            forward[left[u]].append(left[v])
        allowed = {}
        digest = sha256()
        for end in range(2,n+1):
            bad = 0
            for begin in range(end-2,-1,-1):
                for v in forward[begin]:
                    if v<end:
                        bad |= (1<<(v+1))-(1<<(begin+1))
                mask = ((1<<end)-(1<<(begin+1))) & ~bad
                if mask:
                    possible = []
                    while mask:
                        bit = mask & -mask
                        possible.append(bit.bit_length()-1)
                        mask ^= bit
                    for k in (1,2):
                        for interior in combinations(possible,k):
                            allowed[begin,*interior,end] = True
        for cuts in sorted(allowed):
            digest.update((','.join(map(str,cuts))+'\n').encode())

        # Base price by unordered task-pair expansion, not token recurrence.
        base_c = sum(initial*p+o*q for o,p,q in jobs.values())
        base_c += sum(jobs[u][0]*jobs[v][1] for u,v in combinations(a,2))
        base_g = quality + sum(arcs(u,v)[0] for u,v in zip(a,a[1:]))
        base_e = sum(arcs(u,v)[1] for u,v in zip(a,a[1:]))
        padded = [0]+a+[0]
        histogram = Counter()
        passing = []
        false = []
        window_only = []
        for row in records:
            if row['side']!=tag:
                continue
            cuts = tuple(map(int,row['cuts'].split(',')))
            assert allowed.pop(cuts)
            i,l = cuts[0],cuts[-1]
            blocks = list(zip(cuts,cuts[1:]))
            amount = [(sum(jobs[j][0] for j in a[u:v]),sum(jobs[j][1] for j in a[u:v])) for u,v in blocks]
            fee = base_c+sum(o2*p1-o1*p2 for (o1,p1),(o2,p2) in combinations(amount,2))
            old = [arcs(padded[j],padded[j+1]) for j in cuts]
            tails = [padded[i]]+[padded[v] for u,v in blocks[::-1]]
            heads = [padded[u+1] for u,v in blocks[::-1]]+[padded[l+1]]
            new = [arcs(u,v) for u,v in zip(tails,heads)]
            h = base_g+sum(x[0]-y[0] for x,y in zip(new,old))
            risk = base_e+sum(x[1]-y[1] for x,y in zip(new,old))
            assert [h,fee,risk]==[int(row[k]) for k in ['H_milli','C','E_milli']]
            assert fee<=budget
            missing = []
            violations = []
            bad_windows = []
            for u,v in blocks:
                shift = i+l-u-v
                for s in range(u,v):
                    t = s+shift
                    extra = max(0,min(s,y[s])-t,t-max(s,y[s]))
                    if extra:
                        missing.append([a[s],extra,s+1,y[s]+1,t+1])
                    low,high = windows[a[s]]
                    if not low<=t+1<=high:
                        bad_windows.append((a[s],t+1,low,high))
            for (u,v),(w,z) in combinations(blocks,2):
                for p in range(u,v):
                    for q in range(w,z):
                        if y[p]<y[q]:
                            violations.append((p,q))
            assert bool(missing)==(row['hull']=='0') and bool(violations)==(row['common']=='0')
            assert bool(bad_windows)==(row['window']=='0')
            if not missing:
                assert len(cuts)==4 or not violations
                if len(cuts)==4:
                    j,k = cuts[1:3]
                    middle = i+l-j-k
                    for p,q in violations:
                        assert not (p<j and q>=k)
                        if middle>0:
                            assert p<j and q<k
                        elif middle<0:
                            assert p>=j and q>=k
                    histogram[((middle>0)-(middle<0),int(not violations))] += 1
            if row['tangent_A_nonnegative']=='1':
                desc = dict(cuts=cuts, hull_extra=max((item[1] for item in missing),default=0),
                            outside_hull=len(missing), inversions_common=len(violations),
                            beyond=missing, bill=[h,fee,risk])
                if bad_windows:
                    desc['bad_windows'] = bad_windows
                    window_only.append(desc)
                elif row['vs_A']=='-1':
                    false.append(desc)
                else:
                    passing.append(desc)
        assert not allowed
        report[tag] = dict(base=[base_g,base_c,base_e], cut_list_sha256=digest.hexdigest(),
                           four_hull_middle={f'sign{p}_common{q}':histogram[p,q]
                                             for p in [-1,0,1] for q in [0,1]},
                           meet_A=passing, tangent_only=false, rejected_by_window=window_only)
    return report


if __name__=='__main__':
    assert __debug__
    print(json.dumps(run(),indent=2))
