"""Parse once per instance for fast multi-arm checks. Compare with score.exe."""
from math import exp


class Instance:
    def __init__(self, path):
        raw=path.read_bytes().split()
        self.n,self.context,self.budget=map(int,raw[:3])
        n=self.n
        self.q=0
        self.task=[()]
        for i in range(3,3+4*n,4):
            self.q+=round(float(raw[i])*1000)
            self.task.append(tuple(map(int,raw[i+1:i+4])))
        i=3+4*n
        self.g=raw[i:i+n*n]
        self.r=raw[i+n*n:i+2*n*n]
        i+=2*n*n
        m=int(raw[i]); i+=1
        self.edges=[tuple(map(int,raw[j:j+2])) for j in range(i,i+2*m,2)]
        i+=2*m
        self.windows=[()]+[tuple(map(int,raw[j:j+2])) for j in range(i,i+2*n,2)]

    def score(self, ans):
        n=self.n
        a=list(map(int,ans.read_bytes().split()))
        assert sorted(a)==list(range(1,n+1)),ans
        pos=[0]*(n+1)
        L=self.context
        c=g=r=0
        for i,x in enumerate(a):
            pos[x]=i+1
            l,h=self.windows[x]
            assert l<=i+1<=h,ans
            o,p,q=self.task[x]
            c+=p*L+q*o
            L+=o
            if i+1<n:
                j=(x-1)*n+a[i+1]-1
                g+=round(float(self.g[j])*1000)
                r+=round(float(self.r[j])*1000)
        assert all(pos[x]<pos[y] for x,y in self.edges),ans
        assert c<=self.budget,ans
        points=100*(self.q+g)/(self.q+100000*(n-1))*exp(-c/self.budget-2e-6*r)
        return dict(valid="yes",points=f"{points:.10f}",cost=f"{c} / {self.budget}",
                    gain=f"{g/1000:.6f}",risk=f"{r/1000:.6f}")


if __name__=="__main__":
    from trial import sources, OUT, csv
    rows={r["case"]:r for r in csv.DictReader((OUT/"baseline.csv").open())}
    for src in sources():
        actual=Instance(src).score(OUT/(src.stem+".v5.out"))
        for k,v in actual.items():
            assert rows[src.stem][k]==v,(src.stem,k,v,rows[src.stem][k])
    print(len(rows),"baseline scores reproduced exactly")
