#!/usr/bin/env python3
"""Exact arithmetic for enumerated 8 fixed orientations of native CF math witnesses.
No solver, online data, random instance, timing run, or candidate selection.
Usage: python3 -B verify_interaction.py [--native NAME]
Without --native, prints the proof receipts as JSON. With --native, prints the
requested original-format synthetic witness input, not a permutation.
"""
from dataclasses import dataclass, field
from fractions import Fraction as F
from itertools import product
from math import prod
from hashlib import sha256
import argparse
import json
import sys

BITS = tuple(product((0, 1), repeat=3))
ZERO = (0, 0, 0)
ONE = (1, 1, 1)
RISK_MILLI_TO_EXP_DENOM = 500_000
DECIMAL_SCALE = 1_000
ROUND = 1_000_000


def sign(z):
    return (z > 0) - (z < 0)


def sigma(v):
    return (-1) ** (3 - sum(v))


def bitkey(v):
    return ''.join(map(str, v))


def token_from_milli(v):
    q, p = divmod(v, DECIMAL_SCALE)
    return str(q) if not p else f'{q}.{p:03d}'


@dataclass
class Witness:
    name: str
    q0: int  # milli-units for job 1. Others are zero.
    n: int
    blocks: tuple  # pairs of adjacent positions; identity is orientation 0.
    adj: dict
    risk: dict = field(default_factory=dict)
    lengths: dict = field(default_factory=dict)
    budget: int | None = None
    log_sign: int | None = None
    raw_sign: int | None = None
    triple_only_gain: bool = False

    def native(self):
        assert 6 <= self.n <= 500
        assert 0 <= self.q0 <= 100_000
        assert len(self.blocks) == 3
        assert all(r == l+1 for l, r in self.blocks)
        assert all(1 <= l < r <= self.n for l, r in self.blocks)
        assert all(self.blocks[i][1] < self.blocks[i+1][0] for i in range(2))
        for d, cap in [(self.adj, 100_000), (self.risk, 1_000)]:
            for (i, j), x in d.items():
                assert 1 <= i <= self.n and 1 <= j <= self.n
                assert 0 <= x <= cap
        out = [f'{self.n} 1 {self.n if self.budget is None else self.budget}']
        out += [f'{token_from_milli(self.q0 if i == 1 else 0)} {self.lengths.get(i, 0)} 1 1'
                for i in range(1, self.n + 1)]
        for mat in (self.adj, self.risk):
            out += [' '.join(token_from_milli(mat.get((i, j), 0)) for j in range(1, self.n + 1))
                    for i in range(1, self.n + 1)]
        out.append('0')  # no DAG edges in these witnesses
        window = {i: (i, i) for i in range(1, self.n+1)}
        for l, r in self.blocks:
            window[l] = window[r] = (l, r)
        out.extend(f'{l} {r}' for l, r in window.values())
        return ('\n'.join(out) + '\n').encode('ascii')

    def permutation(self, v):
        a = list(range(1, self.n+1))
        for bit, (lo, hi) in zip(v, self.blocks):
            if bit:
                a[lo-1], a[hi-1] = a[hi-1], a[lo-1]
        return a


class Native:
    """Read and evaluate from serialized original input, not from the recipe."""
    def __init__(self, raw):
        words = iter(raw.split())

        def bounded(lo, hi, decode=int):
            x = decode(next(words))
            assert lo <= x <= hi
            return x

        def dm(tok):
            left, sep, right = tok.partition(b'.')
            assert left.isdigit() and (not sep or (right.isdigit() and len(right) <= 3))
            return 1000*int(left) + int((right+b'000')[:3])

        self.n = n = bounded(1, 500)
        self.L = bounded(1, 200000)
        self.B = bounded(1, 10**15)
        self.jobs = [(bounded(0, 100000, dm), bounded(0, 50000),
                      bounded(1, 10000), bounded(1, 10000)) for _ in range(n)]
        self.S = [bounded(0, 100000, dm) for _ in range(n*n)]
        self.R = [bounded(0, 1000, dm) for _ in range(n*n)]
        self.D = [(bounded(1, n), bounded(1, n)) for _ in range(bounded(0, 5000))]
        self.W = [(bounded(1, n), bounded(1, n)) for _ in range(n)]
        assert all(x <= y for x, y in self.W)
        assert next(words, None) is None

    def eval(self, word):
        assert len(word) == self.n
        assert set(word) == set(range(1, self.n+1))
        assert all(self.W[x-1][0] <= ix <= self.W[x-1][1] for ix, x in enumerate(word, 1))
        pos = {x: ix for ix, x in enumerate(word)}
        assert all(pos[u] < pos[v] for u, v in self.D)
        c, ln = 0, self.L
        jobs = [self.jobs[x-1] for x in word]
        for _, o, p, q in jobs:
            c += ln*p + o*q
            ln += o
        c_pair = sum(self.L*p+o*q for _, o, p, q in jobs)
        c_pair += sum(jobs[i][1]*jobs[j][2] for j in range(self.n) for i in range(j))
        assert c_pair == c
        q = sum(j[0] for j in jobs)
        edges = [(u-1)*self.n+v-1 for u, v in zip(word, word[1:])]
        g = sum(self.S[e] for e in edges)
        r = sum(self.R[e] for e in edges)
        return dict(C=c, B=self.B, Q_milli=q, G_milli=g, R_milli=r, X_milli=q+g,
                    E=F(c, self.B)+F(r, RISK_MILLI_TO_EXP_DENOM), legal=c<=self.B,
                    unpenalized=F(100*(q+g), q+100000*(self.n-1)))


def exp_negative_interval(x, even_degree=40):
    """Certified lower and upper bound for e^(-x), x in [0,2].
    Starting beyond degree 1, |term| is nonincreasing and the tail alternates.
    Assumes even degree and the first omitted term is negative.
    """
    assert 0 <= x <= 2 and even_degree >= 2 and even_degree % 2 == 0
    total, term = F(1), F(1)
    for k in range(1, even_degree+1):
        term *= -x/k
        total += term
    return total-term*x/(even_degree+1), total


def log_ratio_interval(r, nterms=14):
    """log r = 2 arctanh((r-1)/(r+1)) with rational tail enclosure."""
    assert r > 0
    u = (r-1)/(r+1)
    v = 2*sum((u**(2*k+1)/F(2*k+1) for k in range(nterms)), F(0))
    assert abs(u)<1
    err = 2*abs(u)**(2*nterms+1)/(F(2*nterms+1)*(1-u*u))
    return v-err, v+err


def prove_strict_sign(bounds):
    lo, hi = bounds
    assert lo <= hi
    if lo > 0:
        return 1
    if hi < 0:
        return -1
    if lo == hi == 0:
        return 0
    return None


def safely_round_six(w):
    lo, hi = exp_negative_interval(w['E'])
    lo, hi = lo*w['unpenalized']*ROUND, hi*w['unpenalized']*ROUND
    target = (lo+F(1, 2))//1
    assert target-F(1, 2) < lo <= hi < target+F(1, 2)
    return '{}.{:06d}'.format(*divmod(target, ROUND))


def interaction(rows):
    X = {v:F(r['X_milli'], 1000) for v,r in rows.items()}
    E = {v:r['E'] for v,r in rows.items()}
    def alt(t):
        return sum(sigma(v)*x for v,x in t.items())
    for field in ['C', 'G_milli', 'R_milli', 'X_milli', 'E']:
        assert alt({v:r[field] for v,r in rows.items()}) == 0, field
    sections = []
    for j in (0, 1):
        A = X[0,j,0]
        b = X[1,j,0]-A
        c = X[0,j,1]-A
        assert A+b+c == X[1,j,1]
        assert E[1,j,1]-E[1,j,0]-E[0,j,1]+E[0,j,0] == 0
        sections.append(dict(A=A,b=b,c=c,rho=b*c/(A*(A+b+c))))
    K = prod((X[v] for v in BITS if sigma(v)>0))/prod((X[v] for v in BITS if sigma(v)<0))
    assert K == (1+sections[0]['rho'])/(1+sections[1]['rho'])
    groups = {}
    for v in BITS:
        a = rows[v]['E']
        groups[a] = groups.get(a,F(0)) + sigma(v)*rows[v]['unpenalized']
    interval = [F(0),F(0)]
    for a, w in groups.items():
        if w == 0:
            continue
        l, h = exp_negative_interval(a)
        lo, hi = sorted((l*w,h*w))
        interval[0] += lo
        interval[1] += hi
    return K, sections, groups, interval


def lower_signs(rows):
    """Log first/second face signs by integer products when penalty face differences are zero; ratio otherwise."""
    x = {v:F(r['X_milli']) for v,r in rows.items()}
    e = {v:F(r['E']) for v,r in rows.items()}
    def log_cmp(r, p):
        if not p:
            return sign(r-1)
        l, h=log_ratio_interval(r,60)
        d=prove_strict_sign([l-p,h-p])
        assert d is not None
        return d
    edges, faces = {}, {}
    for i in range(3):
        for u in (u for u in BITS if not u[i]):
            v=tuple(1 if j==i else u[j] for j in range(3))
            edges[f'{bitkey(u)}>{bitkey(v)}']=log_cmp(x[v]/x[u],e[v]-e[u])
    for k in range(3):
        q=[i for i in range(3) if i!=k]
        for w in (0,1):
            def t(a,b):
                u=[0,0,0];u[k]=w;u[q[0]]=a;u[q[1]]=b;return tuple(u)
            v00,v10,v01,v11=(t(0,0),t(1,0),t(0,1),t(1,1))
            faces[f'{k+1}={w}']=log_cmp(x[v11]*x[v00]/(x[v10]*x[v01]),
                                       e[v11]+e[v00]-e[v10]-e[v01])
    return edges,faces


def witnesses():
    for q, want in [(1000,1),(5000,0),(10000,-1),(14000,0),(20000,1)]:
        # Left/middle seam contributes 7 only at x=1,y=0; middle/right 2 only y=z=1.
        yield Witness(f'touching_Q{q//1000}',q,6,((1,2),(3,4),(5,6)),
                      {(2,1):3000,(1,3):7000,(4,3):1000,(6,5):1000,(3,6):2000},
                      log_sign=want,raw_sign=0)
    for q, want in [(1000,1),(4000,0),(8000,-1)]:
        yield Witness(f'one_separator_Q{q//1000}',q,7,((1,2),(4,5),(6,7)),
                      {(2,1):2000,(5,4):2000,(7,6):2000,(4,7):2800},
                      log_sign=want,raw_sign=0)
    for s,want in [(2000,1),(2800,0),(4000,-1)]:
        yield Witness(f'one_separator_seam_{s}',4000,7,((1,2),(4,5),(6,7)),
                      {(2,1):2000,(5,4):2000,(7,6):2000,(4,7):s},log_sign=want,raw_sign=0)
    for label,risk,want in [('positive',{(5,4):1000,(8,7):1000},1),
                            ('zero',{(5,4):1000},0),
                            ('negative',{(5,4):1000,(7,8):1000},-1)]:
        yield Witness(f'fully_separated_raw_{label}',4000,8,((1,2),(4,5),(7,8)),
                      {(2,1):2000,(5,4):2000,(8,7):2000},risk=risk,log_sign=1,raw_sign=want)
    yield Witness('fully_separated_genuine_only_triple',99400,8,((1,2),(4,5),(7,8)),
                  {(2,1):300,(4,5):600,(8,7):300},
                  risk={(2,1):498,(1,3):1000,(3,4):1000,(4,5):998,(5,6):1000,(6,8):1000,(8,7):498},
                  log_sign=-1,triple_only_gain=True)
    for s,want in [(2799,1),(2801,-1)]:
        yield Witness(f'rounded_alias_{s}',4000,481,((1,2),(4,5),(6,7)),
                      {(2,1):2000,(5,4):2000,(7,6):2000,(4,7):s},
                      risk={(i,j):1000 for i in range(1,482) for j in range(1,482) if i!=j},
                      log_sign=want,raw_sign=0)
    yield Witness('only_joint_budget_failure',4000,6,((1,2),(3,4),(5,6)),{},
                  lengths={2:1,4:1,6:1},budget=17)


def document():
    out={}
    for w in witnesses():
        raw=w.native()
        J=Native(raw)
        rows={v:J.eval(w.permutation(v)) for v in BITS}
        assert len({tuple(w.permutation(v)) for v in BITS})==8
        bad=[v for v,r in rows.items() if not r['legal']]
        assert all(r['X_milli']>0 for r in rows.values())
        rec={'name':w.name,'n':w.n,'input_sha256':sha256(raw).hexdigest(),
             'input_bytes':len(raw),'blocks':w.blocks,'legal_corners':8-len(bad),
             'corners':{bitkey(v):{k:(str(x) if isinstance(x,F) else x) for k,x in r.items()}
                        for v,r in rows.items()}}
        if bad:
            assert w.name=='only_joint_budget_failure' and bad==[ONE]
            assert all(rows[v]['C']==15+sum(v) for v in BITS)
            assert all(rows[v]['B']==17 for v in BITS)
            rec['affordability_note']='111 invalid; no original cube interaction computed.'
        else:
            assert all(r['C']==r['B'] for r in rows.values())
            K,secs,grp,sraw=interaction(rows)
            S=sign(K-1)
            assert w.log_sign is None or S==w.log_sign, w.name
            rs=prove_strict_sign(sraw)
            assert rs is not None
            assert w.raw_sign is None or rs==w.raw_sign, w.name
            rec.update(log_three_sign=S,three_odds_ratio=str(K),
                       sections=[{k:str(u) for k,u in d.items()} for d in secs],
                       raw_three_sign=rs, raw_three_nonzero_exponent_classes={str(a):str(g) for a,g in grp.items() if g},
                       score_round_6={bitkey(v):safely_round_six(r) for v,r in rows.items()})
            edges,faces=lower_signs(rows)
            rec['log_edge_signs']=edges
            rec['log_face_interaction_signs']=faces
            if w.triple_only_gain:
                baseline=rows[ZERO]
                signs={}
                for v,r in rows.items():
                    a,b=log_ratio_interval(F(r['X_milli'],baseline['X_milli']))
                    de=r['E']-baseline['E']
                    got=prove_strict_sign((a-de,b-de))
                    assert got==(0 if v==ZERO else 1 if v==ONE else -1)
                    signs[bitkey(v)]=got
                assert rows[ONE]['X_milli']==baseline['X_milli'] and baseline['E']-rows[ONE]['E']==F(4,10**6)
                rec['log_gain_vs_000_sign']=signs
                rec['log_gain_111_vs_000_exact']=str(F(4,10**6))
        out[w.name]=rec
    rounded=[out[f'rounded_alias_{s}'] for s in (2799,2801)]
    assert rounded[0]['score_round_6']==rounded[1]['score_round_6']
    assert rounded[0]['log_three_sign']==-rounded[1]['log_three_sign']==1
    s=[out[f'one_separator_seam_{ns}'] for ns in (2000,2800,4000)]
    for probe in ['log_edge_signs','log_face_interaction_signs']:
        assert all(v[probe]==s[0][probe] for v in s)
    a=[out[f'touching_Q{q}']['log_three_sign'] for q in [1,5,10,14,20]]
    b=[out[f'one_separator_Q{q}']['log_three_sign'] for q in [1,4,8]]
    print(json.dumps({'scope':'Eight stipulated orientations per explicit synthetic native witness; no solver or original validation replay.',
          'scoring_units':'milli X/Q/G/R; E is exact rational C/B + R_milli/500000; two fee evaluations agree for all rows.',
          'proof_numbers':'Signs use exact rational products or proven analytic enclosures. Rounded values verified by rational exponential enclosures, not float.',
          'witness_count':len(out),'corners_checked':8*len(out),
          'legal_corners':sum(v['legal_corners'] for v in out.values()),
          'two_seam_Q_signs_q_1_5_10_14_20':a,'one_seam_Q_signs_q_1_4_8':b,
          'same_strict_first_and_same_second_signs_for_one_seam_s_2_2p8_4':True,
          'both_rounded_cubes_identical_at_six_decimals':True,'witnesses':out},
          indent=2,sort_keys=True))


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--native',help='emit a named witness in original input format only')
    a=parser.parse_args()
    if not __debug__:
        parser.error('assert-based independent verification requires Python without -O')
    if a.native:
        names=[]
        for w in witnesses():
            if w.name==a.native:
                sys.stdout.buffer.write(w.native())
                return
            names.append(w.name)
        parser.error('unknown witness; choices: '+', '.join(names))
    else:
        document()


if __name__=='__main__':
    main()
