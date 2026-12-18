import itertools, json, random, subprocess, sys
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance

R=random.Random(70573882544)
P=Path(sys.argv[1]if len(sys.argv)>1 else 'evidence/causeway-proof');P.mkdir()
def word(x):return ' '.join(map(str,x))
def fixture(path,root,Q,O,W,T,S,E,arcs,windows,B,L):
 rows=[(len(root),L,B)]+list(zip(Q,O,W,T))+S+E+[(len(arcs),)]+arcs+windows
 raw='\n'.join(map(word,rows))+'\n';path.write_text(raw);return raw

summary=[];chosen=0
for trial in range(140):
 n=R.randrange(4,9);J=list(range(1,n+1));A=J[:];R.shuffle(A);pos={a:i+1 for i,a in enumerate(A)}
 arcs=[(x,y)for x in J for y in J if pos[x]<pos[y] and R.random()<.18]
 anc={x:{y for y,z in arcs if z==x}for x in J}
 for x in A:
  for y in list(anc[x]):anc[x]|=anc[y]
 win=[(R.randint(1,pos[x]),R.randint(pos[x],n))for x in J]
 O=[0]+[R.randrange(50001)for x in J];W=[0]+[R.randrange(1,10001)for x in J];T=[R.randrange(1,10001)for x in J];Q=[R.randrange(101)for x in J]
 S=[[str(R.randrange(100001)/1000)for y in J]for x in J];E=[[str(R.randrange(1001)/1000)for y in J]for x in J];B=10**15;L=200100-trial
 f=P/'tmp.in';raw=fixture(f,A,Q,O[1:],W[1:],T,S,E,arcs,win,B,L);K=Instance(f)
 def shape_ok(a):
  return all(win[x-1][0]<=i<=win[x-1][1]for i,x in enumerate(a,1)) and all(a.index(x)<a.index(y)for x,y in arcs)
 words=[a for a in itertools.permutations(J)if shape_ok(a)]
 assert tuple(A)in words
 k=R.randrange(1,n-2+1)
 if k+2>=n:k=n-3
 x,y=R.choice(words)[k:k+2]if trial%3 else R.sample(J,2)
 known={frozenset(u[:k])for u in words if u[k:k+2]==(x,y)}
 psets=list(itertools.combinations([z for z in J if z not in (x,y)],k))
 out=subprocess.run(['bin/causeway-scope'],capture_output=True,text=True,check=True,timeout=5,input=raw+word(A)+f'\n{k} {x} {y} 0\n{len(psets)}\n'+'\n'.join(map(word,psets))+'\n')
 if out.stdout.strip()=='NO':
  assert not known,(trial,k,x,y,known)
  continue
 d=iter(out.stdout.splitlines());h=list(map(int,next(d).split()));low={z:h[4*(z-1)]for z in J};high={z:h[4*(z-1)+1]for z in J}
 req={z for z in J if h[4*(z-1)+2]};ban={z for z in J if h[4*(z-1)+3]}
 pool=[z for z in J if z not in (x,y)]
 C=sum(L*W[z]+T[z-1]*O[z]for z in J)
 def bit(a):return frozenset(z for z in J if a[z-1]=='1')
 def exactlower(a):
  zone={z:0 if z in a else 1 if z==x else 2 if z==y else 3 for z in J}
  c=C
  for u,v in itertools.combinations(J,2):
   f=O[u]*W[v];g=O[v]*W[u]
   if zone[u]<zone[v] or u in anc[v] or high[u]<low[v]:c+=f
   elif zone[u]>zone[v] or v in anc[u] or high[v]<low[u]:c+=g
   else:c+=min(f,g)
  return c
 def permitted(a):return req<=a and not (a&ban) and all(anc[z]<=a for z in a)
 allv=[frozenset(y for y,flag in zip(pool,m)if flag)for m in itertools.product((0,1),repeat=len(pool))]
 possible=[a for a in allv if permitted(a)]
 assert possible and known<=set(possible)
 for _ in range(3):
  lam,z,count,a=next(d).split();lam,z,count=int(lam),int(z),int(count);a=bit(a)
  oracle=min(exactlower(w)+lam*(len(w)-k)for w in possible)
  assert a in possible and len(a)-len(req)==count and z==oracle==exactlower(a)+lam*(len(a)-k),(trial,k,x,y,a,oracle,z)
 for b in psets:
  a=frozenset(b);u=list(map(int,next(d).split()));fee,soft=u[:2];p=2
  if a in possible:assert fee==soft==exactlower(a),(trial,a,fee,exactlower(a))
  truth=a in known
  for m in range(4):
   ok=u[p];p+=1
   assert bool(ok)==truth,(trial,x,y,a,truth,m,u)
   if ok:
    z=u[p:p+n];p+=n;s=K.judge(word(z).encode())
    assert s['valid'] and z[k:k+2]==[x,y] and frozenset(z[:k])==a and fee<=s['cost']
    chosen+=1
  assert p==len(u)
 nc=int(next(d));summary.append({'n':n,'physical':len(words),'prefixes':len(known),'sets':len(possible),'shortlist':nc})
 for _ in range(nc):
  a=bit(next(d));assert len(a)==k and permitted(a)
  for m in range(4):
   u=list(map(int,next(d).split()));ok=u[0];assert bool(ok)==(a in known)
   if ok:assert K.judge(word(u[1:]).encode())['valid']

n=43;I=list(range(1,n+1));A=I[:];target=I[:8]+I[21:32]+I[8:21]+I[32:];G=set(zip(target,target[1:]));C=n*100+n*(n+1)//2
f=P/'partition-blind.in';raw=fixture(f,A,[1]*n,[1]*n,[1]*n,[1]*n,[[100 if (x,y)in G else 40 for y in I]for x in I],[[0]*n for x in I],[],[(1,1)]+[(2,n-1)]*(n-2)+[(n,n)],C,100)
K=Instance(f);A0=K.judge(word(A).encode());T=K.judge(word(target).encode());models={}
for mode in (0,1,3):
 v=subprocess.run(['bin/causeway-auto'],input=raw+word(A)+f'\n{mode} 210 41 8\n',capture_output=True,text=True,check=True,timeout=10)
 z=K.judge(v.stdout.encode())if v.stdout else None
 if z:assert z['valid']==True
 models[mode]={'result':z,'trace':v.stderr.strip()}
result={'attempted':140,'cut_scopes':len(summary),'mincut_checks':len(summary)*3,'checked_materializations':chosen,
 'scopes':summary,'large_blind':{'original':A0,'target':T,'attempts':models}}
P.joinpath('results.json').write_text(json.dumps(result,indent=2)+'\n')
del result['scopes'];print(json.dumps(result,indent=2))
