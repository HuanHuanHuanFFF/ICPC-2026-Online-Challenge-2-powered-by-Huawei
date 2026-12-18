import itertools as J,json,math,random,subprocess,sys
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance

p=Path('evidence/pin-calendar-proof');p.mkdir()
R=random.Random(429019222821)
def word(a):return ' '.join(map(str,a))

nrows=[];wrows=[];live=0;under=[]
for trial in range(230):
 n=R.randint(4,8);I=list(range(1,n+1));a=I[:];R.shuffle(a);prior={x:j+1 for j,x in enumerate(a)}
 C0=100;B=10**13
 O={x:R.randrange(50001)for x in I};P={x:R.randrange(1,10001)for x in I};Q={x:R.randint(0,100)for x in I}
 S={(x,y):R.randrange(101)for x in I for y in I};E={(x,y):R.randrange(1001)for x in I for y in I}
 arcs=[(x,y)for x in I for y in I if prior[x]<prior[y]and R.random()<.20]
 win={x:(R.randint(1,prior[x]),R.randint(prior[x],n))for x in I}
 raw='\n'.join(map(word,[(n,C0,B)]+[(Q[x],O[x],P[x],1)for x in I]+[[S[x,y]for y in I]for x in I]+
    [[E[x,y]/1000 for y in I]for x in I]+[(len(arcs),)]+arcs+[win[x]for x in I]))+'\n'
 f=p/'last.in';f.write_text(raw);K=Instance(f)
 valid=[]
 for z in J.permutations(I):
  pos={x:j+1 for j,x in enumerate(z)}
  if all(win[x][0]<=pos[x]<=win[x][1]for x in I)and all(pos[x]<pos[y]for x,y in arcs):valid.append(z)
 assert tuple(a)in valid
 def call(name,data):return subprocess.run(['bin/'+name],input=raw+word(a)+'\n'+data,capture_output=True,text=True,check=True,timeout=10).stdout.splitlines()
 for k in range(2):
  pivot=R.choice(valid);count=R.randint(0,min(n,5));places=R.sample(I,count)
  selected=[(t,pivot[t-1])for t in places]if k==0 else list(zip(places,R.sample(I,count)))
  if k and trial%9==0:selected+=[(R.choice(I),R.choice(I))]
  expected=any(all(z[t-1]==x for t,x in selected)for z in valid)
  v=call('pincalendar-scope',str(len(selected))+'\n'+'\n'.join(word(z)for z in selected)+'\n')
  got=False
  if v!=['NO']:
   assert len(v)==4,v
   for row in v:
    u=list(map(int,row.split()));ok=bool(u[0]);assert ok==expected,(trial,a,arcs,win,selected,expected,row)
    if ok:assert tuple(u[1:])in valid and all(u[t]==x for t,x in selected)
   got=bool(int(v[0].split()[0]));live+=4*int(got)
  assert got==expected,(trial,a,arcs,win,selected,expected,v)
  nrows.append({'trial':trial,'locks':len(selected),'feasible':expected,'n':n})
 k=R.randint(1,n-3);pivot=R.choice(valid);x,y=pivot[k:k+2]
 opts=[z for z in valid if z[k:k+2]==(x,y)];assert opts
 m=sorted({tuple(sorted(z[:k]))for z in opts});
 z=call('causewaybound-scope',f'{k} {x} {y} {len(m)}\n'+'\n'.join(map(word,m))+'\n');assert z!=['NO'],(trial,k,x,y,win,arcs)
 h,*ind=map(float,z);assert len(ind)==len(m)
 qs={};best=-1e60
 for q in opts:
  z=K.judge(word(q).encode());assert z['valid']
  v=math.log(max(1,z['quality_milli']))-z['cost']/z['budget']-z['risk_milli']/500000.
  j=tuple(sorted(q[:k]));qs[j]=max(qs.get(j,-1e60),v);best=max(best,v)
 assert h>=best-1e-9,(trial,h,best)
 for w,g in zip(m,ind):assert g>=qs[w]-1e-9,(trial,w,g,qs[w])
 wrows.append({'trial':trial,'n':n,'group_count':len(m),'fixed_checked':len(qs),'min_slack':min(g-qs[w]for w,g in zip(m,ind)), 'actual':best,'upper':h})

report={'pin_cases':len(nrows),'pin_output_feasible':sum(d['feasible']for d in nrows),'decoded_valid_words':live,
 'true_bounds_general':len(wrows),'true_bounds_fixed':sum(d['fixed_checked']for d in wrows),
 'whole_min_margin':min(d['upper']-d['actual']for d in wrows),'scopes':nrows,'bounds':wrows}
(p/'results.json').write_text(json.dumps(report,indent=2)+'\n');del report['scopes'];del report['bounds'];print(json.dumps(report,indent=2))
