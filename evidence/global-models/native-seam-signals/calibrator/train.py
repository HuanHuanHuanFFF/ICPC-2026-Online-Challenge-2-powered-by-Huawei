#!/usr/bin/env python3
from features import *
import json,gzip,hashlib,argparse
from scipy.optimize import minimize
from scipy.special import expit
sha=lambda v:hashlib.sha256(v).hexdigest()
p=argparse.ArgumentParser();p.add_argument('--tmp',type=Path,required=True);a=p.parse_args();dataset=json.load(gzip.open(H/'train-teacher.json.gz','rt'))['rows'];mf=json.loads((H/'train-manifest.json').read_text());assert {x['id']for x in mf}=={x['id']for x in dataset};blocks=[];weights=[];stats=[]
for r in dataset:
    nme=r['id'];ip=a.tmp/'train'/(nme+'.in');assert nme.startswith('train-')and sha(ip.read_bytes())==r['input_sha256'];I=Instance.read(ip);X,valid,h,sink,_=compute(I);rng=np.random.default_rng(int(sha(nme.encode())[:15],16));pos=[{}for _ in range(I.n)]
    for arm in r['arms']:
        w=[i-1 for i in arm['order']]
        for u,v in zip(w,w[1:]):assert valid[u,v],('teacher filtered',nme,u,v);pos[u][v]=pos[u].get(v,0)+1
    samples=[];counts=[]
    for u in range(I.n):
        if not pos[u]:continue
        vs=np.flatnonzero(valid[u]);neg=np.array([v for v in vs if v not in pos[u]],np.int32)
        if not len(neg):continue
        ix1=neg[np.argsort(-h[u,neg],kind='stable')[:16]];ix2=neg[np.argsort(-sink[u,neg],kind='stable')[:12]]
        ix3=neg[np.argsort(X[u,neg,8]+0.2*X[u,neg,17],kind='stable')[:8]]
        ix4=rng.choice(neg,min(16,len(neg)),replace=False);ns=np.unique(np.r_[ix1,ix2,ix3,ix4]).astype(np.int32)
        for v,c in pos[u].items():samples.append(X[u,v,:]-X[u,ns,:]);counts.extend([c/len(ns)]*len(ns))
    D=np.concatenate(samples);ws=np.array(counts);ws/=ws.sum();blocks.append(D);weights.append(ws);stats.append(dict(id=nme,rows=len(D),feasible_arcs=int(valid.sum())))
D=np.concatenate(blocks).astype(np.float64);wg=np.concatenate(weights)/len(dataset);scale=np.sqrt(wg@(D*D));scale=np.maximum(scale,0.02);D/=scale
arms={'static_trained':[0,1,2,3,4,5,6,7],'relational_no_clock':list(range(17))+[21],'relational':list(range(len(NAMES)))}
models={}
for name,ix in arms.items():
    d=D[:,ix].copy();lam=.008
    def obj(w):
        z=d@w;v=np.sum(wg*np.logaddexp(0.,-z))+.5*lam*(w@w);gr=d.T@(-wg*expit(-z))+lam*w;return v,gr
    sol=minimize(obj,np.zeros(len(ix)),jac=True,method='L-BFGS-B',options={'maxiter':100,'ftol':1e-12,'gtol':1e-8})
    assert sol.success,(name,sol.message)
    co=np.zeros(len(NAMES));co[ix]=sol.x/scale[ix];models[name]={n:float(z)for n,z in zip(NAMES,co)};print(name,'loss',sol.fun,'iters',sol.nit,flush=True)
(H/'weights.json').write_text(json.dumps(dict(feature_names=NAMES,models=models,pair_loss='weighted logistic, L2=0.008 on scaled pair differences, deterministic full design',training_rows=stats,teacher_records_sha=sha((H/'train-teacher.json.gz').read_bytes()),feature_sha=sha((H/'features.py').read_bytes()),training_source_sha=sha(Path(__file__).read_bytes())),sort_keys=True,indent=1)+'\n')
