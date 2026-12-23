"""Fixed two-word audit on the n=463 fixture. No search from transformed words."""
from collections import Counter
from decimal import Decimal, localcontext
from hashlib import sha256
from itertools import combinations, permutations
from math import comb, factorial
from pathlib import Path
import gzip
import json

HERE = Path(__file__).resolve().parent
E = HERE.parents[1]
INPUT = E.parent/'build/given-routes/native/dev-chain-braid-02.in'
WORDS = E/'window-rigidity/other-words/worked'
FINGERPRINTS = {
    'dev-chain-braid-02.in':'faa453451a6e6d43bd3050aaff2bbf3508917de5f09c5f370ac523ebb4d133a6',
    'A.txt':'9ec75dd5c1b162c5349561c7139773375a29cfea67492364262201ffa2925bb0',
    'B.txt':'a563962cf62bde1aced264b38ce3b41f711c13e3d7433cb05b68807ab342c3fb',
}
PREC = 10**24


def raw(path):
    if path==INPUT:
        data = gzip.decompress((HERE/'dev-chain-braid-02.in.gz').read_bytes())
        if path.exists():
            assert data==path.read_bytes()
    else:
        data = path.read_bytes()
    assert sha256(data).hexdigest()==FINGERPRINTS[path.name]
    return data.split()


def milli(text, limit):
    a, _, b = text.partition(b'.')
    assert 1<=len(a)<=3 and a.isdigit() and len(b)<=3
    x = int(a)*1000+int(b.ljust(3,b'0'))
    assert 0<=x<=1000*limit
    return x


def ranked(w):
    pos = [0]*(len(w)+1)
    for k,x in enumerate(w,1):
        assert 1<=x<=len(w) and not pos[x]
        pos[x] = k
    return pos


class Fixture:
    def __init__(self):
        it = iter(raw(INPUT))
        self.n,self.initial,self.budget = (int(next(it)) for _ in range(3))
        n = self.n
        assert (n,self.initial,self.budget)==(463,111177,8868109471526)
        self.jobs = [(0,0,0,0)] + [(milli(next(it),100),int(next(it)),int(next(it)),int(next(it))) for _ in range(n)]
        assert all(0<=o<=50000 and 1<=p<=10000 and 1<=q<=10000 for _,o,p,q in self.jobs[1:])
        self.q = sum(t[0] for t in self.jobs)
        self.u = self.q+100000*(n-1)
        self.s,self.e = ([[0]*(n+1)] + [[0]+[milli(next(it),limit) for _ in range(n)] for _ in range(n)]
                         for limit in [100,1])
        assert all(self.s[i][i]==self.e[i][i]==0 for i in range(1,n+1))
        self.edges = [(int(next(it)),int(next(it))) for _ in range(int(next(it)))]
        assert len(set(self.edges))==len(self.edges)==680
        self.windows = [(0,0)] + [(int(next(it)),int(next(it))) for _ in range(n)]
        assert next(it,None) is None and all(1<=l<=r<=n for l,r in self.windows[1:])
        self.words = [tuple(map(int,raw(WORDS/f'{tag}.txt'))) for tag in 'AB']
        assert all(len(w)==n for w in self.words)
        self.pos = [ranked(w) for w in self.words]
        self.before = []
        for w in self.words:
            seen = 0
            masks = [0]*(n+1)
            for task in w:
                masks[task] = seen
                seen |= 1<<task
            self.before.append(masks)
        self.common = [x&y for x,y in zip(*self.before)]
        self.hull = [(min(x,y),max(x,y)) for x,y in zip(*self.pos)]
        self.bills = []
        for word in self.words:
            bill,flags = self.read(word)
            assert all(flags)
            self.bills.append(bill)

    def read(self, word):
        pos = ranked(word)
        assert len(word)==self.n and all(pos[i]<pos[j] for i,j in self.edges)
        h,fee,risk,tokens,previous,seen = self.q,0,0,self.initial,0,0
        window = hull = common = True
        for k,task in enumerate(word,1):
            l,u = self.windows[task]
            if k<l or k>u:
                window = False
            l,u = self.hull[task]
            if k<l or k>u:
                hull = False
            if self.common[task]&~seen:
                common = False
            seen |= 1<<task
            _,o,p,q = self.jobs[task]
            fee += p*tokens+o*q
            tokens += o
            h += self.s[previous][task]
            risk += self.e[previous][task]
            previous = task
        assert not hull or window
        return (h,fee,risk),(window,fee<=self.budget,hull,common)

    def score(self,bill):
        h,c,e = bill
        with localcontext() as ctx:
            ctx.prec = 78
            return 100*Decimal(h)/self.u*(-Decimal(c)/self.budget-Decimal(e)/500000).exp()


def breaks(w, old):
    nxt = {u:v for u,v in zip((0,)+w,w+(0,))}
    return tuple(i for i,(u,v) in enumerate(zip((0,)+old,old+(0,))) if nxt[u]!=v)


def join(old,cuts):
    blocks = [old[u:v] for u,v in zip(cuts,cuts[1:])]
    return old[:cuts[0]] + sum(blocks[::-1],()) + old[cuts[-1]:]


def small():
    rows = []
    for n in range(1,9):
        a = tuple(range(1,n+1))
        actual = Counter()
        for w in permutations(a):
            lost = breaks(w,a)
            actual[len(lost)] += 1
            if len(lost) in (3,4):
                assert w == join(a,lost)
        assert not actual[1] and not actual[2] and actual[0]==1
        assert all(actual[k]==comb(n+1,k) for k in (3,4))
        repeats = Counter()
        for cuts in combinations(range(n+1),4):
            blocks = [a[u:v] for u,v in zip(cuts,cuts[1:])]
            for p in permutations(blocks):
                x = a[:cuts[0]] + sum(p,()) + a[cuts[-1]:]
                repeats[x] += 1
        for w,count in repeats.items():
            k = len(breaks(w,a))
            assert count == {0:comb(n+1,4),3:n-2,4:1}[k]
        rows.append(dict(n=n,permutations=factorial(n),exact3=actual[3],exact4=actual[4]))
    return rows


def clean_seams(g,side):
    # For each outer interval, keep all internal gaps not covered by an
    # internal precedence edge. Appending a job can only erase a suffix.
    w = g.words[side]
    pos = g.pos[side]
    parents = [[] for _ in w]
    for u,v in g.edges:
        parents[pos[v]-1].append(pos[u]-1)
    for i in range(len(w)-1):
        seams = []
        for end in range(i+1,len(w)):
            seams.append(end)
            for begin in parents[end]:
                if begin>=i:
                    while seams and seams[-1]>begin:
                        seams.pop()
            yield i,end+1,tuple(seams)


def exp_lower(p,q,degree):
    # Degree odd. Taylor remainder of exp has even exponent and positive sign.
    a = b = 1
    for k in range(degree,0,-1):
        b *= k*q
        a = b+p*a
    assert a>0
    return a,b


def certify(g,bill,base):
    h,c,e = bill
    h0,c0,e0 = base
    p = (c-c0)*500000+(e-e0)*g.budget
    q = g.budget*500000
    assert abs(p)<q and h>0
    a,b = exp_lower(-p,q,13)
    d,_ = exp_lower(p,q,13)
    l = (PREC*h*a)//(h0*b)
    r = -((-PREC*h*b)//(h0*d))
    if h==h0 and p==0:
        assert l==r==PREC
        sign = 0
    else:
        assert r<PREC or l>PREC, (bill,base,l,r)
        sign = 1 if l>PREC else -1
    return l,r,sign,int(h*q>=h0*(q+p))


def best(g,rows):
    if not rows:
        return None
    result = max(rows,key=lambda r:r[3][0])
    cuts,bill,_,circle,_ = result
    assert all(r is result or r[3][1]<circle[0] for r in rows)
    with localcontext() as ctx:
        ctx.prec = 68
        return dict(cuts=cuts, bill=bill, score=str(g.score(bill)),
                    minus_A=str(g.score(bill)-g.score(g.bills[0])),
                    minus_B=str(g.score(bill)-g.score(g.bills[1])),
                    ratio_A_scaled_bounds=circle[:2])


def brief(g,rows):
    valid = [r for r in rows if r[2][0] and r[2][1]]
    over = [r for r in valid if r[3][2]>=0]
    return dict(dag=len(rows),dag_window=sum(r[2][0] for r in rows),legal=len(valid),
                tangent_nonnegative=sum(r[3][3] for r in valid),meet_A=len(over),
                tie_A=sum(r[3][2]==0 for r in valid),meet_own=sum(r[4][2]>=0 for r in valid),
                best=best(g,valid),passing_A=[r[0] for r in over])


def side_report(g,side,stream):
    word = g.words[side]
    tag = 'AB'[side]
    groups = {3:[],4:[]}
    incidence = Counter()
    for i,l,seams in clean_seams(g,side):
        incidence[len(seams)] += 1
        for number in (3,4):
            for middle in combinations(seams,number-2):
                cut = (i,)+middle+(l,)
                changed = join(word,cut)
                assert breaks(changed,word)==cut
                bill,flags = g.read(changed)
                anchor = certify(g,bill,g.bills[0])
                own = anchor if not side else certify(g,bill,g.bills[1])
                groups[number].append((cut,bill,flags,anchor,own))
                stream.append('\t'.join(map(str,[tag,number,','.join(map(str,cut)),*bill,
                                                      *map(int,flags),*anchor,own[2]])))
    report = {'outer_intervals_by_clean_seams':dict(sorted(incidence.items()))}
    assert sum(incidence.values())==comb(g.n,2)
    for k,rows in groups.items():
        assert len(rows)==sum(count*comb(m,k-2) for m,count in incidence.items())
        all_rows = brief(g,rows)
        report[k]=dict(total=comb(g.n+1,k), original=all_rows,
                       partitions={f'hull{h}-common{c}':brief(g,[r for r in rows if r[2][2:]==(h,c)])
                                   for h in [0,1] for c in [0,1]},
                       sentinel={f'first{x}-last{y}':brief(g,[r for r in rows if (r[0][0]==0)==x
                                                              and (r[0][-1]==g.n)==y])
                                 for x in [0,1] for y in [0,1]})
        assert all_rows['legal']==sum(r['legal'] for r in report[k]['partitions'].values())
    return report


def compare_existing(report):
    # Read the existing receipt only after computing each independent quantity.
    source = HERE.parent/'physical/observed.json'
    raw_data = source.read_bytes()
    entries = json.loads(raw_data)['entries']
    for tag in 'AB':
        for k,kind in [(3,'segments'),(4,'four_cuts')]:
            row = report[tag][k]
            for restricted in [False,True]:
                target = entries[tag+'-'+kind+('-restricted' if restricted else '')]
                actual = row['partitions']['hull1-common1'] if restricted else row['original']
                assert row['total']==target['total'] and actual['dag_window']==target['structure']
                assert actual['legal']==target['legal']
                assert actual['tangent_nonnegative']==target['nonnegative_tangent']
                top = actual['best']
                assert list(top['cuts'])==target['code']
                assert list(top['bill'])==[target[key] for key in ['H','C','R']]
                assert abs(Decimal(top['score'])-Decimal(target['highest']))<Decimal('1e-50')
    return sha256(raw_data).hexdigest()


def run():
    g = Fixture()
    stream = ['side\tremoved\tcuts\tH_milli\tC\tE_milli\twindow\tbudget\thull\tcommon\tratio_A_lo\tratio_A_hi\tvs_A\ttangent_A_nonnegative\tvs_own']
    result = dict(fingerprints=FINGERPRINTS, ratio_scale=PREC, small=small(),
                  endpoints=[dict(bill=b,score=str(g.score(b))) for b in g.bills])
    assert certify(g,g.bills[1],g.bills[0])[2] == 1
    for i,tag in enumerate('AB'):
        result[tag] = side_report(g,i,stream)
    result['prior_receipt_sha256'] = compare_existing(result)
    rows = ('\n'.join(stream)+'\n').encode()
    result['physical_readings'] = len(stream)-1
    result['tsv_sha256'] = sha256(rows).hexdigest()
    return result,rows


if __name__=='__main__':
    assert __debug__
    answer,data = run()
    assert gzip.decompress((HERE/'physical.tsv.gz').read_bytes())==data
    assert (HERE/'counts.json').read_bytes() == (json.dumps(answer,indent=2)+'\n').encode()
    print('All fixed cuts, 8 receipt groups and row bytes match.',len(data),'bytes.')
