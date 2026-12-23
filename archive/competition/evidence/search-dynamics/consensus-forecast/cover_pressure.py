from pathlib import Path
import gzip,tempfile,hashlib,json,subprocess,sys
H=Path(__file__).resolve().parent;d=Path(tempfile.mkdtemp());B=Path(sys.argv[1]).resolve();n=500;X=list(range(2,251));Y=list(range(251,500));w=(1,500);A=[1]+X+Y+[500];B2=[1]+X[::-1]+Y[::-1]+[500];C=Y+[1,500]+X
S=[' '.join('100' if (i,j)==w else '0' for j in range(1,n+1)) for i in range(1,n+1)]
es=[(1,x)for x in X]+[(y,500)for y in Y];txt=f'{n} 1 {n}\n'+'1 0 1 1\n'*n+'\n'.join(S)+'\n'+(' '.join(['0']*n)+'\n')*n+f'{len(es)}\n'+''.join(f'{u} {v}\n'for u,v in es)+f'1 {n}\n'*n
f=d/'input';a=d/'a';b=d/'b';f.write_text(txt);a.write_text(' '.join(map(str,A)));b.write_text(' '.join(map(str,B2)))
res=subprocess.run([str(B),f,a,b],input='249 2 1 500\n',text=True,capture_output=True,check=True);bad,edges,nu,near,ct,*cv=map(int,res.stdout.split());assert (bad,edges,nu,near)==(0,249**2,249,-1)
v=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(v));from checker import Instance
g=Instance.read(f);sc={s:g.judge((' '.join(map(str,T))+'\n').encode(),True) for s,T in [('a',A),('b',B2),('word',C)]};assert all(z['legal'] and z['C']==n for z in sc.values())
(H/'raw'/'pressure-500.in.gz').write_bytes(gzip.compress(f.read_bytes(),mtime=0));print(json.dumps({'raw_sha256':hashlib.sha256(f.read_bytes()).hexdigest(),'criterion':'minimum outside exemptions for (1,500), both endpoints completely free, no original hard condition relaxed','D':len(es),'obstruction_edges':edges,'matching':nu,'canonical_cover':cv,'matched_witness':[[x,y] for x,y in zip(X,Y)],'parents_and_witness':sc},indent=1))
