from pathlib import Path
import random,subprocess,time
def generate(i,s,arcs,half,freeze):
 rng=random.Random(s)
 lines=Path(f'../../bench{i}-chains.in').read_text().splitlines()
 n,l,b=map(int,lines[0].split()); head=1+3*n
 tasks=[tuple(map(int,r.split()[1:])) for r in lines[1:n+1]]
 old=int(lines[head])
 edges=[tuple(map(int,r.split())) for r in lines[head+1:head+1+old]]
 step=dict(edges)
 front=sorted(set(range(1,n+1))-set(step.values()))
 route=[]
 while front:
  x=front.pop(rng.randrange(len(front)));route.append(x)
  if x in step:front.append(step[x])
 total=0
 for x in route:
  o,p,q=tasks[x-1]; total+=l*p+o*q; l+=o
 assert total<=b
 while len(edges)<old+arcs:
  j=rng.randrange(1,n);u=rng.randrange(max(0,j-65),j)
  a=(route[u],route[j])
  if a not in edges:edges.append(a)
 win=['1 '+str(n)]*n
 for t,x in enumerate(route,1):
  if freeze and t%freeze==0:win[x-1]=f'{t} {t}'
  elif half and rng.random()<.45:win[x-1]=f'{max(1,t-half)} {min(n,t+half)}'
 src=Path(f'near-{s}.in')
 src.write_text('\n'.join(lines[:head]+[str(len(edges))]+[f'{x} {y}'for x,y in edges]+win)+'\n')
 return src
def test(src,exe):
 out=Path(f'{src.stem}-{Path(exe).stem}.out'); t=time.perf_counter()
 with src.open('rb') as fi, out.open('wb') as fo:
  r=subprocess.run([exe],stdin=fi,stdout=fo,stderr=subprocess.PIPE)
 dt=time.perf_counter()-t
 s=subprocess.run(['../../score.exe',src,out],capture_output=True,text=True)
 print(src,exe,round(dt,4),s.stdout.strip(),s.stderr.strip(),flush=True)
if __name__=='__main__':
 for i,seed,arcs,half,freeze in [(0,141,65,0,0),(1,211,40,60,0),(2,241,60,80,31)]:
  src=generate(i,seed,arcs,half,freeze)
  for e in ['../check29/solve.exe','./candidate.exe']:test(src,e)
