"""Binary contiguous blackout calendars -> exact ambiguity and robust fragmented support.
0-based coordinates. This module does not infer costs, labels, or an actual unknown graph.
"""
from bisect import bisect_left, bisect_right
from math import inf

class Inverse:
    def __init__(self,n,h,atoms):
        self.n=n;self.h=h;self.A=tuple(sorted(atoms));m=len(self.A);self.extra=n-h-m
        if n<0 or not 0<=h<=n:raise ValueError("n,h")
        if any(not (0<=l<=r<n) for l,r in self.A):raise ValueError("raw endpoints")
        self.AL=[l for l,r in self.A];self.AR=[r for l,r in self.A]
        if any(self.AL[i]>=self.AL[i+1] or self.AR[i]>=self.AR[i+1] for i in range(m-1)):raise ValueError("not an antichain")
        AS=set(self.AL);BS=set(self.AR)
        self.x=[l for l in range(n) if l not in AS];self.y=[r for r in range(n) if r not in BS]
        self.theta=[self.AR[j] if (j:=bisect_left(self.AL,l))<m else n for l in self.x]
        # Longest feasible physical interval found from first blocker with left >= start.
        self.longest=max(( (self.AR[j] if (j:=bisect_left(self.AL,l))<m else n) -l for l in range(n)),default=0)
        self.valid=self.extra>=0 and self.longest<=h
        self.x_before=[bisect_left(self.x,i) for i in range(n+1)]
        # Index i=t+1 so t=-1 is included.
        self.F=[bisect_right(self.theta,t) for t in range(-1,n)]
        self.V=[bisect_right(self.y,t) for t in range(-1,n)]
        self.cut=[bisect_right(self.F,x)-1 for x in self.x_before]
        self.sparse=[[f-v for f,v in zip(self.F,self.V)]]
        length=1
        while length*2<=n+1:
            row=self.sparse[-1]
            self.sparse.append([min(row[i],row[i+length]) for i in range(len(row)-length)])
            length*=2
        self.nAR=[bisect_right(self.AR,i) for i in range(n)]
        self.nAL=[bisect_left(self.AL,i) for i in range(n)]
    def count(self):
        if not self.valid:return 0
        d=self.extra;dp=[1]+[0]*d
        for theta in reversed(self.theta):
            choices=len(self.y)-bisect_left(self.y,theta)
            for j in range(min(d,choices),0,-1):dp[j]+=(choices-j+1)*dp[j-1]
        return dp[-1]
    def mandatory(self,a,b):
        return max(0,self.nAR[b]-self.nAL[a])
    def mu(self,a,b):
        x=self.x_before[a];j=self.cut[a];v=b+1
        if j>=v:return 0
        l=j+1;pow2=(v-l+1).bit_length()-1;row=self.sparse[pow2]
        low=min(row[l],row[v-(1<<pow2)+1])
        return min(self.V[v]-self.V[j],self.V[v]-x+low)
    def permits_runs(self,runs,universal=True):
        if not self.valid:raise ValueError("inconsistent calendar capacity")
        runs=list(runs)
        if any(a>b or a<0 or b>=self.n or (i and runs[i-1][1]+1>=a) for i,(a,b) in enumerate(runs)):raise ValueError("maximal disjoint runs")
        if sum(b-a+1 for a,b in runs)>self.h:return False
        for i,(a,_) in enumerate(runs):
            black=0
            for p,b in runs[i:]:
                black+=b-p+1
                demand=self.mandatory(a,b)+(min(self.extra,self.mu(a,b)) if universal else 0)
                if b-a+1-black<demand:return False
        return True
