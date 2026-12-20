"""Check supporting inequalities for the one specified incidence rectangle."""
import os
os.environ["OPENBLAS_NUM_THREADS"]="1"
os.environ["OMP_NUM_THREADS"]="1"
from frame import FIXED
if FIXED==(15412000,485000):
    from incidence import *
else:
    from alternate_incidence import *
import numpy as np
from time import perf_counter

WORDS=labels()
ARCS=masks()
B0,B1,BM,BU=map(bill,WORDS)
U_GAIN,U_RISK=FIXED
AA=F(BU-B0,B1-B0)
URATE=(F(U_GAIN-G0)-W*AA)/(U_RISK-P*AA)
FACES=((F(W,P),F(0)), (URATE,(W-URATE*P)/(B1-B0)),
       (F(0),F(U_GAIN-G0,BU-B0)),(F(0),F(49900000-U_GAIN,B1-BU)))
SUPPORT=[G0-v*B0 for u,v in FACES]
SUPPORT[3]=49900000-FACES[3][1]*B1


class Pulse:
    def __init__(self):
        L,H,M,U=ARCS
        self.gidx=tuple(sorted((L|M|U)-H))
        self.ridx=tuple(sorted(M-L-H-U))
        self.ng=len(self.gidx)
        self.n=self.ng+len(self.ridx)
        self.eq=np.zeros((4,self.n))
        for k,q in enumerate((L,M,U)):
            self.eq[k,:self.ng]=[v in q for v in self.gidx]
        self.eq[3,self.ng:]=1
        self.inve=np.linalg.inv(self.eq@self.eq.T)
        self.target=np.array([G0,18130457-len(H&M)*100000,U_GAIN-len(H&U)*100000,
                              100*(171466-len(((H|U)&M)-L)*1000)])
        self.pr=np.array([[float(u),float(v)]for u,v in FACES])
        self.bound=np.array([float(v) for v in SUPPORT])
        self.gidxi={k:i for i,k in enumerate(self.gidx)}
        self.ridxi={k:i+self.ng for i,k in enumerate(self.ridx)}
        gir={}
        self.A=[]
        for bf,af,trans,final in layers():
            tr=[]
            for i,j,a,b,c in trans:
                h=gir.setdefault((a,b),len(gir))
                tr.append((i,j,h,c))
            s,e,t,price=np.array(tr,dtype=np.int64).T
            self.A.append((af,s,e,t,price))
            if final:self.end=[k for k,v in enumerate(final) if not v[-1]]
        self.labels=list(gir)
        self.out=np.array([b for a,b in self.labels])
        self.g=np.array([100000. if x in H else 0 for x in self.labels])
        self.r=np.array([0 if x in L or x[0]==0 else 1000. for x in self.labels])
        if U_RISK==480793:
            self.r[gir[(19,487)]]-=207
        self.gpos=np.array([gir[x]for x in self.gidx])
        self.rpos=np.array([gir[x]for x in self.ridx])
        self.unused=np.array([x not in L|H|M|U and x[0]!=0 for x in self.labels])
        self.profile=np.array([sum(1<<k for k,t in enumerate(ARCS) if e in t) for e in self.labels])
        self.costs=[price[:,None]*self.pr[:,1]for af,s,e,t,price in self.A]
        self.runs=0
    def correct(self,p):
        return p+self.eq.T@(self.inve@(self.target-self.eq@p))
    def init(self):
        # Start with three uniform groups and a separate last-position reserve.
        L,H,M,U=ARCS
        p=np.zeros(self.n)
        for q,total in [(L-H-M-U,self.target[0]),(M-H-L-U,self.target[1]),(U-H-M-L,self.target[2])]:
            for x in q:
                p[self.gidxi[x]]=total/len(q)
        p[self.ng:]=self.target[3]/len(self.ridx)
        return p
    def record(self,p,margin=False):
        self.runs+=1
        self.g[self.gpos]=p[:self.ng]
        self.r[self.rpos]=p[self.ng:]/100
        income=self.g[:,None]-self.r[:,None]*self.pr[:,0]
        history=[]
        vals=np.zeros((1,4))
        for level,((size,i,j,t,c),fee) in enumerate(zip(self.A,self.costs)):
            accum=vals[i]+income[t]-fee
            history.append(accum)
            vals=np.full((size,4),-1e20)
            np.maximum.at(vals,j,accum)
        hit=np.argmax(vals[self.end],axis=0)
        last=[self.end[h]for h in hit]
        gap=self.bound-vals[last,np.arange(4)]
        rows=[]; prices=[]
        for k in range(4):
            idx=last[k]
            edges=[];bill0=0
            for (size,i,j,t,c),v in zip(reversed(self.A),reversed(history)):
                entries=np.flatnonzero(j==idx)
                z=entries[v[entries,k].argmax()]
                edges.append(t[z])
                bill0+=int(c[z])
                idx=i[z]
            rows.append(edges[::-1]);prices.append(bill0)
        return gap,rows,prices
    def pressure(self,k,edges,C):
        q=self.pr[k,0]
        s=self.bound[k]+self.pr[k,1]*C
        a=np.zeros(self.n)
        for i in edges:
            e=self.labels[i]
            if e in self.gidxi:a[self.gidxi[e]]+=1
            else:s-=self.g[i]
            if e in self.ridxi:a[self.ridxi[e]]-=q/100
            else:s+=q*self.r[i]
        return a,s
    def diagnose(self,p,ans):
        gap,rows,prices=ans
        print("gap",gap,"box",p.min(),p.max(),"eq",self.eq@p-self.target)
        for k,(z,edges,C) in enumerate(zip(gap,rows,prices)):
            seq=self.out[edges].tolist()
            assert sorted(seq)==WORDS[0] and bill(seq)==C
            a,b=self.pressure(k,edges,C)
            assert abs(z-(b-a@p))<.1
            print(k,seq[:16],seq.index(10)+1,[(j,v-486)for j,v in enumerate(seq,1) if v>486],
                  "profile",np.bincount(self.profile[edges]).tolist(),C,int(self.r[edges].sum()),int(self.g[edges].sum()))
if __name__=="__main__":
    t=perf_counter()
    s=Pulse()
    p=s.init()
    print("init",perf_counter()-t,len(s.labels),s.n)
    for _ in range(3):
        t=perf_counter()
        res=s.record(p)
        print("time",perf_counter()-t)
    s.diagnose(p,res)
