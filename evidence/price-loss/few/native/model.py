"""Construct the specified three- and four-word menus without numerical fitting."""
from dataclasses import dataclass, asdict

LOW = 10120013
GAP = 3408509470013-LOW
GAIN = 49900000
RISK = 499000


@dataclass(frozen=True)
class Shape:
    d: int
    f: int
    e: int
    P: int
    p: int
    Y: int
    N: int
    K: int
    J: int
    p1: int = 0
    yE: int = 12

    def raw(self):
        d,f,e,P,p,Y,N,K,J,p1,yE = asdict(self).values()
        base = LOW-14*d-13*f-e-P
        top = GAP-10000*(486*d+487*f)-50000*(14*P+13*e)+d*(P+13)+f*(P+e+yE)
        mid = 500000000*N-10000*(d*K+f*J+5*Y)+(d+f)*p-f*p1
        return base, mid, top


@dataclass(frozen=True)
class Menu:
    part: str
    shape: Shape
    total: int
    budget: int
    low: int
    mid: int
    top: int
    rm: int
    re: int
    rl: int = 0
    extra: int = 0

    def reduced(self):
        c,m,h = self.shape.raw()
        y = self.budget
        assert c+h<=y and 0<=m<=h
        assert GAIN<=self.total<=99900000
        assert self.total-GAIN<=self.mid<=self.total
        if self.part=="last":
            assert self.low==self.top==self.total and m==0 and self.rm==self.re==0
            assert 0<self.rl<=RISK
        else:
            assert self.total-GAIN<=self.low<=self.mid and not self.rl
        assert self.total-GAIN<=self.top<=self.total
        assert 0<=self.rm<=self.re<=RISK
        return c, m, h, y

def slots(s):
    """Pairs (number of emitting tasks before receiver, receiver discount)."""
    assert 0<=s.p1<=s.p<=s.P
    assert 0<=s.J<=s.K<=486
    assert not s.P-s.p or s.K<486
    out=[(0,0)]*(486-s.K)
    if s.P>s.p:
        out[0]=(0,s.P-s.p)
    out += [(1,0)]*(s.K-s.J)
    if s.p1:
        assert s.K>s.J
        out[-1]=(1,s.p1)
    active=s.p-s.p1
    if active:
        k,r=divmod(s.Y-s.p1,active)
        assert 2<=k<=14 and (k<14 or not r)
        out.append((k,active-r))
        if r:
            out.append((k+1,r))
    else:
        assert s.Y==s.p1
    rest=486-len(out)
    remaining=s.N-sum(k for k,_ in out)
    assert 2*rest<=remaining<=14*rest
    if rest:
        k,r=divmod(remaining,rest)
        out += [(k,0)]*(rest-r)+[(k+1,0)]*r
    out.sort()
    assert len(out)==486 and sum(k for k,_ in out)==s.N
    assert sum(p for _,p in out)==s.P and sum(k*p for k,p in out)==s.Y
    return out


def permutations(s):
    """Steps 1,-1,5 modulo 486 separate every used receiver arc."""
    pairs=slots(s)
    send=tuple(range(487,501))
    price={}
    low=tuple(range(1,501))
    high=tuple(range(500,488,-1))
    top=high[:s.yE]+(488,)+high[s.yE:]+(487,)+tuple(range(486,0,-1))
    for shift in (0,1,2):
        mid=[]
        cursor=0
        for j,(count,discount) in enumerate(pairs):
            receiver=1+(shift+5*j)%486
            price[receiver]=10000-discount
            mid.extend(send[cursor:count])
            mid.append(receiver)
            cursor=count
        mid.extend(send[cursor:])
        if not (set(zip(top,top[1:]))&set(zip(mid,mid[1:]))):
            break
    else:
        raise ArithmeticError("Shared top arc")
    assert sorted(mid)==list(low)
    return (low,tuple(mid),top),price


def build(row):
    """Generate every field of the input and every declared permutation."""
    s=row.shape
    row.reduced()
    words,price=permutations(s)
    q=row.total-GAIN
    gains=[row.low-q,row.mid-q,row.top-q]
    risks=[row.rl,row.rm,row.re]
    assert row.extra in (0,1,2)
    if row.extra == 1:
        fee_side=tuple(range(489,500))+(488,500,487)+tuple(1+7*i%486 for i in range(486))
        words+=(fee_side,)
        gains.append((36861*row.total)//100000-q)
        risks.append(0)
    if row.extra == 2:
        tail=(487,490,488,492,494,496,498,500,489,491,493,495,497,499)
        used=set().union(*(set(zip(w,w[1:])) for w in words))
        for shift in range(5):
            risk_side=tuple(1+(shift+11*i)%486 for i in range(486))+tail
            if not used.intersection(zip(risk_side,risk_side[1:])):
                break
        else:
            raise ArithmeticError("shared auxiliary edge")
        words+=(risk_side,)
        gains.append((36787*row.total)//100000-q)
        risks.append(RISK)
    lines=[f"500 1 {row.budget}"]
    def fmt(x):
        return str(x//1000) if x%1000==0 else f"{x//1000}.{x%1000:03d}"

    for i in range(1,501):
        base=q//500+(i<=q%500)
        output=0 if i<=486 else 50000-(s.d if i==487 else s.f if i==488 else 0)
        cost=price.get(i,10000-s.e if i==487 else 1)
        lines.append(f"{fmt(base)} {output} {cost} 1")
    for cap,totals in ((100000,gains),(1000,risks)):
        values=[["0"]*500 for _ in range(500)]
        filled={}
        for i in (2,0,1,*range(3,len(words))):
            word=words[i]
            remain=totals[i]-sum(filled.get(e,0) for e in zip(word,word[1:]))
            assert remain>=0
            for u,v in zip(word,word[1:]):
                if i!=2 and max(u,v)>486 and not (row.part=="last" and i==0) and not (i>=3 and cap==1000 and remain):
                    continue
                if (u,v) in filled:
                    continue
                val=min(remain,cap)
                values[u-1][v-1]=fmt(val)
                filled[u,v]=val
                remain-=val
                if not remain:
                    break
            assert not remain
        lines.extend(" ".join(r) for r in values)
    lines.extend(["0"]+["1 500"]*500)
    return ("\n".join(lines)+"\n").encode("ascii"), words
