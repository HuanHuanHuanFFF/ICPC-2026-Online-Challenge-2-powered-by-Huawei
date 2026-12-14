import numpy as np,pathlib
def read(fn):
 t=np.fromfile(fn,sep=' ')
 n,L0,B=map(int,t[:3]);t=t[3:]
 Q,O,P,T=t[:4*n].reshape(n,4).T;t=t[4*n:]
 S,R=t[:2*n*n].reshape(2,n,n); t=t[2*n*n:]
 m=int(t[0]); dep=t[1:1+2*m].reshape(m,2).astype(int)-1
 L,H=t[1+2*m:].reshape(n,2).T-1
 c0=L0*P.sum()+O@T
 return n,Q.sum(),O,P,S,R,dep,L,H,B,c0
def explore(f):
 n,Q,O,P,S,R,dep,L,H,B,c0=read('../../bench0-'+f+'.in')
 s=np.argsort(O/P); p=np.argsort(s)
 a=np.fromfile('../control/ref-'+f+'.out',sep=' ',dtype=int)-1; b=np.argsort(a)
 def cost(a):return c0+np.cumsum(O[a])[:-1]@P[a[1:]]
 g=Q+S[a[:-1],a[1:]].sum()
 w=S-.002*g*R;np.fill_diagonal(w,-1e5)
 real=w[a[:-1],a[1:]]
 pr=(w[a[:-1]]>=real[:,None]).sum(1)
 print(f,n,len(dep),'window',round(np.mean(H-L)/n,2),'B',int(B/1e9),'C0,Cmin,Cmax,CV21',*[round(x/B,3) for x in [c0,cost(s),cost(s[::-1]),cost(a)]],'g',int(g),'coef',round(.002*g,2))
 for x,z in [('w',real),('pr',pr),('dr',abs(p[a[1:]]-p[a[:-1]])),('d',abs(p-b))]:
  print(' ',x,round(np.mean(z),2),np.round(np.quantile(z,[.1,.25,.5,.75,.9]),1),end='')
 print()
if __name__=='__main__':
 for f in ['wide','mix','risk','cost','cluster','corr','sparse','chains','dense','tight','small','fixed']: explore(f)
