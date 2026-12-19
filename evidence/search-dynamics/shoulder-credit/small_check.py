#!/usr/bin/env python3
"""Independent original-input whole-word oracle for the requested 4- and 6-slot neighborhoods."""
from pathlib import Path
import hashlib,random,itertools,collections,gzip,subprocess,sys,math,json,tempfile,argparse
H=Path(__file__).resolve().parent;validate=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(validate));from checker import Instance
sha=lambda s:hashlib.sha256(s).hexdigest()
def make(n,seed):
 r=random.Random(seed);root=list(range(n));r.shuffle(root);ix={x:i for i,x in enumerate(root)};L=r.randrange(1,1000);J=[(r.randrange(50),r.choice([0,r.randrange(1,80)]),r.randrange(1,140),r.randrange(1,100))for _ in root];S=[[r.randrange(0,101)for _ in root]for _ in root];R=[[r.randrange(0,1001)for _ in root]for _ in root];W=[]
 for x in range(n):
  i=ix[x];W.append((0,n-1)if seed%3!=0 or r.random()<.45 else (r.randrange(i+1),r.randrange(i,n)))
 D=[(x,y)for x in root for y in root if ix[x]<ix[y] and r.random()<(0.04 if seed%3 else .15)];c=0;o=L
 for x in root:_,v,p,q=J[x];c+=p*o+v*q;o+=v
 B=c+r.choice([0,1,70,c//50,c]);rows=[(n,L,B),*J,*S,*[tuple(f'{e/1000:.3f}'for e in row)for row in R],(len(D),),*((x+1,y+1)for x,y in D),*((l+1,h+1)for l,h in W)];raw=('\n'.join(' '.join(map(str,row))for row in rows)+'\n').encode();return raw,tuple(root),(n,L,B,J,S,R,W,D)
def judge(q,data):
 n,L,B,J,S,R,W,D=data;idx={x:i for i,x in enumerate(q)}
 if any(not(l<=idx[x]<=h)for x,(l,h)in enumerate(W))or any(idx[x]>=idx[y]for x,y in D):return None
 c=0;o=L;g=sum(j[0]for j in J)*1000;e=0
 for x in q:_,v,p,z=J[x];c+=p*o+v*z;o+=v
 for x,y in zip(q,q[1:]):g+=1000*S[x][y];e+=R[x][y]
 return c,g,e,math.log(max(1,g))-c/B-.000002*e

def original_word(q):return (' '.join(str(x+1)for x in q)+'\n').encode()
def check(raw,base,data,triplets,bin,td):
 n,L,B,J,S,R,W,D=data;bbb=original_word(base);(td/'root').write_bytes(bbb);(td/'q').write_text(''.join('%d %d %d\n'%k for k in triplets));sp=subprocess.run([str(bin),str(td/'root'),str(td/'q')],input=raw,capture_output=True);assert sp.returncode==0,(sp.returncode,sp.stderr[-700:]);answers=sp.stdout.splitlines();assert len(answers)==len(triplets);inst=Instance.read(__import__('io').BytesIO(raw));rootval=inst.judge(bbb,True);assert rootval['legal'];rows=[]
 for (i,j,k),line in zip(triplets,answers):
  cols=list(map(int,line.split()));assert cols[:3]==[i,j,k];keys=sorted([i-1,j-1]+([k-1]if k else []));slots=[a+b for a in keys for b in (0,1)];jobs=[base[s]for s in slots];x=base[i-1];y=base[j];go=ok=0;mx=-1e100;best=None;answerword=tuple(int(s)-1 for s in cols[8:]);answer_tuple=None
  for perm in itertools.permutations(jobs):
   if not any(perm[u]==x and perm[u+1]==y for u in range(0,len(jobs),2)):continue
   if k:
    at=2*keys.index(k-1)
    if set(perm[at:at+2])==set(jobs[at:at+2]):continue
   q=list(base)
   for z,h in zip(slots,perm):q[z]=h
   t=judge(q,data)
   if t is None:continue
   go+=1
   if t[0]>B:continue
   ok+=1
   if t[3]>mx:best=tuple(q);mx=t[3]
   if tuple(q)==answerword:answer_tuple=t
  assert(go,ok)==tuple(cols[3:5]),(i,j,k,(go,ok),cols,data);assert(bool(ok)==bool(answerword));item={'i':i,'j':j,'k':k,'geometry':go,'budgeted':ok}
  if ok:
   assert answer_tuple is not None and max(0,mx-answer_tuple[3])<1e-12 and tuple(cols[5:8])==answer_tuple[:3],(i,j,k,cols,answer_tuple,mx,best)
   verified=inst.judge(original_word(answerword),True);assert verified['legal'] and (verified['C'],verified['G_milli']+verified['Q_milli'],verified['R_milli'])==tuple(cols[5:8]);item.update(score=float(verified['score']),C=verified['C'],word=list(answerword))
  rows.append(item)
 return rows,rootval

def main():
 p=argparse.ArgumentParser();p.add_argument('bin',type=Path);p.add_argument('--cases',type=int,default=240);a=p.parse_args();summary=collections.Counter();witness=False;logs=[]
 with tempfile.TemporaryDirectory()as d:
  td=Path(d)
  for g in range(a.cases):
   n=8+g%6;sd=4278991+g*883;raw,base,data=make(n,sd);r=random.Random(sd^991);choices=[(i,j,k)for i in range(1,n)for j in range(1,n)for k in range(1,n)if min(abs(i-j),abs(j-k),abs(i-k))>=3];r.shuffle(choices);chosen=choices[:11];two=list(dict.fromkeys((i,j,0)for i,j,k in chosen));results,rv=check(raw,base,data,two+chosen,a.bin.resolve(),td);summary['graphs']+=1;summary['exact_budget_graphs']+=rv['budget_slack']==0;summary['queries']+=len(results);logs.append(dict(seed=sd,n=n,input_sha256=sha(raw),root=list(base),root_score=rv['score'],checks=results));index={}
   for o in results:
    typ='six'if o['k']else'four';summary[typ+'_valid_words']+=o['budgeted'];summary[typ+'_geometry_words']+=o['geometry'];summary[typ+'_nonempty']+=o['budgeted']>0
    if not o['k']:index[o['i'],o['j']]=o
    else:
     short=index[o['i'],o['j']];strict=o.get('score',-1)>max(float(rv['score']),short.get('score',-1))+1.e-7
     summary['six_over_pair_and_root']+=strict;summary['six_affordable_when_four_infeasible']+=bool(o['budgeted'] and not short['budgeted']);
     if not witness and strict and not short['budgeted'] and rv['budget_slack']==0:
      (H/'tight-witness.in').write_bytes(raw);(H/'tight-witness.json').write_text(json.dumps(dict(seed=sd,root=list(x+1 for x in base),root_checked=rv,four=short,six={**o,'word':[x+1 for x in o['word']]},convention='All jobs and slots 1-based in this witness.'),indent=2)+'\n');witness=True
 with gzip.open(H/'small-checks.jsonl.gz','wt',compresslevel=8)as f:
  for row in logs:f.write(json.dumps(row,separators=(',',':'))+'\n')
 res=dict(witness_saved=witness,scope='Synthetic original-input six-slot exact checks only, no score generalization.',**dict(summary));(H/'small-summary.json').write_text(json.dumps(res,indent=2)+'\n');print(res)
if __name__=='__main__':main()
