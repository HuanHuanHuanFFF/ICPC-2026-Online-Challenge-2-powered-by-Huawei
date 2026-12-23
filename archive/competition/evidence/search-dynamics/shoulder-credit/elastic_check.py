#!/usr/bin/env python3
# Directly materialize all cuts and all five-word orders, using the whole original task graph to grade each.
from pathlib import Path
import argparse,json,gzip,random,itertools,collections,tempfile,subprocess,io
from small_check import make,judge,original_word,Instance,sha,H

def main():
 p=argparse.ArgumentParser();p.add_argument('binary',type=Path);p.add_argument('--cases',type=int,default=100);args=p.parse_args();bins=args.binary.resolve();tot=collections.Counter();saved=False;logs=[]
 with tempfile.TemporaryDirectory()as tmp:
  d=Path(tmp)
  for g in range(args.cases):
   n=8+g%5;seed=209930017+4391*g;raw,base,model=make(n,seed);r=random.Random(seed^43);sites=[(i,j,k)for i in range(1,n)for j in range(1,n)for k in range(1,n)if min(abs(i-j),abs(k-i),abs(k-j))>=3];r.shuffle(sites);sites=sites[:6];(d/'root').write_bytes(original_word(base));(d/'sites').write_text(''.join('%d %d %d\n'%t for t in sites));s=subprocess.run([str(bins),str(d/'root'),str(d/'sites')],input=raw,capture_output=True);assert not s.returncode,(g,s.returncode,s.stdout[-400:],s.stderr);out=s.stdout.splitlines();assert len(out)==len(sites)*2;inst=Instance.read(io.BytesIO(raw));r0=inst.judge(original_word(base),True);allq=[]
   for gidx,(i,j,k)in enumerate(sites):
    heads=sorted([i-1,j-1,k-1]);groups=[tuple(base[h:h+2])for h in heads];word=[(base[i-1],base[j])];third=heads.index(k-1);one=set(word[0]);word.extend((x,)for gro in groups for x in gro if x not in one);assert len(word)==5;blocks=[base[:heads[0]],base[heads[0]+2:heads[1]],base[heads[1]+2:heads[2]],base[heads[2]+2:]];counts=[[0,0],[0,0]];mx=[-1e90,-1e90];nxt=[-1e90,-1e90];comp=[]
    for level in range(2):
     nums=list(map(int,out[2*gidx+level].split()));assert nums[:4]==[i,j,k,2+level];comp.append((tuple(nums[4:9]),tuple(x-1 for x in nums[9:])))
    bests=[None,None]
    for permutation in itertools.permutations(word):
     u=tuple(itertools.chain.from_iterable(permutation));limits=[0]
     for z in permutation:limits.append(limits[-1]+len(z))
     for ta,cut1 in enumerate(limits):
      for cut2 in limits[ta:]:
       seg=[u[:cut1],u[cut1:cut2],u[cut2:]]
       if set(seg[third])==set(groups[third]):continue
       q=blocks[0]+seg[0]+blocks[1]+seg[1]+blocks[2]+seg[2]+blocks[3];jv=judge(q,model)
       if jv is None:continue
       bounds=(cut1==2 and cut2==4);levels=(0,1)if bounds else(1,)
       for lv in levels:
        counts[lv][0]+=1
        if jv[0]>model[2]:continue
        counts[lv][1]+=1;mx[lv]=max(mx[lv],jv[3]);
        if q==comp[lv][1]:bests[lv]=jv
    scores=[];a=[]
    for lv in range(2):
     cnt,q=comp[lv];assert tuple(counts[lv])==cnt[:2],(seed,i,j,k,lv,counts,cnt,base,raw)
     assert bool(q)==bool(counts[lv][1]);score=None
     if q:
      assert bests[lv] is not None and mx[lv]-bests[lv][3]<1e-12 and cnt[2:5]==bests[lv][:3];verify=inst.judge(original_word(q),True);assert verify['legal'];score=float(verify['score'])
     scores.append(score);a.append(dict(geometry=cnt[0],budgeted=cnt[1],score=score,C=cnt[2],G=cnt[3],R=cnt[4],word=[x+1 for x in q]));tot[('rigid','flexible')[lv]+'_geometry']+=cnt[0];tot[('rigid','flexible')[lv]+'_affordable']+=cnt[1]
    tot['individual_3site_queries']+=1;tot['flexible_feasible_only']+=bool(scores[1] is not None and scores[0] is None);improves=scores[1]is not None and scores[1]>max(float(r0['score']),scores[0]if scores[0]is not None else -1)+1e-10;tot['flexible_over_rigid_and_root']+=improves;allq.append(dict(sites=[i,j,k],rigid=a[0],flexible=a[1]))
    if not saved and not r0['budget_slack']and improves and scores[0]is None:
     (H/'elastic-tight-witness.in').write_bytes(raw);(H/'elastic-tight-witness.json').write_text(json.dumps(dict(n=n,seed=seed,root=[x+1 for x in base],root_original_score=r0,sites=[i,j,k],rigid=a[0],flexible=a[1]),indent=2)+'\n');saved=True
   logs.append(dict(n=n,seed=seed,input_sha256=sha(raw),root=[x+1 for x in base],queries=allq));tot['graphs']+=1;tot['exact_budget_graphs']+=not r0['budget_slack'];
 with gzip.open(H/'elastic-oracle.jsonl.gz','wt',compresslevel=8)as f:
  for u in logs:f.write(json.dumps(u,separators=(',',':'))+'\n')
 ans={**dict(tot),'witness':saved,'scope':'Exact chosen five-word / 3-gap fibers on synthetic original inputs. Rigid gaps receive two original jobs each; flexible may take zero or more.'};(H/'elastic-oracle-summary.json').write_text(json.dumps(ans,indent=2)+'\n');print(ans)
if __name__=='__main__':main()
