"""Direct full rescoring of every prefix + independent set-path DP.
Also run two unconditioned reduced-word samplers on the certified endpoints.
"""
import math,subprocess,sys
from run import cases,base,out
from cert import trajectory

class Model:
    def __init__(self,path):
        data=iter(path.read_bytes().split())
        num=lambda:int(next(data))
        dec=lambda:round(1000*float(next(data)))
        self.n=n=num()
        initial=num()
        self.budget=num()
        self.fixed=self.q=0
        self.L=[0]
        self.P=[0]
        for j in range(n):
            self.q+=dec()
            self.L.append(num())
            self.P.append(num())
            self.fixed+=initial*self.P[-1]+num()*self.L[-1]
        matrix=lambda:[[0]*(n+1)]+[[0]+[dec() for j in range(n)] for i in range(n)]
        self.s=matrix()
        self.r=matrix()
        self.dag=[(num(),num()) for _ in range(num())]
        self.win=[(0,0)]+[(num(),num()) for _ in range(n)]

    def measure(self,a):
        score,cost,risk,x,prefix=self.q,self.fixed,0,0,0
        for j,y in enumerate(a,1):
            lo,hi=self.win[y]
            if not lo<=j<=hi:return None
            risk+=self.r[x][y]
            score+=self.s[x][y]
            cost+=prefix*self.P[y]
            prefix+=self.L[y]
            x=y
        return score,cost,risk

    def points(self,m):
        if not m or m[1]>self.budget:return 0.
        return 100.*m[0]/(self.q+100000*(self.n-1))*math.exp(-m[1]/self.budget-2.e-6*m[2])

    def verify(self,d,history,witness,chron=None):
        a,b,w,r=d["A"],d["B"],d[history],d[witness]
        goal,pairs,has,seen=trajectory(a,w,r)
        assert goal==b and pairs==self.pairs and has
        n=self.n
        q=list(a)
        choices=[set() for _ in range(n+1)]
        mask=[0]*(n+1)
        prefix=[0]*(n+1)
        def write(j):
            x=q[j-1]
            lo,hi=self.win[x]
            mask[j]=mask[j-1]|(1<<x)
            prefix[j]=prefix[j-1]+self.L[x]
            if lo<=j<=hi:
                choices[j].add((mask[j-1],x,mask[j],prefix[j-1]*self.P[x]))
        for j in range(1,n+1):write(j)
        top=self.points(self.measure(a))
        for j in w:
            q[j-1],q[j]=q[j],q[j-1]
            top=max(top,self.points(self.measure(q)))
            write(j);write(j+1)
        if chron:assert abs(top-self.points(self.measure(d[chron])))<1.e-9
        tangent=self.measure(a)[0]
        dp={0:[(0,0.)]}
        for layer in choices[1:]:
            nxt={}
            for u,x,v,c in layer:
                if u in dp:
                    z=max(val+self.s[j][x]/tangent-2.e-6*self.r[j][x] for j,val in dp[u])
                    nxt.setdefault(v,[]).append((x,z-c/self.budget))
            dp=nxt
        best=max(z for j,z in dp[mask[n]])
        score,cost,risk=self.measure(r)
        assert abs(best-((score-self.q)/tangent-2.e-6*risk-(cost-self.fixed)/self.budget))<1.e-10
        print(history,f"explicit={top:.10f} cut={self.points(self.measure(r)):.10f} prefix={seen}")

def main(label,count):
    for group,path,root in cases("BR"):
        if path.stem not in {"bench0-wide","runway-35001"}:continue
        print(path.stem)
        folder=out/label/path.stem
        model=Model(path)
        parse=lambda x:list(map(int,x.split()[1:]))
        d={row.split()[0]:parse(row) for row in (folder/"evidence.txt").read_text().splitlines()[1:]}
        model.pairs=trajectory(d["A"],d["h0"],d["R"])[1]
        for i in range(3):model.verify(d,"h"+str(i),"base"+str(i),"chron"+str(i))
        model.verify(d,"hnew","projected","chronnew")
        with path.open("rb") as f:
            text=subprocess.check_output([out/"random.exe",folder/"A.out",folder/"B.out",str(count)],stdin=f,
                                         text=True,creationflags=getattr(subprocess,"BELOW_NORMAL_PRIORITY_CLASS",0))
        (folder/"random.txt").write_text(text)
        stream=iter(text.splitlines())
        for line in stream:
            print("random",line)
            if int(line.split()[3])<0:continue
            d["cut"]=parse(next(stream));d["word"]=parse(next(stream))
            model.verify(d,"word","cut")
            v=folder/("random"+line[0]+".out")
            v.write_text(" ".join(map(str,d["cut"]))+"\n")
            result=subprocess.check_output([base/"score.exe",path,v],text=True)
            assert "valid: yes" in result and abs(float(result.split("points: ")[1])-float(line.split()[6]))<2e-9
if __name__=="__main__":
    main(sys.argv[1],int(sys.argv[2]))
