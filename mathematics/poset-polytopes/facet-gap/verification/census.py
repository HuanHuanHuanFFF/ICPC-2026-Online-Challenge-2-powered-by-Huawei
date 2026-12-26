#!/usr/bin/env python3
"""Independently audit a poset catalogue via maximal cliques, not path DP (Python >=3.10)."""
import argparse, collections, gzip, hashlib, json, pathlib, urllib.request

BASE = "https://users.cecs.anu.edu.au/~bdm/data/"
SHA = [
"f4a8ae8e74ddfb896a256de4e3099911dcaa6a9302591713898069b0bcd6e3d7",
"f7780ad4c5abafa18bd272b2a8d646300aa8941b35d5b14a1ec97b820f9c99b8",
"ba0f73a9003f831e7bc98e4398af635a9f14898cc285566f9d3973559b5ab667",
"8e3a88a02d3b8253e1f71d04abfcdfed0399aaf4d8edba54e96b3bc87215a95b",
"02b9a2d8249cd2eb8102673e0a5c52eb92a00c7ad6e1e538c0f7adfd72bc8792",
"2eb186bd87f397d2a4b43d328bda161b231bfbcde8789f9cac9186c1c878396a",
"448ff62d042946b2ebc7158bc23cca9928debbde2ff74073f5e126a2a76e298a",
"2f84d1e3c0452ab7c18181fa829cabd42bde15220c581d3c1cd6546a08f61818",
"a5712fa25b616d7bf0bce06a4a209237d13425a245685a437c96dc00045ec767"]

def bits(s):
    while s:
        b = s & -s
        yield b.bit_length()-1
        s ^= b

def cliques(nei):
    """Bron--Kerbosch with pivot: only inclusion-maximal cliques."""
    out = []
    def visit(r,p,x):
        if not (p|x):
            out.append(r)
            return
        pivot = ((p|x) & -(p|x)).bit_length()-1
        choices = p & ~nei[pivot]
        while choices:
            q = choices & -choices
            i = q.bit_length()-1
            visit(r|q, p & nei[i], x & nei[i])
            p ^= q
            x |= q
            choices ^= q
    visit(0,(1<<len(nei))-1,0)
    return out

def analyse(n, covers):
    full=(1<<n)-1
    up=[0]*n
    down=[0]*n
    for i,j in covers:
        if i==j or i<0 or j<0 or i>=n or j>=n or (up[i] >> j)&1: raise ValueError("bad edge")
        up[i]|=1<<j
    for k in range(n):
        for i in range(n):
            if (up[i]>>k)&1: up[i]|=up[k]
    if any((x>>i)&1 for i,x in enumerate(up)): raise ValueError("cycle")
    for i,f in enumerate(up):
        for j in bits(f): down[j]|=1<<i
    if any(up[i]&down[j] for i,j in covers): raise ValueError("redundant (non-Hasse) edge")
    comparable=[a|b for a,b in zip(up,down)]
    chains=cliques(comparable)
    ants=cliques([full^(f|1<<i) for i,f in enumerate(comparable)])
    width=max(map(int.bit_count,ants))
    pure=len({c.bit_count() for c in chains})==1
    m0=down.count(0); m1=up.count(0)
    K=len(covers)+m0+m1-n; gap=len(chains)-K
    # Distinct strict upper/lower segments of *actual* maximal chains through i.
    u=[]; d=[]
    for i in range(n):
        passing=[c for c in chains if c&(1<<i)]
        u.append(len({c & up[i] for c in passing}))
        d.append(len({c & down[i] for c in passing}))
        assert u[-1]*d[-1]==len(passing)
    fails=[]; lowbad=0
    for a in sorted(ants):
        elems=list(bits(a))
        lower=sum((u[i]-1)*(d[i]-1) for i in elems)
        upper=sum(u[i]*d[i]-1 for i in elems)
        misses=sum(not (a&c) for c in chains)
        assert upper==len(chains)-len(elems)-misses and gap<=upper+misses
        lowbad+=(gap<lower)
        if gap>upper:
            fails.append(dict(A=elems,U=upper,L=lower,M=misses,D=gap-upper))
    return dict(K=K,delta=gap,c=len(chains),width=width,pure=pure,lower_failures=lowbad,
                antichain_count=len(ants),failures=fails)

def datafile(n,input_dir,fetch=False):
    name=f"hasse{n}.txt"+(".gz" if n==9 else "")
    p=input_dir/name
    if not p.exists() and fetch:
        input_dir.mkdir(parents=True,exist_ok=True)
        with urllib.request.urlopen(BASE+name,timeout=60) as r: p.write_bytes(r.read())
    b=p.read_bytes()
    if hashlib.sha256(b).hexdigest()!=SHA[n-1]: raise ValueError(f"digest mismatch on {p}")
    return (gzip.decompress(b) if n==9 else b).decode("ascii").splitlines()

def run(n, lines, fout):
    stats=dict(n=n,posets=len(lines),maximal_antichains=0,failing_posets=0,
               failing_antichains=0,maximum_witness_posets=0,pure_failing_posets=0,
               both_posets=0,lower_failing_antichains=0)
    hist=collections.Counter(); defects=collections.Counter()
    for idx,line in enumerate(lines,1):
        t=line.split(); N,e=map(int,t[:2])
        if n!=N or len(t)!=2+e or any(len(k)!=2 for k in t[2:]): raise ValueError("bad row")
        covers=[tuple(map(int,k)) for k in t[2:]]
        info=analyse(n,covers)
        stats['maximal_antichains']+=info.pop('antichain_count')
        stats['lower_failing_antichains']+=info.pop('lower_failures')
        fs=info['failures']
        if fs:
            maxw=any(len(w['A'])==info['width'] for w in fs)
            stats['failing_posets']+=1
            stats['failing_antichains']+=len(fs)
            stats['maximum_witness_posets']+=int(maxw)
            stats['pure_failing_posets']+=int(info['pure'])
            stats['both_posets']+=int(maxw and info['pure'])
            hist[e]+=1
            defects[max(f['D'] for f in fs)]+=1
            print(json.dumps(dict(n=n,line=idx,covers=covers,**info),separators=(',',':')),file=fout)
    stats['fails_by_cover_count']=dict(sorted(hist.items()))
    stats['fails_by_largest_defect']=dict(sorted(defects.items()))
    return stats

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--inputs',type=pathlib.Path,default=pathlib.Path('inputs'))
    p.add_argument('--out',type=pathlib.Path,default=pathlib.Path('results'))
    p.add_argument('--fetch',action='store_true',help='download missing pinned McKay input files')
    p.add_argument('--max-n',type=int,choices=range(1,10),default=9)
    args=p.parse_args(); args.out.mkdir(parents=True,exist_ok=True); rows=[]
    for n in range(1,args.max_n+1):
        with (args.out/f'violations-{n}.jsonl').open('w',encoding='utf8') as f:
            s=run(n,datafile(n,args.inputs,args.fetch),f)
        rows.append(s); print(json.dumps(s),flush=True)
    (args.out/'summary.json').write_text(json.dumps(rows,indent=2)+'\n',encoding='utf8')
if __name__=='__main__': main()
