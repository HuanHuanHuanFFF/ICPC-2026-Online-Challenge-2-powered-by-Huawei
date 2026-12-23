#!/usr/bin/env python3
"""Independent enumeration of every original-input insert (fragment length 1..12) for nominated in/out seams."""
import argparse,pathlib,io,json,random,tempfile,subprocess,collections,gzip
from small_check import make,judge,Instance,original_word,sha,H

def main():
 p=argparse.ArgumentParser();p.add_argument('binary',type=pathlib.Path);p.add_argument('--cases',type=int,default=180);a=p.parse_args();tot=collections.Counter();logs=[]
 with tempfile.TemporaryDirectory()as tmp:
  td=pathlib.Path(tmp)
  for g in range(a.cases):
   n=5+g%26;seed=449281+1531*g;raw,base,model=make(n,seed);r=random.Random(seed^781);allp=list(range(n+1));ports=[(),(0,),(n,),tuple(r.sample(allp,max(1,n//7))),tuple(r.sample(allp,max(2,n//3))),tuple(allp)];root=original_word(base);(td/'root').write_bytes(root);(td/'ports').write_text(''.join(' '.join(map(str,(len(v),*v)))+'\n'for v in ports));p=subprocess.run([str(a.binary.resolve()),str(td/'root'),str(td/'ports')],input=raw,capture_output=True);assert p.returncode==0,(g,p.returncode,p.stderr,p.stdout[-300:]);rows=p.stdout.splitlines();assert len(rows)==len(ports);inst=Instance.read(io.BytesIO(raw));verified=inst.judge(root,True);assert verified['legal'];states=[]
   # Compute actual permutations even when the same word has two distinct legal descriptions. The C++ counters count descriptions.
   for s in range(n):
    for f in range(1,min(12,n-s)+1):
     end=s+f
     for k in range(n+1):
      if s<=k<=end:continue
      w=(base[:k]+base[s:end]+base[k:s]+base[end:])if k<s else(base[:s]+base[end:k]+base[s:end]+base[k:]);states.append((s,end,k,w,judge(w,model)))
   audit=[]
   for vv,line in zip(ports,rows):
    watch=set(vv);report=tuple(map(int,line.split()));aa=bb=cc=0;best=-1e90;ret=tuple(x-1 for x in report[7:]);value=None
    for s,end,k,w,val in states:
     if not(k in watch or s in watch or end in watch):continue
     aa+=1
     if val is None:continue
     bb+=1
     if val[0]>model[2]:continue
     cc+=1;best=max(best,val[3]);
     if w==ret:value=val
    assert(aa,bb,cc,int(cc>0))==report[:4],(g,vv,(aa,bb,cc),report[:4]);
    if cc:
     assert value is not None and best-value[3]<1e-12 and value[:3]==report[4:7];verify=inst.judge(original_word(ret),True);assert verify['legal']
    audit.append(dict(ports=vv,tried=aa,geometry=bb,affordable=cc,selection=list(report[4:7]),word=[i+1 for i in ret]));tot['moves_tested']+=aa;tot['geometric']+=bb;tot['affordable']+=cc;tot['queries']+=1
   logs.append(dict(seed=seed,n=n,sha=sha(raw),root=[x+1 for x in base],checks=audit));tot['graphs']+=1;tot['exact_budget_graphs']+=not verified['budget_slack']
 with gzip.open(H/'repay-oracle.jsonl.gz','wt',compresslevel=8)as f:
  for r in logs:f.write(json.dumps(r,separators=(',',':'))+'\n')
 (H/'repay-oracle-summary.json').write_text(json.dumps(dict(tot),indent=2)+'\n');print(dict(tot))
if __name__=='__main__':main()
