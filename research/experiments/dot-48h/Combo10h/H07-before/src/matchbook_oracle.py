"""Own tiny brute matchings + full exact-budget re-pair (no contest data)."""
from pathlib import Path
from itertools import permutations
import json, random, subprocess, sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
p=Path('evidence/matchbook-proof'); p.mkdir(exist_ok=True)
R=random.Random(62010420)
F=1<<55
def line(xs): return ' '.join(map(str,xs))
def write(path,n,L,B,v,S,risk,arcs,windows):
    path.write_text('\n'.join(map(line,[(n,L,B)]+v+S+risk+[(len(arcs),)]+arcs+windows))+'\n')
    return Instance(path)
def call(bin,stdin):
    return subprocess.run(['bin/'+bin],input=stdin,capture_output=True,text=True,check=True,timeout=7)
rows=[]; verified=independent=invalidPair=0
for i in range(200):
    n=R.randrange(5,15); order=list(range(1,n+1));R.shuffle(order);pos={x:j+1 for j,x in enumerate(order)}
    windows=[(1,n)if i%4==0 else (R.randint(1,pos[x]),R.randint(pos[x],n))for x in range(1,n+1)]
    arcs=[(u,v)for u in order for v in order if pos[u]<pos[v]and R.random()<.145]
    v=[(R.randrange(11,101),R.randrange(50001),R.randrange(1,10001),1)for _ in order]
    S=[[R.randrange(101)for _ in order]for _ in order]
    risk=[[R.randrange(1001)/1000 for _ in order]for _ in order]
    path=p/'last-small.in';z=write(path,n,102,10**15,v,S,risk,arcs,windows)
    off=i%2;m=(n-off)//2;root=line(order)
    x=call('matchbook-scope',path.read_text()+root+f'\n{off} {i%3}\n').stdout.splitlines()
    assert len(x)==m+3 and int(x[0])==m,(x,i)
    weights=[list(map(int,b.split()))for b in x[1:m+1]]
    a=[k-1 for k in map(int,x[m+1].split())]
    assert sorted(a)==list(range(m))
    feas=[]
    for q in permutations(range(m)):
        w=[weights[ii][j]for ii,j in enumerate(q)]
        if max(w)<F: feas.append(sum(w))
    val=sum(weights[ii][j]for ii,j in enumerate(a));assert val==min(feas),(i,a,val,min(feas))
    verified+=len(feas)
    pair=[(order[off+2*x],order[off+2*y+1])for x,y in enumerate(a)]
    if x[m+2]!='0':
        c=list(map(int,x[m+2].split()));s=z.judge(line(c).encode());assert s['valid'],(i,c,s)
        assert c[:off]==order[:off] and c[off+2*m:]==order[off+2*m:]
        assert set(zip(c[off:off+2*m:2],c[off+1:off+2*m:2]))==set(pair)
        independent+=1
    else:
        # Independently enumerate all macro orders, not only whether the code rejected one.
        # The tiny domain has zero cost obstruction (B large).
        comp=[j for q in permutations(pair) if (j:=z.judge(line(order[:off]+[u for pair in q for u in pair]+order[off+2*m:]).encode()))['valid']]
        assert not comp, (i,pair,comp[0])
        invalidPair+=1
    rows.append([i,n,len(feas),a,x[m+2]!='0'])
n=96;order=list(range(1,n+1));A=order[::2];B=order[1::2];donor=[u for q in zip(A,B[7:]+B[:7])for u in q]
targ=set(zip(donor,donor[1:]));own=set(zip(order,order[1:]));V=[(1,n)]*n;V[0]=(1,1)
path=p/'graph-derived-pair-shift.in';z=write(path,n,100,100*n+n*(n+1)//2,[(1,1,1,1)]*n,[[100 if(u,v)in targ else 33 if(u,v)in own else 1 for v in order]for u in order],[[0]*n for _ in order],[],V)
cases={}
for style in range(3):
    h=call('matchbook-replay',path.read_text()+line(order)+f'\n0 {style} 130 70\n')
    q=z.judge(h.stdout.encode());assert q['valid'];cases[style]={'actual':q,'trace':h.stderr.strip(),'right':h.stdout.split()==list(map(str,donor))}
s={'tiny':{'instances':len(rows),'finite_matchings':verified,'legal_contract':independent,'cycle_or_window_rejects':invalidPair},'large':{'root':z.judge(line(order).encode()),'known_goal':z.judge(line(donor).encode()),'results':cases}}
(p/'completions.jsonl').write_text('\n'.join(map(json.dumps,rows))+'\n')
(p/'result.json').write_text(json.dumps(s,indent=2)+'\n');print(json.dumps(s))
