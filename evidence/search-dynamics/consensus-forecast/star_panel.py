from pathlib import Path
import itertools,csv,gzip,subprocess,sys,hashlib,json
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';L=V/'runs/native-gale-dev';B=Path(sys.argv[1]).resolve();I=Path(sys.argv[2]);out=H/'raw/star-mask.tsv.gz'
with gzip.open(out,'wt') as f:
 cols=['graph','p1','p2','test','k','start','word','novel','newarc','consensus_mask_bits','min_released','first_only','last_only']
 w=csv.DictWriter(f,fieldnames=cols,delimiter='\t');w.writeheader()
 for g in json.loads((V/'dev-manifest.json').read_text())['cases']:
  name=g['id'];case=I/(name+'.in');assert hashlib.sha256(case.read_bytes()).hexdigest()==g['sha256']
  F={x:L/name/f'b0-{x}.out' for x in ('native','seedA','seedB')};M={x:list(map(int,y.read_bytes().split()))for x,y in F.items()}
  for test in F:
   X,Y=sorted(set(F)-{test});C=M[test];A=M[X];D=M[Y]
   qr=[];rows=[]
   for k in (2,3,5):
    both={tuple(Q[j:j+k]) for Q in [A,D] for j in range(len(Q)-k+1)};arc={tuple(Q[j:j+2]) for Q in [A,D] for j in range(len(Q)-1)}
    for s in range(len(C)-k+1):
     word=C[s:s+k];qr.append(f'{s} {k} '+' '.join(map(str,word)))
     rows.append((k,s,','.join(map(str,word)),int(tuple(word) not in both),int(any(e not in arc for e in zip(word,word[1:])))))
   p=subprocess.run([str(B),str(case),str(F[X]),str(F[Y])],input='\n'.join(qr),text=True,capture_output=True,check=True)
   for (k,s,word,novel,na),r in zip(rows,p.stdout.splitlines(),strict=True):
    f2,best=map(int,r.split());w.writerow(dict(graph=name,p1=X,p2=Y,test=test,k=k,start=s,word=word,novel=novel,newarc=na,consensus_mask_bits=f2,min_released=best,first_only=f2>>1&1,last_only=f2>>(1<<(k-1))&1))
