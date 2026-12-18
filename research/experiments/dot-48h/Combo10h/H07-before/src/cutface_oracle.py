from pathlib import Path
import random,subprocess,itertools as P,json

r=Path('evidence/cutface-proof');r.mkdir();R=random.Random(91780354342)
def word(z):return ' '.join(map(str,z))
records=[]
for trial in range(267):
 n=R.randint(5,11);J=list(range(1,n+1));A=J[:];R.shuffle(A);k=R.randint(1,n-3);x,y=A[k:k+2]
 pos={z:i+1 for i,z in enumerate(A)}
 O={a:R.randrange(0,50001)for a in J};C={a:R.randrange(1,10001)for a in J};L=10
 arcs=[(a,b)for a in J for b in J if pos[a]<pos[b]and R.random()<.12]
 an={z:set()for z in J}
 for u in A:
  for a,b in arcs:
   if b==u:an[u]|={a}|an[a]
 wi=[(R.randint(1,pos[z]),R.randint(pos[z],n))if trial%3 else(1,n)for z in J]
 S=[(n,L,10**15)]+[(1,O[z],C[z],1)for z in J]+[[40]*n]*n+[[0]*n]*n+[(len(arcs),)]+arcs+wi
 raw='\n'.join(map(word,S))+'\n'
 run=subprocess.run(['bin/cutface-scope'],input=raw+word(A)+f'\n{k} {x} {y} 0\n',capture_output=True,text=True,check=True,timeout=4)
 it=iter(run.stdout.splitlines());q=list(map(int,next(it).split()));assert len(q)==4*n,run.stdout
 lo={z:q[4*(z-1)]for z in J};hi={z:q[4*(z-1)+1]for z in J}
 req={z for z in J if q[4*(z-1)+2]};ban={z for z in J if q[4*(z-1)+3]}
 cnt,exact,gap=map(int,next(it).split());
 def fee(S):
   rank={z:0 if z in S else 1 if z==x else 2 if z==y else 3 for z in J}
   a=sum(L*C[z]+O[z]for z in J)
   for u,v in P.combinations(J,2):
    c,d=O[u]*C[v],O[v]*C[u]
    if rank[u]<rank[v] or u in an[v] or hi[u]<lo[v]:a+=c
    elif rank[u]>rank[v] or v in an[u] or hi[v]<lo[u]:a+=d
    else:a+=min(c,d)
   return a
 def valid(s):return req<=s and not(s&ban)and all(an[z]<=s for z in s)
 choices=[set(S)for S in P.combinations((v for v in J if v not in (x,y)),k)if valid(set(S))];assert choices
 value=min(map(fee,choices));read=[]
 for _ in range(cnt):
  c,b=next(it).split();s={v for v in J if b[v-1]=='1'}
  assert valid(s)and len(s)==k and fee(s)==int(c)
  if exact:assert int(c)==value,(trial,c,value,run.stdout)
  read.append(int(c))
 assert cnt>0,(trial,x,y,k,run.stdout)
 records.append(dict(n=n,k=k,scopes=len(choices),reported_exact=bool(exact),gap=bool(gap),best_incident=int(min(read)-value)))
summary={'domains':len(records),'cert_exact':sum(x['reported_exact']for x in records),'gaps':sum(x['gap']for x in records),
 'fallback_reached_opt':sum(not x['reported_exact']and not x['best_incident']for x in records),'max_diff_relaxed':max(x['best_incident']for x in records),'records':records}
(r/'summary.json').write_text(json.dumps(summary,indent=2)+'\n');del summary['records'];print(json.dumps(summary,indent=2))
