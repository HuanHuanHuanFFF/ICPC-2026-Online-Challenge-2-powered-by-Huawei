"""Small physical route fixtures and uniform rational direction certificates."""
from fractions import Fraction as F
from itertools import product
from math import comb, exp
from pathlib import Path
import sys


def mass(n):
    return F(comb(n,n//2),2**n)


def decimal(milli):
    return (f"{milli//1000}.{milli%1000:03}").rstrip("0").rstrip(".")


class Panel:
    def __init__(self,k,m,d,shift):
        assert 2<=k<=250 and d<=m<=k//2
        self.k=k
        self.n=n=2*k
        if shift:
            assert k==2*m and d==1
            self.good=set(range(1,k-1,2))
            self.weak=set(range(0,k-1,2))
        else:
            self.good=set(range(0,2*(m-d),2))
            self.weak=set(range(2*(m-d),2*m,2))
        self.free=set(range(k))-self.good-{u+1 for u in self.good}
        self.b=k-len(self.good)
        self.r=self.b//2
        self.S,self.R={},{}
        Q=(500-self.r)*1350-285000
        self.Q=[min(100000,max(0,Q-100000*i)) for i in range(n)]
        assert sum(self.Q)==Q and min(self.Q)>=0
        self.budget=10**15
        def arc(a,b,bonus,tag):
            assert (a,b) not in self.S and a!=b
            s=95000*int(min(a//2,b//2)==0 or (a//2==b//2==1))+bonus
            assert 0<=s<=100000 and tag in (0,1)
            self.S[a,b]=s
            self.R[a,b]=tag
        for i in range(k):
            for x in (0,1):
                tag=int(i in self.free)*x
                arc(2*i+x,2*i+1-x,1350*tag,tag)
            if i<k-1:
                for x,y in product((0,1),repeat=2):
                    tag=(x^y)*int(i in self.good)
                    arc(2*i+1-x,2*i+2+y,1350*tag+x*y*int(i in self.weak),tag)

    def fixture(self,name):
        out=[f"{self.n} 1 {self.budget}"]
        out.extend(f"{decimal(q)} 0 1 1" for q in self.Q)
        for A in (self.S,self.R):
            for i in range(self.n):
                out.append(" ".join(decimal(A.get((i,j),0)) if A is self.S else str(A.get((i,j),0))
                                     for j in range(self.n)))
        out.append("0")
        out.extend(f"{2*(i//2)+1} {2*(i//2)+2}" for i in range(self.n))
        physical="\n".join(out)+"\n"
        path=Path(__file__).with_name(name)
        if "--fixtures" in sys.argv and not path.exists():
            path.write_text(physical,encoding="ascii",newline="\n")
        assert path.read_text(encoding="ascii")==physical

    def read(self,word):
        path=[2*i+(bit^j) for i,bit in enumerate(word) for j in range(2)]
        assert len(path)==len(set(path))==self.n
        fee,tokens,quality,risk=0,1,0,0
        for r,v in enumerate(path):
            assert 2*(v//2)<=r<=2*(v//2)+1
            quality+=self.Q[v]
            if r:
                e=path[r-1],v
                quality+=self.S.get(e,0)
                risk+=self.R.get(e,0)
            fee+=tokens
            tokens+=0
        assert fee==self.n<=self.budget and quality>0
        h=sum(word[i] for i in self.free)+sum(word[i]^word[i+1] for i in self.good)
        w=sum(word[i]*word[i+1] for i in self.weak)
        assert quality==1350*(500-self.r+h)+w and h==risk
        score=100*quality/(sum(self.Q)+100000*(self.n-1))*exp(-fee/self.budget-.002*risk)
        return h,quality,risk,score

    def all_words(self):
        n=self.k
        cases={w:self.read(w) for w in product((0,1),repeat=n)}
        peaks=[]
        def flip(w,i):
            return w[:i]+(1-w[i],)+w[i+1:]
        for word,(h,g,r,s) in cases.items():
            neighbors=[cases[flip(word,i)][-1] for i in range(n)]
            assert (h==self.r)==(min(round(s,10)-round(y,10) for y in neighbors)>0)
            if s>max(neighbors): peaks.append(word)
        assert len(peaks)==2**len(self.good)*comb(self.b,self.r)
        for j in range(n-1):
            outcomes=set()
            for w in cases:
                if w[j] or w[j+1]: continue
                a,b=flip(w,j),flip(w,j+1)
                table=[cases[v] for v in [w,a,b,flip(a,j+1)]]
                mixed=any(table[0][t]+table[3][t]!=table[1][t]+table[2][t] for t in (1,2))
                assert mixed==(j in self.good or j in self.weak)
                odds=[[table[1][t],table[2][t]] for t in (1,2)]
                evens=[[table[0][t],table[3][t]] for t in (1,2)]
                outcomes.add(all(min(x)>max(y) for x,y in zip(odds,evens)))
            assert outcomes=={j in self.good}
        return len(peaks)


def margins():
    # A one-unit change of H changes at most one microscopic contact.
    lo=F(1349,1350*499+125)
    hi=F(1351,1350*500)
    g1=lo-lo*lo/2-F(1,500)
    g2=F(1,500)-hi+hi*hi/2-hi**3/3
    margin=min(g1,g2)
    # Score >= 100*500/51000 * exp(-.501) > 0.48 by 1-x <= exp(-x).
    assert 100*F(500,51000)*(1-F(501,1000))>F(48,100)
    assert F(48,100)*margin>F(1,10**10)
    print(f"log difference lower bound={margin} ~{float(margin):.12g}")
    print(f"raw point gap>{float(F(48,100)*margin):.12g}")


if __name__=="__main__":
    margins()
    Panel(6,3,1,False).fixture("matching12.in")
    Panel(8,4,1,True).fixture("shift16.in")
    total=count=0
    for k in range(2,11):
        for m in range(k//2+1):
            for d in range(m+1):
                panel=Panel(k,m,d,False)
                number=panel.all_words()
                assert F(number,2**k)==mass(k-m+d)
                count+=1
                total+=2**k
        if k%2==0:
            panel=Panel(k,k//2,1,True)
            number=panel.all_words()
            print(f"shift k={k} strong={len(panel.good)} "
                  f"prescribed strong=0 peaks={number} ratio={mass(panel.b)/mass(k//2)}")
            count+=1
            total+=2**k
    print(f"all physical corners checked, instances={count} words={total}")
    for k,m,d,shift in [(250,125,1,True),(248,124,1,True),(250,1,1,False),
                         (250,2,2,False),(250,10,10,False),(250,125,125,False)]:
        panel=Panel(k,m,d,shift)
        # These 2*k+2 physical evaluations check input construction. Peak counts are by formula.
        for bit in (0,1):
            word=[bit]*k
            panel.read(word)
            for i in range(k):
                word[i]^=1
                panel.read(word)
                word[i]^=1
        ratio=mass(panel.b)/mass(k-m)
        print(f"k={k} m={m} d={d} shift={shift} actual strong={len(panel.good)} "
              f"ratio={ratio} ~{float(ratio):.12f}")
