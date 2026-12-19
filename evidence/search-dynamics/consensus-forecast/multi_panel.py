from pathlib import Path
import numpy as np,sys,json,hashlib,gzip,csv,subprocess,random
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';T=V/'runs/native-gale-dev';E=Path(sys.argv[1]).resolve();I=Path(sys.argv[2]);O=H/'raw-multi';O.mkdir(exist_ok=True)
rng=random.Random(53589143);rows=[];skip=0
for g in json.loads((V/'dev-manifest.json').read_text())['cases']:
 name=g['id'];ip=I/(name+'.in');assert hashlib.sha256(ip.read_bytes()).hexdigest()==g['sha256']
 F={x:T/name/f'b0-{x}.out' for x in ['native','seedA','seedB']};Y={x:list(map(int,p.read_bytes().split()))for x,p in F.items()}
 for test in Y:
  p1,p2=sorted(set(Y)-{test});A,C=Y[p1],Y[test];n=len(C);qr=[];meta=[];old=set(zip(A,A[1:]))|set(zip(Y[p2],Y[p2][1:]))
  for k in [2,4,8]:
   bins=[[j for j in range((h*n)//k,((h+1)*n)//k-1) if (C[j],C[j+1]) not in old] for h in range(k)]
   if any(not b for b in bins):skip+=32;continue
   for t in range(32):
    ix=[rng.choice(b) for b in bins];target=[C[j:j+2] for j in ix];parent=[A[j:j+2] for j in ix]
    for rule,w in [('third-new',target),('parent-control',parent)]:
     qr.append(str(k)+' '+' '.join('2 '+' '.join(map(str,word))for word in w));meta.append((k,t,rule,','.join(map(str,ix)),';'.join(','.join(map(str,word)) for word in w)))
  r=subprocess.run([E,ip,F[p1],F[p2]],input='\n'.join(qr),text=True,capture_output=True,check=True)
  for (k,t,rule,slots,w),ln in zip(meta,r.stdout.splitlines(),strict=True):
   cost,edges,height,mx,total,dates=map(int,ln.split());assert 0<=mx<=cost and (rule!='parent-control' or cost==0)
   rows.append(dict(graph=name,p1=p1,p2=p2,test=test,k=k,rep=t,rule=rule,physical_slots=slots,words=w,external_recruitment=cost,conflict_comparisons=edges,max_conflict_chain=height,max_individual=mx,sum_individual=total,canonical_word_fits_raw_dates=dates))
with gzip.open(O/'template-panel.tsv.gz','wt')as f:
 w=csv.DictWriter(f,delimiter='\t',fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
print(json.dumps({'queries':len(rows),'skip':skip,'source_sha':hashlib.sha256((H/'multiword.cpp').read_bytes()).hexdigest()}))
