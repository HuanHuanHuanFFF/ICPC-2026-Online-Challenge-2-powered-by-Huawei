"""Finite fixed-W two-shore population; zero-based originals. No general scheduler."""
import collections,math

def binom(n,k):
    return math.comb(n,k) if 0<=k<=n else 0

def active(b):
    while b:
        bit=b&-b
        yield bit.bit_length()-1
        b^=bit

def add(q,p,n,a,b):
    if a or b:
        u=q.get((p,n))
        if u is None:q[p,n]=[a,b]
        else:u[0]+=a;u[1]+=b

class Population:
    def __init__(self,d,out,w,always,opts,t):
        self.d=d;self.out=list(out);self.w=list(w);self.opts=list(opts);self.t=t
        self.always=set(always);self.m=m=len(opts);self.full=(1<<m)-1
        assert w and len(set(self.w))==len(w) and set(self.w).isdisjoint(out) and sorted(list(out)+list(w))==list(range(d.n))
        assert 0<=t<=m and self.always.isdisjoint(opts) and set(opts)<=set(out)
        self.ix={v:i for i,v in enumerate(opts)}
        old={v:i for i,v in enumerate(out)}
        assert sorted(opts,key=old.get)==list(opts)
        self.h=len(self.always)+t;self.den=sum(d.qual)+100000*(d.n-1); assert self.den>0
        # A fixed task has value 0/1; a flexible task has a unique positive bit.
        self.tags=[(1<<self.ix[v],False) if v in self.ix else (0,v in self.always) for v in self.out]
        self.K=d.raw(self.word(0)).c
        det=lambda a,b:d.o[a]*d.p[b]-d.o[b]*d.p[a]
        wo=sum(d.o[v] for v in w);wp=sum(d.p[v] for v in w)
        so=sp=0;feo=fep=0;ato=sum(d.o[v] for v in self.always);atp=sum(d.p[v]for v in self.always);ae=[]
        for v,(bit,fix) in zip(out,self.tags):
            o,p=d.o[v],d.p[v]
            if bit:
                # Native fee relative to all optionals late, including each fixed selected pair interaction once.
                ae.append(o*wp-p*wo-(so*p-sp*o)+(feo*p-fep*o)+(o*(atp-fep)-p*(ato-feo)))
            elif fix:feo+=o;fep+=p
            so+=o;sp+=p
        self.a=ae;self.b=[[0]*m for _ in range(m)]
        for i,x in enumerate(opts):
            for j in range(i+1,m):self.b[i][j]=self.b[j][i]=det(x,opts[j])
        self.events=self._events()
        self.risk_qual_product=self._products()
        self.structural=self._all_structure()
    def word(self,mask):
        a=self.always|{self.opts[j] for j in active(mask)}
        return [v for v in self.out if v in a]+self.w+[v for v in self.out if v not in a]
    @staticmethod
    def force(p,n,tag,yes):
        b,val=tag
        if b==0:return (p,n) if val==yes else None
        if b & (n if yes else p):return None
        return (p|b,n) if yes else (p,n|b)
    def _count(self,p,n):
        return 0 if p&n else binom(self.m-(p|n).bit_count(),self.t-p.bit_count())
    def _events(self):
        d=self.d;u=self.out;w=self.w;tg=self.tags
        q={};add(q,0,0,sum(d.qual)+sum(d.S[x][y]for x,y in zip(w,w[1:])),sum(d.R[x][y]for x,y in zip(w,w[1:])))
        for side in [False,True]:
            for i,x in enumerate(u):
                e=self.force(0,0,tg[i],side)
                if e is None:continue
                for j in range(i+1,len(u)):
                    yes=self.force(*e,tg[j],side)
                    if yes is not None and self._count(*yes):
                        y=u[j];add(q,*yes,d.S[x][y],d.R[x][y])
                    e=self.force(*e,tg[j],not side)
                    if e is None or not self._count(*e):break
            # x is the last early, or the first late.
            e=(0,0)
            for j in (reversed(range(len(u))) if side else range(len(u))):
                yes=self.force(*e,tg[j],side)
                if yes is not None and self._count(*yes):
                    x,y=(u[j],w[0]) if side else (w[-1],u[j]);add(q,*yes,d.S[x][y],d.R[x][y])
                e=self.force(*e,tg[j],not side)
                if e is None or not self._count(*e):break
        return q
    def _products(self):
        # Aggregate the exact product H*R as a sparse signed indicator table.
        res=collections.defaultdict(int);ev=[(p,n,h,r)for (p,n),(h,r)in self.events.items()]
        for i,(p,n,h,r)in enumerate(ev):
            if h and r:res[p,n]+=h*r
            for z in range(i):
                a,b,hh,rr=ev[z]
                if p&b==0 and n&a==0:
                    pp,nn=p|a,n|b;v=h*rr+r*hh
                    if v and self._count(pp,nn):res[pp,nn]+=v
        return dict(res)
    def _all_structure(self):
        d=self.d;w=self.w;ixw={u:i for i,u in enumerate(w)};ixout={u:i for i,u in enumerate(self.out)}
        M=self.m;h=self.h;popt=fp=0
        for i,(x,(b,fix)) in enumerate(zip(self.out,self.tags)):
            for side in ([0,1]if b else [int(fix)]):
                # Conditional parent t remains fixed. Its minimal and maximal number of earlier free early items are exact.
                k=M-bool(b);r=self.t-(side if b else 0)
                if not 0<=r<=k:continue
                low=fp+max(0,r-(k-popt));hi=fp+min(popt,r)
                lo,up=(low,hi) if side else (h+len(w)+i-hi,h+len(w)+i-low)
                l,u=d.windows[x]
                if lo<l or up>u:return False
            popt+=int(bool(b));fp+=int(fix)
        for j,x in enumerate(w):
            l,u=d.windows[x]
            if not l<=h+j<=u:return False
        for a,b in d.dag:
            aw=a in ixw;bw=b in ixw
            if aw and bw:
                if ixw[a]>=ixw[b]:return False
                continue
            # All original outside jobs preserve the supplied topological source order on either shore.
            if not aw and not bw:assert ixout[a]<ixout[b]
            m=(0,0)
            if not aw:m=self.force(*m,self.tags[ixout[a]],False)
            if not bw and m is not None:m=self.force(*m,self.tags[ixout[b]],True)
            if m is not None and self._count(*m):return False
        return True
    def _fees(self,p,n,needvar=False):
        # Return sum(C), optionally sum(C²), over the conditioned population in original integer units.
        sel=list(active(p));left=list(active(self.full^(p|n)));k=len(left);t=self.t-len(sel)
        M=binom(k,t)
        if not M:return 0,0
        K=self.K+sum(self.a[i]for i in sel)+sum(self.b[i][j]for l,i in enumerate(sel)for j in sel[:l])
        a=[self.a[i]+sum(self.b[i][j]for j in sel)for i in left];A=sum(a);s=[0]*k;T2=0
        for i,u in enumerate(left):
            for j in range(i):
                v=self.b[u][left[j]];s[i]+=v;s[j]+=v
                if needvar:T2+=v*v
        T=sum(s)//2
        def N(q):return binom(k-q,t-q) if q<=k else 0
        total=K*M+A*N(1)+T*N(2)
        if not needvar:return total,None
        A2=sum(v*v for v in a);D=sum(x*y for x,y in zip(a,s));E=sum(v*v for v in s)-2*T2
        sq=(2*K*total-K*K*M + A2*N(1)+(A*A-A2)*N(2)+2*(D*N(2)+(A*T-D)*N(3))+T2*N(2)+E*N(3)+(T*T-T2-E)*N(4))
        return total,sq
    def moments(self,p=0,n=0,*,second=False):
        ctot,c2=self._fees(p,n,second);N=self._count(p,n);assert N and not p&n;e=rr=hc=hr=0
        fee={}
        for (a,b),(h,r)in self.events.items():
            if p&b or n&a:continue
            A,B=p|a,n|b;v=self._count(A,B)
            if not v:continue
            e+=h*v;rr+=r*v
            if h:
                if (A,B)not in fee:fee[A,B]=self._fees(A,B)[0]
                hc+=h*fee[A,B]
        for (a,b),v in self.risk_qual_product.items():
            if not (p&b or n&a):hr+=v*self._count(p|a,n|b)
        return dict(N=N,C=ctot,H=e,R=rr,HC=hc,HR=hr,C2=c2)
    def measures(self,q):
        n,h,c,r=q['N'],q['H'],q['C'],q['R'];B=self.d.B
        if h==0:return (0.,0.,0.)
        independent=h/n*math.exp(-c/(B*n)-r/(500000*n))
        certified=h/n*math.exp(-q['HC']/(B*h)-q['HR']/(500000*h))
        fac=100/self.den
        return certified*fac,independent*fac,h/n*fac
    def decode(self,inc,arms=(0,1,2)):
        cache={}
        def get(p,n):
            if (p,n) not in cache:cache[p,n]=self.measures(self.moments(p,n))
            return cache[p,n]
        base=get(0,0);out=[]
        for which in arms:
            p=n=0;steps=[]
            for i in range(self.m):
                b=1<<i;choices=[]
                for yes,pp,nn in [(True,p|b,n),(False,p,n|b)]:
                    if self._count(pp,nn):choices.append((get(pp,nn)[which],yes==bool(b&inc),pp,nn))
                value,_,p,n=max(choices);steps.append(value)
            actual=self.d.raw(self.word(p));score=self.d.score(actual);assert abs(get(p,n)[0]-score)<1e-8
            if which==0:assert score>=base[0]-1e-8 and all(b>=a-1e-9 for a,b in zip([base[which]]+steps,steps))
            out.append(dict(mask=p,score=score,C=actual.c,H=actual.h,R=actual.r,valid=self.d.legit(self.word(p),actual),steps=steps))
        return base,out,len(cache)
