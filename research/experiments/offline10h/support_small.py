"""Independent permutation check of the compressed circuit and exact tangent sign."""
from support import *
from types import SimpleNamespace
def experiment():
    rng=np.random.default_rng(173417479);rand=random.Random(181777);rows=[]
    for n in range(3,9):
        for trial in range(18):
            a=np.arange(n)
            ed=np.argwhere(np.triu(rng.random((n,n))<.06*(trial%5),1))
            w=np.array([(rng.integers(i+1),rng.integers(i,n)) for i in range(n)])
            if trial%3:w[:,0]=0;w[:,1]=n-1
            z=SimpleNamespace(n=n,p=rng.integers(1,10001,n),o=rng.integers(0,50001,n),q=rng.integers(1,10001,n),L=12011,
                Q=int(n*80000),s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),B=10**15,edges=ed,windows=w)
            if trial%11==8:z.o[:]=0
            if trial%4:z.B=metrics(z,a)[2]+trial
            test=[tuple(a)]
            for _ in range(150):
                x=tuple(map(int,rng.permutation(n)))
                if x not in test and bench.score(z,x)['status']=='ok':test.append(x)
                if len(test)>=2+trial%8:break
            if trial%2:test=sorted(test,key=lambda x:-check(z,x))
            edges={e for x in test for e in successors(x)}
            D,E,C,S=metrics(z,test[0]);best=0;bestreal=S;allok=0
            for y in itertools.permutations(range(n)):
                if not all(e in edges for e in successors(y)):continue
                if bench.score(z,y)['status']!='ok':continue
                d,e,c,s=metrics(z,y)
                real=int(z.B)*((d-D)*500000-(e-E)*D)-(c-C)*D*500000
                gain=-((-real)//(D*500000))
                best=max(gain,best);bestreal=max(bestreal,s);allok+=1
            q=solve(z,test,4.,True)
            assert q['status']==('INFEASIBLE' if best==0 else 'OPTIMAL'),(q,best)
            if best:assert round(q['primal'])==best
            if best==0:assert bestreal-S<1.e-8
            rows.append(dict(n=n,trial=trial,parents=len(test),valid=allok,permutations=math.factorial(n),optimum=bestreal,tangent=best,seed=S,observed=q['score']))
    print('instances',len(rows),'permutations',sum(x['permutations'] for x in rows),'valid',sum(x['valid'] for x in rows),'nonlinear missed',sum(x['observed']<x['optimum']-1.e-8 for x in rows))
    write(HERE/'evidence'/'support-small.csv',rows)
if __name__=='__main__':experiment()
