from pathlib import Path
import sys,json,tempfile,gzip,itertools,subprocess,hashlib
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
E=Path(sys.argv[1]).resolve();D=Path(tempfile.mkdtemp());O=H/'raw-multi';O.mkdir(exist_ok=True)
def test(name,n,W,edges,A,B,Z,expected):
 arc={(w[i-1],w[i]) for w in W for i in range(1,len(w))};S='\n'.join(' '.join('100'if (x,y)in arc else'0' for y in range(n)) for x in range(n))
 e=sorted(edges);s=f'{n} 1 {n}\n'+n*'1 0 1 1\n'+S+'\n'+n*(' '.join('0' for _ in range(n))+'\n')+str(len(e))+'\n'+''.join(f'{x+1} {y+1}\n'for x,y in e)+f'1 {n}\n'*n
 f=D/'in';a=D/'a';b=D/'b';f.write_text(s);line=lambda z:' '.join(str(x+1)for x in z)+'\n';a.write_text(line(A));b.write_text(line(B))
 t=str(len(W))+' '+' '.join(str(len(w))+' '+' '.join(str(x+1)for x in w) for w in W)+'\n'
 r=subprocess.run([E,f,a,b,'--witness'],input=t,text=True,capture_output=True,check=True).stdout.strip();rr=r.split();mu,neq,ht,mx,sm,dates=map(int,rr[:6]);assert (mu,ht)==expected
 i=rr.index('W');j=rr.index('H');keep=[int(k)-1 for k in rr[7:i]];cert=[int(k)-1 for k in rr[i+1:j]];chains=[[int(v)-1 for v in c.split()] for c in r.split(' H')[1].split(';')if c.strip()]
 q=Instance.read(f);judges={nm:q.judge(line(u).encode(),True) for nm,u in dict(A=A,B=B,template=Z,canonical=cert).items()};assert all(z['legal'] and z['C']==n for z in judges.values())
 assert all(judges[z]['G_milli']==100000*len(arc) for z in ['template','canonical']);assert sum(len(c)-1 for c in chains)==mu
 fo=O/(name+'.in.gz');fo.write_bytes(gzip.compress(s.encode(),mtime=0));return dict(n=n,k=len(W),marked=[[x+1 for x in w] for w in W],raw_sha256=hashlib.sha256(s.encode()).hexdigest(),full_original_D=len(e),joint_minimum=mu,maximum_single=mx,sum_single=sm,comparisons=neq,height=ht,keep=[x+1 for x in keep],chains=[[x+1 for x in g]for g in chains],scores=judges)
n=500;k=8
U=list(range(k));Vv=list(range(k,2*k));W=list(zip(U,Vv));groups=[list(range(2*k+j,n,k+1))for j in range(k+1)];acts=set()
for j,g in enumerate(groups):
 for x in g:
  if j:acts.add((U[j-1],x))
  if j<k:acts.add((x,Vv[j]))
outside=list(itertools.chain.from_iterable(groups[::-1]));outside2=list(itertools.chain.from_iterable(g[::-1] for g in groups[::-1]));cent=[]
for j,g in enumerate(groups):
 cent+=g
 if j<k:cent+=list(W[j])
t=test('chain-layer-500',n,W,acts,U+outside+Vv,U[::-1]+outside2+Vv[::-1],cent,(n-2*k-max(map(len,groups)),9))
assert t['joint_minimum']==430
u,v,c,d=0,1,2,3;X=list(range(4,252));Y=list(range(252,500));W=[(u,v),(c,d)];ee={(c,x)for x in X}|{(y,v)for y in Y};p=[c,d]+X+Y+[u,v];r=[c,d]+X[::-1]+Y[::-1]+[u,v];Z=Y+[u,v,c,d]+X
z=test('cross-only-500',500,W,ee,p,r,Z,(248,2));assert z['maximum_single']==z['sum_single']==0
(O/'pressure.json').write_text(json.dumps({'nine-gap':t,'two-words-cross-only':z},indent=1)+'\n')
