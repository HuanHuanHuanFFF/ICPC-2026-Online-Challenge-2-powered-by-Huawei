"""Independent public-input checker: enumerate all permutations, not bin assignments."""
import argparse,itertools,subprocess,random,tempfile,json,math
from pathlib import Path
BASE=Path(__file__).resolve().parents[1]
def test(exe,ncases=50):
 rng=random.Random(1812190916);nwords=ngates=nstrict=nquick=0
 with tempfile.TemporaryDirectory(dir=BASE/'runs') as tmp:
  f=Path(tmp)/'small.in';rf=Path(tmp)/'small.root'
  for z in range(ncases):
   n=rng.randint(4,8);root=list(range(1,n+1));rng.shuffle(root);A=rng.sample(root,n)
   # Both root and A respect graph/window. n<=8 makes exhaustive truth independent/calibrated.
   L=rng.randint(1,200000);items=[(rng.randrange(100001),rng.randrange(50001),rng.randint(1,10000),rng.randint(1,10000)) for _ in root]
   S=[[rng.randrange(100001) for j in root] for i in root];R=[[rng.randrange(1001) for j in root]for i in root]
   edges=[(x,y) for i,x in enumerate(root) for y in root[i+1:] if A.index(x)<A.index(y) and rng.random()<.23]
   win=[(rng.randrange(min(root.index(x),A.index(x))+1),rng.randrange(max(root.index(x),A.index(x)),n)) for x in sorted(root)]
   def eval0(w):
    pos={x:i for i,x in enumerate(w)}
    if any(pos[x]>=pos[y] for x,y in edges):return None
    if any(not l<=pos[x]<=r for x,(l,r) in enumerate(win,1)):return None
    c=0;v=L
    for x in w:_,o,p,q=items[x-1];c+=v*p+o*q;v+=o
    return c,sum(q for q,*_ in items)+sum(S[x-1][y-1]for x,y in zip(w,w[1:])),sum(R[x-1][y-1]for x,y in zip(w,w[1:]))
   b0=eval0(root)[0];b1=eval0(A)[0];B=(b0 if z%3==0 else max(b0,b1)-1 if z%3==1 and b1>b0 else max(b0,b1)+rng.randrange(100))
   orders={w:v for w in itertools.permutations(root) if (v:=eval0(w)) is not None and v[0]<=B}
   def m(x):return f'{x//1000}.{x%1000:03}'
   data=[(n,L,B),*[(m(q),o,p,qq)for q,o,p,qq in items],*[tuple(map(m,a))for a in S],*[tuple(map(m,a))for a in R],(len(edges),),*edges,*[(a+1,b+1)for a,b in win]]
   f.write_text(''.join(' '.join(map(str,line))+'\n'for line in data));rf.write_text(' '.join(map(str,root))+'\n')
   r=subprocess.run([exe,'smoke',f,rf],capture_output=True,text=True,check=True);nquick+=int(r.stdout.split()[1])
   for rep in range(4):
    q=A if rep&1 else rng.sample(root,n);st=rng.randrange(n-1);g=[(st,q[st:st+2])]
    if rep>=2:
     av=[i for i in range(n-1) if abs(i-st)>=2]
     if av:
      ix=rng.choice(av);g.append((ix,q[ix:ix+2]))
    g.sort();pad=rng.randrange(n);lo=max(0,min([s for s,ws in g]+[root.index(x) for s,ws in g for x in ws])-pad);hi=min(n,max([s+len(ws) for s,ws in g]+[1+root.index(x) for s,ws in g for x in ws])+pad)
    truth={}
    for w,ev in orders.items():
     if w[:lo]!=tuple(root[:lo]) or w[hi:]!=tuple(root[hi:]):continue
     if any(w[s:s+len(ws)]!=tuple(ws) for s,ws in g):continue
     l=lo;ok=True
     for st0,ww in g+[(hi,[])]:
      ranks=[root.index(x) for x in w[l:st0]]
      if ranks!=sorted(ranks):ok=False;break
      l=st0+len(ww)
     if ok:truth[w]=ev
    args=[exe,'route',f,rf,'0',str(pad),'500',*[str(s)+':'+','.join(map(str,w))for s,w in g]]
    r=subprocess.run(args,capture_output=True,text=True,check=True)
    got={tuple(v[3:]):tuple(v[:3])for line in r.stdout.splitlines()if (v:=list(map(int,line.split())))}
    assert got==truth, (z,rep,args,r.stderr,list(set(got)^set(truth))[:4]);ngates+=1;nwords+=len(truth);nstrict+=sum(v[0]==B for v in truth.values())
 return dict(cases=ncases,gate_sets=ngates,exact_words=nwords,words_at_B=nstrict,one_gate_projection_prices=nquick,seed=1812190916)
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('exe');ap.add_argument('-n',type=int,default=90);a=ap.parse_args();print(json.dumps(test(str(Path(a.exe).resolve()),a.n)))
