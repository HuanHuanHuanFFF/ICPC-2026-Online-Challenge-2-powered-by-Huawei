from pathlib import Path
import hashlib,json,random,sys,os
root=Path(__file__).resolve().parent.parent;split=sys.argv[1];nums=int(sys.argv[2]) if len(sys.argv)>2 else 1
fam=list(('wide-dag','pinned-cross','fee-twist','risk-balance','mixed-tilt') if split not in ('reserveB','reserveC') else ('correlated-boundary','arched-corridor','island-price','unstructured'))
out=root/'inputs'/split;out.mkdir(exist_ok=True)
records=[]
for i,name in enumerate(fam):
 for arm in range(nums):
  key='CF2291A independent structural 2026-12-18 | %s | %s | %d'%(split,name,arm);seed=int.from_bytes(hashlib.sha256(key.encode()).digest()[:8],'little');R=random.Random(seed)
  n=R.randrange(302,501);a=list(range(1,n+1));R.shuffle(a);pos={x:t for t,x in enumerate(a,1)};m=R.randrange(8,22);grp=[R.randrange(m) for x in range(n+1)]
  taste=[[R.randrange(-20,33)for j in range(m)]for i in range(m)];L=R.randrange(1,180000);items=[];win=[]
  for x in range(1,n+1):
   i=pos[x];p=R.randrange(500,10001);o=R.randrange(50001)
   if name in ('fee-twist','mixed-tilt','island-price'):o=max(0,min(50000,(p*(3+(i//9)%11)//2)+R.randrange(-3800,3600)))
   items.append((R.randint(0,100),o,p,R.randint(1,10000)))
   if name in ('pinned-cross','correlated-boundary') and i%19 in (1,12):lo=hi=i
   elif name=='arched-corridor' and i%13 in (2,6,11):lo=max(1,i-R.randrange(5,22));hi=min(n,i+R.randrange(5,22))
   elif name in ('risk-balance','unstructured'):lo=R.randrange(1,i+1);hi=R.randrange(i,n+1)
   else:lo=max(1,i-R.randrange(n//13,n//2));hi=min(n,i+R.randrange(n//13,n//2))
   win.append((lo,hi))
  arcs=set()
  for k in range(1500 if name in ('mixed-tilt','wide-dag','arched-corridor') else 750):
   i,j=sorted(R.sample(range(n),2))
   if name in ('pinned-cross','island-price','correlated-boundary') and k%3 and j-i>n//5:continue
   arcs.add((a[i],a[j]))
  c=0;z=L
  for x in a:
   q,o,p,k=items[x-1];c+=z*p+o*k;z+=o
  B=min(10**15,c+(c//300 if arm%2 or name in ('risk-balance','unstructured') else 0))
  path=out/(name+'-'+str(arm)+'.in')
  with open(path,'w') as f:
   def wr(v):f.write(' '.join(map(str,v))+'\n')
   wr((n,L,B))
   for row in items:wr(row)
   for x in range(1,n+1):
    row=[]
    for y in range(1,n+1):
     g=R.randint(4,92)
     if name not in ('risk-balance','unstructured'):g+=taste[grp[x]][grp[y]]
     if name=='correlated-boundary' and (pos[x]//17-pos[y]//17)%4==1:g+=13
     row.append(min(100,max(0,g)))
    wr(row)
   for x in range(1,n+1):
    row=[]
    for y in range(1,n+1):
     risk=R.randrange(1001)
     if name in ('risk-balance','island-price')and(grp[x]-grp[y])%m<=2:risk=max(0,risk-374)
     row.append('%d.%03d'%(risk//1000,risk%1000))
    wr(row)
   wr((len(arcs),))
   for edge in sorted(arcs):wr(edge)
   for w in win:wr(w)
  records.append(dict(split=split,family=name,arm=arm,n=n,seed=seed,path=str(path.relative_to(root)),sha256=hashlib.sha256(path.read_bytes()).hexdigest(),feasible_hash=hashlib.sha256((' '.join(map(str,a))).encode()).hexdigest(),witness_cost=c,B=B))
(out/'manifest.json').write_text(json.dumps(records,indent=2)+'\n')
print(len(records),split)
