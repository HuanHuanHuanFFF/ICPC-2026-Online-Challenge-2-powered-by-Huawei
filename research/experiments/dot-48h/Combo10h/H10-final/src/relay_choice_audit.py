"""Counterfactual choose from a single candidate pool; contrast a supplied-donor positive control."""
from pathlib import Path
import itertools,json,hashlib,subprocess,sys,statistics
sys.path.insert(0,'bench_evidence')
from judge import Instance
d=Path('evidence/relay-choice');d.mkdir(exist_ok=True,parents=True)
pack=Path('bench_evidence/frozen_rack')
old=[json.loads(x)for x in (pack/'archives.jsonl').read_text().splitlines()]
def data(raw,a,b,c,fixed=0):return raw+('\n'.join([a,b,c,str(fixed)])+'\n').encode()
def solve(I,raw,a,b,c):
    r=subprocess.run(['bin/relaychoice-replay'], input=data(raw,a,b,c),capture_output=True,check=True,timeout=4)
    ok,sz,paid,changed,diff,p,q,lower,upper=map(int,r.stderr.decode().split()[1:])
    vals=[I.judge(l)for l in r.stdout.splitlines()]
    assert len(vals)==3 and all(z['valid']for z in vals)
    base=I.judge(a.encode());assert base['valid']
    S=[z['score']for z in vals]
    assert S[0]<=S[1]+2e-9 and S[1]<=S[2]+2e-9
    if ok:
       raw,patch,best=[list(map(int,q.split()))for q in r.stdout.splitlines()]
       a,b,c=[list(map(int,v.split()))for v in (a,b,c)]
       assert set(raw[:p])==set(patch[:p]) and all(set(patch[:p])!=set(z[:p])for z in (a,b,c))
       assert all(set(best[:q])!=set(z[:q])for z in (a,b,c))
    return dict(active=bool(ok),pool=sz,paid=paid,changed=bool(changed),newsets=bool(diff),
       parent=base['score'],scores=S,overroot_raw=bool(lower),overroot_projected=bool(upper),slice=q)
L=[]
for hold in old:
    f=pack/'inputs'/hold['case']['file'];X=f.read_bytes()
    assert hashlib.sha256(X).hexdigest()==hold['case']['sha256']
    I=Instance(f)
    ref=hold['late_order']
    others=[r[0]for r in hold['orders']if r[0]!=ref]
    for j in range(len(others)):
        k=(j+max(1,len(others)//2))%len(others)
        t=solve(I,X,ref,others[j],others[k])
        L.append(dict(case=f.name,shift=j,**t))
# Two donated shapes given explicitly, neither hidden nor used in the release program.
base=Path('evidence/prefix-salvage-proof/anchored.in')
I=Instance(base);raw=base.read_bytes();n=116;a=list(range(1,n+1))
target=a[:20]+list(reversed(a[20:26]))+a[26:]
worse=target[:69]+list(reversed(target[69:87]))+target[87:]
weaker=a[:20]+[24,26,25,23,22,21]+a[26:]
enc=lambda w:' '.join(map(str,w))
q=[]
for w in (weaker,worse):
    R=subprocess.run(['bin/prefixsalvage-replay'],input=raw+f'{enc(a)}\n{enc(w)}\n23\n'.encode(),
          capture_output=True,check=True,timeout=4)
    J=I.judge(R.stdout)
    assert J['valid'] and J['cost']==J['budget']
    q.append((I.judge(enc(w).encode())['score'],J['score'],R.stderr.decode().strip()))
assert q[0][0]>q[1][0] and q[0][1]<q[1][1]
summary=dict(archives=len(old),pools=len(L),activated=sum(z['active']for z in L),
             changed=sum(z['changed']for z in L),shape_changed=sum(z['newsets']for z in L),
             after_raw_orientation_over_old=sum(z['overroot_raw']for z in L),
             after_new_orientation_over_old=sum(z['overroot_projected']for z in L),
             strict_same_pool_win=sum(z['scores'][2]>z['scores'][1]+1e-9 for z in L),
             mean_raw_salvage_gain=statistics.mean(z['scores'][1]-z['scores'][0]for z in L),
             mean_new_selection_gain=statistics.mean(z['scores'][2]-z['scores'][1]for z in L),
             manufactured_ranking_reversal=q,
             limitation='owned parent archive follows full paid run; replay stage uncharged in these scores; donor ranking holds on identical pool, not as a whole solver')
(d/'records.jsonl').write_text(''.join(json.dumps(r)+'\n'for r in L))
(d/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
print(json.dumps(summary),flush=True)
