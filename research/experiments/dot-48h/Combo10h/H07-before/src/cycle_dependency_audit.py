"""Quotient exact A/T binary position cycles by mutual precedent implications (owned endpoints)."""
from pathlib import Path
from collections import defaultdict
from statistics import median
import json,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
out=Path('evidence/cycle-dependency-audit');out.mkdir(exist_ok=True)
root=Path('batches/owned-teachers-resumed');paths=json.loads(Path('bench_evidence/freeze2.json').read_text());ordinal={x['file']:i for i,x in enumerate(paths)}
refs={}
for x in map(json.loads,(root/'runs.jsonl').read_text().splitlines()):
 name=x['input']['file']
 if x['own_teacher_delta']>1e-10 and (name not in refs or x['teacher_score']>refs[name]['teacher_score']):refs[name]=x
def blend(terms,key,val,pos):
 if val:
    v=terms.setdefault(tuple(sorted(key)),[0,0,0])
    v[pos]+=val
def width(ranges,n):
 d=[0]*(n+2)
 for l,r in ranges:d[l]+=1;d[r+1]-=1
 g=best=0
 for x in d:g+=x;best=max(g,best)
 return best
def high_bag(m,pairs):
 ne=[0]*m
 for a,b in pairs:ne[a]|=1<<b;ne[b]|=1<<a
 live=(1<<m)-1;b=0
 def bits(x):
   while x:
      y=x&-x;yield y.bit_length()-1;x-=y
 for k in range(m):
   def rank(u):
      a=ne[u];d=a.bit_count()
      return (sum((a&~ne[v]).bit_count()-1 for v in bits(a)) if d<=80 else d*d,d)
   u=min(bits(live),key=rank);edge=ne[u];b=max(b,edge.bit_count())
   for v in bits(edge):ne[v]=(ne[v]|edge)&~((1<<v)|(1<<u))
   live&=~(1<<u)
 return b
rows=[]
for name,x in sorted(refs.items()):
 i=ordinal[name];f=Instance(Path('bench_evidence/frozen2')/name);n=f.n
 A=[int(z)-1 for z in (root/f'{i}.root').read_bytes().split()];T=[int(z)-1 for z in (root/f'{i}-{x["teacher_limit"]}.teacher').read_bytes().split()]
 a={x:i for i,x in enumerate(A)};b={x:i for i,x in enumerate(T)}
 own=[-1]*n;curr=[];seen=set()
 for i in range(n):
   if i in seen:continue
   cyc=[];j=i
   while j not in seen:seen.add(j);cyc.append(j);j=b[A[j]]
   assert j==i
   if len(cyc)<2:continue
   for j in cyc:own[A[j]]=len(curr)
   curr.append(cyc)
 m=len(curr);parent=[1<<i for i in range(m)];hard=set();energy={}
 for u,v in f.edges:
    g,h=own[u],own[v]
    assert a[u]<a[v]and b[u]<b[v]
    if g<0 or h<0 or g==h:continue
    if b[u]>a[v]:hard.add((g,h));parent[g]|=1<<h
    if a[u]>b[v]:hard.add((h,g));parent[h]|=1<<g
 for k in range(m):
   for j in range(m):
      if parent[j]>>k&1:parent[j]|=parent[k]
 cl=[-1]*m;groups=[]
 for u in range(m):
   if cl[u]>=0:continue
   group=[v for v in range(m)if parent[u]>>v&1 and parent[v]>>u&1]
   for v in group:assert cl[v]<0;cl[v]=len(groups)
   groups.append(group)
 for i,u in enumerate(A):
    for v in A[i+1:]:
       g,h=own[u],own[v]
       if g<0 or h<0 or g==h:continue
       before=1+int(b[u]<b[v])-int(b[u]<a[v])-int(a[u]<b[v])
       if before:
          O=f.items[u][1];P=f.items[u][2];Y=f.items[v][1];Q=f.items[v][2]
          blend(energy,(g,h),before*(O*Q-Y*P),0)
 for t in range(n-1):
    x,y=A[t],A[t+1];u,v=T[t],T[t+1]
    g,h=own[x],own[y]
    if g<0 or h<0 or g==h:continue
    for i,w in enumerate((f.S,f.R),1):
       e=w[u*n+v]+w[x*n+y]-w[u*n+y]-w[x*n+v]
       blend(energy,(g,h),e,i)
 pair={}
 for (u,v),z in energy.items():
    a0,b0=cl[u],cl[v]
    if a0==b0:continue
    for i,c in enumerate(z):blend(pair,(a0,b0),c,i)
 G={j for j,v in pair.items() if any(v)}
 E=G|{tuple(sorted((cl[u],cl[v])))for u,v in hard if cl[u]!=cl[v]}
 quotient=[(min(x for j in g for x in curr[j]),max(x for j in g for x in curr[j]))for g in groups]
 k=len(groups);untouched=mid=0
 for u,v in hard:
    if cl[u]==cl[v]:mid+=1
    else:untouched+=1
 rows.append(dict(name=name,n=n,cycles=m,biggest=max(map(len,curr)),width=width([(min(c),max(c))for c in curr],n),implies=len(hard),
                  quotients=k,collapsed=m-k,scope_width=width(quotient,n),within=mid,cross=untouched,energy_edges=len(G),
                  fee_edges=sum(bool(v[0])for v in pair.values()),goal_edges=sum(bool(v[1]or v[2])for v in pair.values()),
                  total_edges=len(E),fill_width=high_bag(k,E)))
l=('cycles','biggest','width','implies','quotients','collapsed','scope_width','fee_edges','goal_edges','total_edges','fill_width')
summ=dict(n=len(rows),median={x:median(a[x]for a in rows)for x in l},max={x:max(a[x]for a in rows)for x in l},fits_ignored_sparsity=sum(a['width']<=11 for a in rows),
          fits_after_implications=sum(a['scope_width']<=11 for a in rows),fits_after_fill=sum(a['fill_width']<=11 for a in rows),examples=rows)
(out/'summary.json').write_text(json.dumps(summ,indent=2)+'\n');print(json.dumps({k:v for k,v in summ.items()if k!='examples'}))
