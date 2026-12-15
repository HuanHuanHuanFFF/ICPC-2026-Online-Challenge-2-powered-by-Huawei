"""Audit a longrun folder and extract legal schedules, trajectories and differences."""
import argparse
import collections
import csv
import json
import math
from pathlib import Path
import statistics as st
import subprocess
from longrun import BASE, CASES, EXPECTED, FIRST, sha


def write_rows(file, items):
    with file.open('w', encoding='utf8', newline='') as f:
        writer = csv.DictWriter(f, list(items[0]), lineterminator='\n')
        writer.writeheader()
        writer.writerows(items)


class Instance:
    def __init__(self, path):
        self.path = path
        data = iter(path.read_bytes().split())
        def num():
            return int(next(data))
        def milli():
            return round(float(next(data))*1000)
        n, self.initial, self.B = num(), num(), num()
        self.n = n
        self.Q = 0
        self.jobs = [None]
        for _ in range(n):
            self.Q += milli()
            self.jobs.append((num(), num(), num()))
        self.S, self.R = ([ [0]*(n+1) ] + [[0]+[milli() for _ in range(n)] for _ in range(n)]
                          for _ in range(2))
        self.arcs = [(num(),num()) for _ in range(num())]
        self.limits = [None] + [(num(),num()) for _ in range(n)]
        if next(data,None) is not None:
            raise ValueError("trailing input")

    def evaluate(self, seq):
        pos = [0]*(self.n+1)
        g, risk, last, size, cost = self.Q, 0, 0, self.initial, 0
        if len(seq) != self.n:
            raise ValueError("length")
        for k, v in enumerate(seq,1):
            if v < 1 or v > self.n or pos[v] or not self.limits[v][0] <= k <= self.limits[v][1]:
                raise ValueError("permutation or window")
            pos[v] = k
            out,p,q = self.jobs[v]
            cost += size*p+out*q
            size += out
            g += self.S[last][v]
            risk += self.R[last][v]
            last = v
        if cost > self.B or any(pos[i] >= pos[j] for i,j in self.arcs):
            raise ValueError("budget or precedence")
        den = self.Q+100000*(self.n-1)
        value = 100*(g/den if den else 1)*math.exp(-cost/self.B-.000002*risk)
        return cost,g,risk,value


def edges(seq):
    return set(zip(seq,seq[1:]))


def delta(problem, left, right):
    """Use the logarithmic mean to make the three contributions sum to the true delta."""
    a, b = problem.evaluate(left), problem.evaluate(right)
    gain = b[3]-a[3]
    logq = math.log(b[1]/a[1])
    dc = (a[0]-b[0])/problem.B
    de = .000002*(a[2]-b[2])
    z = logq+dc+de
    factor = a[3]*math.expm1(z)/z if z else a[3]
    if abs(factor*z-gain)>1e-8:
        raise ValueError("decomposition")
    pos = {v:i for i,v in enumerate(left)}
    idx = [pos[v] for v in right]
    n = problem.n
    inversions = sum(x>y for i,x in enumerate(idx) for y in idx[i+1:])
    exchanged = [sum(v>=k for v in idx[:k]) for k in range(1,n)]
    return dict(delta=gain, quality=factor*logq, cost=factor*dc, risk=factor*de,
                changed_edges=len(edges(left)-edges(right)),
                edge_fraction=len(edges(left)-edges(right))/(n-1),
                inversions=inversions, pair_fraction=inversions/math.comb(n,2),
                max_crossing=max(exchanged), cut=exchanged.index(max(exchanged))+1,
                max_shift=max(abs(i-v) for i,v in enumerate(idx)))


def audit_trace(problem, folder, meta):
    stem = "{case}-{group}-{restart}-{budget}".format(**meta)
    out, trace = (folder/(stem+ext) for ext in ('.out','.log'))
    if sha(out)!=meta['output'] or sha(trace)!=meta['trace']:
        raise ValueError(stem+" digest")
    seq = list(map(int,out.read_bytes().split()))
    cost,g,risk,score = problem.evaluate(seq)
    if abs(score-meta['score'])>1e-7:
        raise ValueError(stem+" official score")
    before, last_time, last_trees = -1., -1., -1
    checkpoints = {}
    seen = set()
    improvements = []
    end = False
    with trace.open() as f:
        for i,line in enumerate(f):
            if end:
                raise ValueError(stem+" trailing data")
            vals = line.split()
            if vals[0]=='END':
                if (float(vals[1]) != meta['elapsed'] or int(vals[2]) != meta['trees'] or
                        i != meta['records'] or last_time > meta['elapsed'] + 1e-6 or
                        last_trees > meta['trees'] or order != seq):
                    raise ValueError(stem+" terminal record")
                end = True
                continue
            us, calls, stage, c, q, r, *order = map(int,vals)
            t = us/1e6
            got = problem.evaluate(order)
            if (got[:3]!=(c,q,r) or got[3]<=before-1e-10 or t<last_time or calls<last_trees
                    or stage not in range(6)):
                raise ValueError((stem,i,"record mismatch"))
            before, last_time, last_trees = got[3], t, calls
            seen.update(zip(order,order[1:]))
            for limit in (5,50,100,200,320,400,450,490):
                if t <= limit < meta["budget"]:
                    checkpoints[limit] = (before,order)
            if not meta['restart']:
                improvements.append(dict(run=stem,seconds=t,tree_calls=calls,phase=stage,score=before))
    if not end:
        raise ValueError(stem+" missing END")
    return dict(**meta, id=stem, QG_milli=g, C=cost, E_milli=risk,
                last_gain=last_time, last_phase=improvements[-1]['phase'] if improvements else stage,
                seq=seq, snapshots=checkpoints, seen=seen, history=improvements)


def analyze(folder, out, short_only=False):
    folder = folder.resolve()
    src = folder/'inputs'
    setup = json.loads((folder/'run.json').read_bytes())
    if sha(src/BASE)!=EXPECTED or sha(folder/'probe.cpp')!=setup['probe']:
        raise ValueError("solver")
    for name,sig in setup['inputs'].items():
        if sha(src/name)!=sig:
            raise ValueError(name)
    out.mkdir(parents=True, exist_ok=True)
    (out/"best").mkdir(exist_ok=True)
    items, diffs, summaries, histories, shared, finals = [], [], [], [], [], []
    bank = {}
    for case in CASES:
        problem = Instance(src/f'bench0-{case}.in')
        cases = {}
        specs = [(5,0),(50,0)] if short_only else [(500,0),(50,0)]+[(5,i) for i in range(setup['extra']+1)]
        for g in range(2):
            for budget, rep in specs:
                stem = f"{case}-{g}-{rep}-{budget}"
                meta = json.loads((folder/(stem+'.json')).read_bytes())
                if meta['seed']!=FIRST[g]+100003*rep or not budget-.01<=meta['elapsed']<=budget+3:
                    raise ValueError((stem,meta))
                rec = audit_trace(problem, folder, meta)
                if rec['id'] != stem:
                    raise ValueError(stem)
                cases[g,budget,rep] = rec
                bank[stem] = rec['seq']
                histories.extend(rec['history'])
                items.append({k:v for k,v in rec.items() if k not in ('seq','snapshots','seen','history')})
        def compare(kind, g, a, b):
            diffs.append(dict(case=case, group=g, comparison=kind, start=a['id'], finish=b['id'],
                              n=problem.n, **delta(problem,a['seq'],b['seq'])))
        for g in range(2):
            s,m = cases[g,5,0], cases[g,50,0]
            compare("5_to_50",g,s,m)
            if short_only:
                continue
            h = cases[g,500,0]
            multi = max((r for (i,b,_),r in cases.items() if i==g and b==5),key=lambda r:r["score"])
            compare("50_to_500",g,m,h)
            compare("5_to_500",g,s,h)
            compare("10x5_to_50",g,multi,m)
            compare("10x5_to_500",g,multi,h)
            compare("5_to_other5",g,s,cases[1-g,5,0])
            for t,(score,seq) in h["snapshots"].items():
                if t in (5,50,320):
                    snap = h["id"]+f"@{t}"
                    bank[snap] = seq
                    compare(f"same_run_{t}_to_500",g,dict(id=snap,seq=seq),h)
            summaries.append(dict(case=case,group=g,n=problem.n,best5_id=multi['id'],
                                  standalone_5=s['score'],standalone_50=m['score'],
                                  standalone_500=h['score'],best_of_ten_5=multi['score'],
                                  last_gain_500=h['last_gain'],
                                  **{f'within500_at{t}':v[0] for t,v in h['snapshots'].items()}))
        if short_only:
            continue
        def pool(b):
            return [r for (g,t,i),r in cases.items() if t==b]
        high = [edges(r['seq']) for r in pool(500)]
        lo = [edges(r['seq']) for r in pool(5)]
        agreement = high[0]&high[1]
        lo_union = set.union(*lo)
        ever = set.union(*(r['seen'] for r in pool(5)))
        shared.append(dict(case=case,n=problem.n,shared_500=len(agreement),
                           shared_500_absent_5_final=len(agreement-lo_union),
                           shared_500_absent_5_archive=len(agreement-ever),
                           shared_5_mean=st.mean(len(a&b) for i,a in enumerate(lo) for b in lo[:i]),
                           new_500_mean=st.mean(len(e-lo_union) for e in high),
                           new_500_even_in_trace=st.mean(len(e-ever) for e in high)))
        winner = max(cases.values(),key=lambda r:r['score'])
        target = out/"best"/(case+".out")
        target.write_bytes((folder/(winner['id']+'.out')).read_bytes())
        official = subprocess.check_output([src/"score.exe",problem.path,target.resolve()],text=True,timeout=15)
        if "valid: yes" not in official or abs(float(official.split()[-1])-winner['score'])>1e-7:
            raise ValueError("final verification "+case)
        finals.append(dict(case=case,run=winner['id'],score=winner['score'],
                           input_sha256=sha(problem.path),output_sha256=sha(target)))
    write_rows(out/'runs.csv',items)
    write_rows(out/'comparisons.csv',diffs)
    write_rows(out/'history.csv',histories)
    if not short_only:
        write_rows(out/'checkpoints.csv',summaries)
        write_rows(out/'edges.csv',shared)
        write_rows(out/'references.csv',finals)
    (out/'orders.json').write_text(json.dumps(bank,separators=(',',':')),encoding='utf8')
    print(len(items),'finals,',sum(r['records'] for r in items),'validated records')
    for kind in dict.fromkeys(row['comparison'] for row in diffs):
        part = [row for row in diffs if row['comparison']==kind]
        print(kind,'wins',sum(r['delta']>1e-8 for r in part),
              'delta/QG/C/E',*(round(sum(r[k] for r in part)/2,6) for k in ('delta','quality','cost','risk')))


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('run',type=Path)
    ap.add_argument('output',type=Path)
    ap.add_argument('--short-only',action='store_true')
    args = ap.parse_args()
    analyze(args.run,args.output,args.short_only)
