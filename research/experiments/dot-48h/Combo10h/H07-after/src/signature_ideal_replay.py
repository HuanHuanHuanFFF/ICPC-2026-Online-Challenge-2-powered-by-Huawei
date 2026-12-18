"""Replay three known short shapes only; the enumerated witness is never passed to C++."""
from pathlib import Path
import hashlib,json,subprocess,itertools,random,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
dst=Path('evidence/signature-ideal-proof')
dst.mkdir(parents=True,exist_ok=True)
R=random.Random(2663724798)
word=lambda xs:' '.join(map(str,xs))
done=[]
for t in range(12):
    n=122+7*t;k=4 if t%3!=2 else 6;left=n//2-k//2
    pool=list(range(left+1,left+k+1));pre=list(range(1,left+1));post=list(range(left+k+1,n+1))
    if k==4:
        anchors=[[0,1,2,3],[1,2,3,0],[2,3,0,1]]
        wish=[0,3,1,2] if t%2==0 else [3,1,2,0]
    else:
        anchors=[[0,1,2,3,4,5],[2,3,4,5,0,1],[4,5,0,1,2,3]]
        wish=[1,3,5,0,2,4] if t%2==0 else [2,5,1,3,0,4]
    if t>0:
        R.shuffle(pool)
    expand=lambda q:pre+[pool[x]for x in q]+post
    roots=list(map(expand,anchors));goal=expand(wish)
    kept_pairs=set(zip(goal,goal[1:]));block=set(pool)
    pos={p:i for i,p in enumerate(goal,1)};var=[p in block for p in range(1,n+1)]
    common=[(x,y)for x in pool for y in pool if x!=y
        and all(w.index(x)<w.index(y)for w in roots+[goal])and R.random()<.55]
    weights=[(1,1,1,1)]*n
    # Identical p and O yields exact budget for every chronology, not hidden transfer.
    B=n*(n+3)//2
    case=dst/f'signed-{t:02d}.in'
    G=[[100 if (x,y)in kept_pairs else 1+((x*31+y*19+t*23)%23)
          for y in range(1,n+1)]for x in range(1,n+1)]
    rr=[[0]*n for _ in range(n)]
    windows=[(left+1,left+k)if x in block else (pos[x],pos[x])for x in range(1,n+1)]
    case.write_text('\n'.join(map(word,[(n,1,B),*weights,*G,*rr,(len(common),),*common,*windows]))+'\n')
    z=Instance(case)
    j=lambda seq:z.judge(word(seq).encode())
    original=[j(w)for w in roots];assert all(x['valid']and x['cost']==B for x in original)
    p=left+k//2;Rsets=[set(r[:p])for r in roots]
    assert {x for x in block if any(x in R for R in Rsets)}==block
    assert not {x for x in block if all(x in R for R in Rsets)}
    scores=[j(w)for w in (pre+list(q)+post for q in itertools.permutations(pool))]
    optimum=max(x['score']for x in scores if x['valid'])
    assert abs(j(goal)['score']-optimum)<1e-12
    cases={}
    for name,fixed in (('one','fixed'),('compound','fixed'),('compound','blind')):
        program='bin/signature-'+('one-'if name=='one'else '')+'replay'
        payload=case.read_bytes()+(''.join(word(q)+'\n'for q in roots)+str(p if fixed=='fixed'else 0)+'\n').encode()
        r=subprocess.run([program],input=payload,capture_output=True,check=True,timeout=5)
        seq=list(map(int,r.stdout.split()));score=z.judge(r.stdout);assert score['valid']and score['cost']==B
        y,v,width,signed,need=map(int,r.stderr.decode().split()[1:])
        if y:assert set(seq[:v])not in [set(s[:v])for s in roots]
        if name=='one':assert not y
        if fixed=='fixed'and name=='compound':assert y and v==p and width>=2 and need
        cases[name+'/'+fixed]=dict(activated=bool(y),p=v,literals=width,signed=signed,
                                  score=score['score'],best=(abs(score['score']-optimum)<1e-12))
    done.append(dict(n=n,free=k,common_edges=len(common),B=B,in_sha256=hashlib.sha256(case.read_bytes()).hexdigest(),
                     old_max=max(x['score']for x in original),optimum=optimum,metrics=cases))
solved=sum(x['metrics']['compound/blind']['best']for x in done)
result=dict(cases=len(done),single_cannot_activate=len(done),fixed_case_output=sum(x['metrics']['compound/fixed']['activated']for x in done),
     fixed_case_global_optimum=sum(x['metrics']['compound/fixed']['best']for x in done),
     blind_case_global_optimum=solved,all_legal_at_exact_B=True,details=done,
     scope='manufactured four/six flexible tasks in an otherwise fixed word; deliberately no single literal can exclude all 3 archived prefixes at chosen cut; not production frequency')
(dst/'schedule-summary.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps({k:v for k,v in result.items()if k not in ('details','scope')}),flush=True)
