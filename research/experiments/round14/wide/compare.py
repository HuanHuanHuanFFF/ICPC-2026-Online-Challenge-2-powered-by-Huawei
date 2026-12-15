from statins import *
def stat(f,alg):
 n,Q,O,P,S,R,dep,L,H,B,c0=read('../../bench0-'+f+'.in')
 a=np.fromfile(alg+f+'.out',sep=' ',dtype=int)-1; b=np.argsort(a)
 g=Q+S[a[:-1],a[1:]].sum()
 w=S-.002*g*R;np.fill_diagonal(w,-1e5)
 real=w[a[:-1],a[1:]]
 U=np.insert(np.cumsum(O[a]),0,0)
 V=np.insert(np.cumsum(P[a]),0,0)
 cost=(c0+np.cumsum(O[a])[:-1]@P[a[1:]])/B
 sl=b[dep[:,1]]-b[dep[:,0]]
 tight=np.minimum(H-b,b-L)
 md=(P[:,None]*(U[None,:]-U[b,None])-O[:,None]*(V[None,:]-V[b,None]))*g/B
 lo=L.copy();hi=H.copy()
 for x,y in dep: lo[y]=max(lo[y],b[x]+1); hi[x]=min(hi[x],b[y]-1)
 md[(np.arange(n+1)<lo[:,None]) | (np.arange(n+1)>hi[:,None]+1)]=np.inf
 free=-np.min(md,axis=1)
 print(f,alg.split('/')[-1],len(sl),np.mean(real).round(3),'rev',round(cost,6),'slack',*(sum(sl<=i) for i in [1,2,5,10]),'tight',*(sum(tight<=i) for i in [0,2,5,10]),'free',int(free.sum()), round(np.max(free),1))
 return a,b
for f in ['wide','mix','risk','cost','corr']:
 a,b=stat(f,'../control/ref-'); x,y=stat(f,'wide1-0')
 print(' overlap',((b[x[:-1]]+1)==b[x[1:]]).sum(),'disp',abs(b-y).mean().round(1))
