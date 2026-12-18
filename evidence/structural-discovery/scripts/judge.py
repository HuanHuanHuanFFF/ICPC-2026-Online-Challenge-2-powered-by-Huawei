import json, math, sys
from pathlib import Path
def milli(s):
    a,_,b=s.partition(b'.')
    if len(b)>3: raise ValueError("input precision")
    return int(a or b'0')*1000+int((b+b'000')[:3])
class Instance:
    def __init__(self,path):
        t=iter(Path(path).read_bytes().split())
        self.n,self.L,self.B=(int(next(t)) for _ in range(3))
        n=self.n
        self.items=[(milli(next(t)),int(next(t)),int(next(t)),int(next(t))) for _ in range(n)]
        self.Q=sum(v[0] for v in self.items)
        self.S=[milli(next(t)) for _ in range(n*n)]
        self.R=[milli(next(t)) for _ in range(n*n)]
        self.edges=[(int(next(t))-1,int(next(t))-1) for _ in range(int(next(t)))]
        self.windows=[(int(next(t)),int(next(t))) for _ in range(n)]
        if next(t,None) is not None: raise ValueError("trailing input")
    def judge(self,out):
        n=self.n
        def bad(reason, **kw):return dict(valid=False,score=0.0,reason=reason,**kw)
        try:
            p=[int(x)-1 for x in out.split()]
        except ValueError:return bad("bad token")
        if len(p)!=n or set(p)!=set(range(n)):return bad("not a permutation")
        pos=[0]*n
        length=self.L
        C=0
        for i,x in enumerate(p,1):
            pos[x]=i
            l,r=self.windows[x]
            if not l<=i<=r:return bad("position window",item=x+1,position=i)
            _,o,price,q=self.items[x]
            C+=length*price+q*o
            length+=o
        for u,v in self.edges:
            if pos[u]>=pos[v]:return bad("precedence",edge=[u+1,v+1])
        if C>self.B:return bad("budget",cost=C,budget=self.B)
        G=sum(self.S[u*n+v] for u,v in zip(p,p[1:]))
        R=sum(self.R[u*n+v] for u,v in zip(p,p[1:]))
        denom=self.Q+100000*(n-1)
        score=100*(self.Q+G)/denom if denom else 100
        score*=math.exp(-C/self.B-.000002*R)
        return dict(valid=True,score=score,cost=C,budget=self.B,quality_milli=self.Q+G,risk_milli=R)
if __name__=="__main__":
    z=Instance(sys.argv[1]).judge(Path(sys.argv[2]).read_bytes())
    print(json.dumps(z,sort_keys=True));sys.exit(not z["valid"])
