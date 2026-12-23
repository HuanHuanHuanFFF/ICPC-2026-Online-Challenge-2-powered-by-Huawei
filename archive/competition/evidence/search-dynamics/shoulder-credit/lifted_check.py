#!/usr/bin/env python3
"""Independently rebuild the recruited hinges and physically materialize every ordered partition of six true words."""
import argparse,pathlib,io,json,itertools,random,tempfile,subprocess,collections,gzip,math
from small_check import make,judge,Instance,original_word,sha,H

def predicted(base,model,hinges,span):
 n,L,B,J,S,R,W,D=model;G=judge(base,model)[1];p=(None,)+base+(None,)
 def val(x,y):return 0 if x is None or y is None else 1000*S[x][y]-math.floor(.000002*G*R[x][y]+.5)
 hs=sorted(hinges);ret=[]
 for g,h in enumerate(hs):
  left=min(span,h,(h-hs[g-1]-1)//2 if g else n);right=min(span,n-h,(hs[g+1]-h-1)//2 if g+1<3 else n)
  w1=min(range(1,left+1),key=lambda w:val(p[h-w],p[h-w+1])+1800*(w-1));w2=min(range(1,right+1),key=lambda w:val(p[h+w],p[h+w+1])+1800*(w-1));ret.append((h-w1+1,h,h+w2))
 return ret

def main():
 p=argparse.ArgumentParser();p.add_argument('binary',type=pathlib.Path);p.add_argument('--cases',type=int,default=60);a=p.parse_args();cnt=collections.Counter();rng=random.Random(611788);examples=[];logs=[]
 with tempfile.TemporaryDirectory()as tmp:
  td=pathlib.Path(tmp)
  for g in range(a.cases):
   n=12+g%23;seed=7786427+1393*g;raw,base,data=make(n,seed);r=random.Random(seed^823);hinges=[(i,j,k)for i in range(1,n)for j in range(1,n)for k in range(1,n)if min(abs(i-j),abs(i-k),abs(j-k))>=3];r.shuffle(hinges);hs=hinges[:2];queries=[(i,j,k,span)for i,j,k in hs for span in (1,6)];(td/'root').write_bytes(original_word(base));(td/'sites').write_text(''.join('%d %d %d %d\n'%z for z in queries));spy=subprocess.run([str(a.binary.resolve()),str(td/'root'),str(td/'sites')],input=raw,capture_output=True);assert spy.returncode==0,(spy.returncode,g,spy.stdout[-1000:],spy.stderr);out=spy.stdout.splitlines();assert len(out)==2*len(queries);inst=Instance.read(io.BytesIO(raw));root=inst.judge(original_word(base),True);assert root['legal'];graph=[]
   for idx,(i,j,k,span)in enumerate(queries):
    prec=predicted(base,data,[i,j,k],span);actual=[];checks=[];answers=[];ls=[]
    for ar in range(2):
     oo=tuple(map(int,out[2*idx+ar].split()));assert oo[:5]==(i,j,k,span,ar+2);a0=tuple(oo[5:14]);wanted=tuple(t for g0 in prec for t in g0);assert a0==wanted,(seed,idx,oo,prec);actual.append(tuple(oo[14:19]));answers.append(tuple(t-1 for t in oo[19:]));
    names=[tuple(base[f:h])for l,m,h0 in prec for f,h in [(l-1,m),(m,h0)]];tot=sum(map(len,names));blocks=[base[:prec[0][0]-1],base[prec[0][2]:prec[1][0]-1],base[prec[1][2]:prec[2][0]-1],base[prec[2][2]:]];third=sorted([i,j,k]).index(k);orig_third=(2*third,2*third+1);x=base[i-1];y=base[j];ge=[0,0];bu=[0,0];mx=[-1e90,-1e90];sign=[None,None]
    # If expanded spans equal the already present width-one fiber, the C++ caller skips its duplicate; checked separately above.
    if span==1 or tot!=6:
     for index in itertools.permutations(range(6)):
      for cut in range(7):
       for cut2 in range(cut,7):
        parts=(index[:cut],index[cut:cut2],index[cut2:]);
        if set(parts[third])==set(orig_third):continue
        aseq=tuple(itertools.chain.from_iterable(itertools.chain.from_iterable([(b),tuple(itertools.chain.from_iterable(names[k]for k in seg))] for b,seg in zip(blocks,parts))))+blocks[-1];assert len(aseq)==n
        v=judge(aseq,data)
        if v is None:continue
        pin=any(aa0==x and bb0==y for aa0,bb0 in zip(aseq,aseq[1:]));
        for ar in ([0,1]if pin else[1]):
         ge[ar]+=1
         if v[0]>data[2]:continue
         bu[ar]+=1;mx[ar]=max(mx[ar],v[3]);
         if answers[ar]==aseq:sign[ar]=v
    for ar in range(2):
     true=actual[ar];assert(ge[ar],bu[ar])==true[:2],(seed,i,j,k,span,ar,ge,bu,true,prec,names)
     assert bool(bu[ar])==bool(answers[ar]);q=None
     if answers[ar]:
      assert sign[ar]is not None and mx[ar]-sign[ar][3]<1e-12 and sign[ar][:3]==true[2:5];v=inst.judge(original_word(answers[ar]),True);assert v['legal'];q=float(v['score']);
     checks.append(dict(geometry=ge[ar],affordable=bu[ar],score=q,word=[x+1 for x in answers[ar]]));cnt[('pinned','free')[ar]+'_geometry']+=ge[ar];cnt[('pinned','free')[ar]+'_affordable']+=bu[ar]
    graph.append(dict(query=[i,j,k,span],places=prec,moving=tot,pinned=checks[0],free=checks[1]));cnt['queries']+=1;cnt['lifted_nontrivial']+=span!=1 and tot>6
    if len(examples)<3 and span>1 and tot>=10 and checks[1]['score']is not None and checks[1]['score']>float(root['score'])+0.1 and(checks[0]['score']is None or checks[1]['score']>checks[0]['score']+0.5):examples.append(dict(seed=seed,n=n,raw_sha=sha(raw),root=[t+1 for t in base],root_score=root['score'],evidence=graph[-1]))
   logs.append(dict(n=n,seed=seed,sha=sha(raw),root=[x+1 for x in base],query=graph));cnt['graphs']+=1;cnt['exact_budget_graphs']+=not root['budget_slack']
 with gzip.open(H/'lifted-oracle.jsonl.gz','wt',compresslevel=8)as out:
  for g in logs:out.write(json.dumps(g,separators=(',',':'))+'\n')
 ans={**dict(cnt),'examples':examples,'counting':'All actual 6-word assignments and 3-way cuts subject to a real third-site exchange; movable contiguous fragments have adaptive lengths at most six.'};(H/'lifted-oracle-summary.json').write_text(json.dumps(ans,indent=2)+'\n');print(dict(cnt))
if __name__=='__main__':main()
