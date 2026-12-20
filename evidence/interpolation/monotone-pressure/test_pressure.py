"""Finite experiments for the pressure argument. No search over orders."""
from decimal import Decimal as D, getcontext
from fractions import Fraction as Q
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
import gzip
import json

HERE = Path(__file__).resolve().parent
getcontext().prec = 65
GAMMA = D("0.002")
SEED = 197381


def half(values,order):
    # Integer inputs, common denominator omitted. One rotation and a transposition.
    v = 0
    low = (0,0)
    for j,i in enumerate(order,1):
        v += values[i]
        low = min(low,(v,j))
    assert v==0
    r = low[1]
    u = order[r:]+order[:r]
    f = [0]
    for i in u:
        f.append(f[-1]+values[i])
    p = sum(max(0,z) for z in values)
    if 2*max(f)<=p:
        return u,False
    l = next(j for j,z in enumerate(f) if 2*z>=p)
    h = max(j for j,z in enumerate(f) if 2*z>=p)
    mid = f.index(max(f))
    return u[:l]+u[mid:h]+u[l:mid]+u[h:],l<mid<h


def check_half():
    cases = intervals = swaps = 0
    for k in range(1,8):
        for values in product(range(-2,3),repeat=k):
            if sum(values):
                continue
            order,swapped = half(values,list(range(k)))
            assert sorted(order)==list(range(k))
            cases += 1
            swaps += swapped
            bound2 = sum(max(x,0) for x in values)+2*max(map(abs,values))
            for l in range(k):
                used = [False]*k
                net = 0
                for i in order[l:]+order[:l]:
                    used[i] = True
                    net += values[i]
                    assert 2*abs(net)<=bound2
                    assert sum(used[j]!=used[j-1] for j in range(k))<=4
                    intervals += 1
    return dict(words=cases,intervals=intervals,swaps=swaps)


def shape(k,arity):
    def visit(i):
        out = [i]
        for j in range(i*arity+1,min((i+1)*arity+1,k)):
            out.extend(visit(j))
        return out+[i]
    return visit(0)


def bits_route(labels,state):
    seen = [0]*len(state)
    out = []
    for i in labels:
        out.append(2*i+(seen[i]^state[i]))
        seen[i] ^= 1
    return out


def fee(data,route):
    cost,l = 0,data["length"]
    for i in route:
        _,o,p,q = data["tasks"][i]
        cost += l*p+o*q
        l += o
    return cost


def raw(data,flags):
    route = bits_route(data["labels"],flags)
    x = sum(t[0] for t in data["tasks"])
    u = x+100000*(len(route)-1)
    r = 0
    for i,j in zip(route,route[1:]):
        s,h = data["arcs"][i,j]
        x += s
        r += h
    c = fee(data,route)
    score = 100*D(x)/u*(-D(c)/data["budget"]-D(r)/500000).exp()
    return x,r,c,score


def native(data,name):
    n = len(data["tasks"])
    decimal = lambda x:f"{x//1000}.{x%1000:03d}" if x%1000 else str(x//1000)
    lines = [f"{n} {data['length']} {data['budget']}"]
    lines.extend(f"{decimal(q)} {o} {a} {b}" for q,o,a,b in data["tasks"])
    for d in range(2):
        for i in range(n):
            values = ["0"]*n
            for j in range(n):
                if (i,j) in data["arcs"]:
                    values[j] = decimal(data["arcs"][i,j][d])
            lines.append(" ".join(values))
    lines.append("0")
    labels = data["labels"]
    for i in range(n//2):
        lines.extend([f"{labels.index(i)+1} {n-labels[::-1].index(i)}"]*2)
    text = ("\n".join(lines)+"\n").encode()
    folder = HERE/"native"
    folder.mkdir(exist_ok=True)
    (folder/(name+".in.gz")).write_bytes(gzip.compress(text,mtime=0))
    return sha256(text).hexdigest()


def make(labels,tasks,length,values):
    k = len(labels)//2
    old = bits_route(labels,[0]*k)
    arcs = {}
    for pos,(i,j) in enumerate(zip(labels,labels[1:])):
        for a,b in product((0,1),repeat=2):
            if i==j and a!=b:
                continue
            key = (old[pos]^a,old[pos+1]^b)
            assert key not in arcs
            arcs[key] = values(i,j,a,b)
    data = dict(labels=labels,tasks=tasks,arcs=arcs,length=length)
    data["budget"] = max(fee(data,old),fee(data,[x^1 for x in old]))
    return data


def pressure_input(k,arity,mode):
    rng = Random(SEED+k*117+arity*71+mode)
    labels = shape(k,arity)
    rank = {i:j for j,i in enumerate(dict.fromkeys(labels))}
    tasks = []
    for i in range(k):
        for b in range(2):
            if mode in (0,1):
                tasks.append((0,rng.randrange(50001),rng.randrange(1,10001),1))
            elif mode==2:
                tasks.append((100000 if i==0 else 0,
                              50000*(b==1),1 if b else 10000,1))
            elif mode==3:
                tasks.append((100000,int((rank[i]%2)==b),1,1))
            else:
                tasks.append((rng.randrange(100001),rng.randrange(50001),
                              rng.randrange(1,10001),rng.randrange(1,10001)))
    def edge(i,j,a,b):
        if a!=b:
            return (0,1000) if mode!=4 else (rng.randrange(100001),rng.randrange(1001))
        if mode==0:
            # The entire source mass is near the beginning of the leaf order.
            return 100000*int((rank[i]<k//2)==(a==0)), (0 if a==0 else 1000)
        if mode==1:
            return (1 if not a else 100000), (0 if not a else 1000)
        if mode==2:
            return 90000, (1000 if not a else 0)
        if mode==3:
            return 100000, (1000 if not a else 0)
        return rng.randrange(100001),rng.randrange(1001)
    return make(labels,tasks,1 if mode!=3 else 200000,edge)


def turns(labels,flags):
    return sum(flags[i]!=flags[j] for i,j in zip(labels,labels[1:]+labels[:1]))


def inc(order):
    s = [0]*len(order)
    yield s
    for i in order:
        s[i] = 1
        yield s


def trial(data,name):
    labels = data["labels"]
    k = len(labels)//2
    ends = [raw(data,[z]*k) for z in (0,1)]
    flip = int(ends[0][0]>ends[1][0])
    (x0,r0,c0,s0),(x1,r1,c1,s1) = ends[::1-2*flip]
    assert x0>0
    order = list(dict.fromkeys(labels))
    budget = data["budget"]
    costs = []
    for i in range(k):
        state = [flip]*k
        state[i] ^= 1
        costs.append(fee(data,bits_route(labels,state))-c0)
    assert sum(costs)==c1-c0
    a,b,dr = ([0]*k for _ in range(3))
    total = sum(t[0] for t in data["tasks"])
    old = bits_route(labels,[flip]*k)
    for pos,(l,h) in enumerate(zip(old,old[1:])):
        i = labels[pos]
        g0,t0 = data["arcs"][l,h]
        g1,t1 = data["arcs"][l^1,h^1]
        a[i] += g0
        b[i] += g1
        dr[i] += t1-t0
    m = max(labels[:-1].count(i) for i in range(k))
    assert m<=2 and sum(dr)==r1-r0
    delta = [(k*u+total)*x1-(k*v+total)*x0 for u,v in zip(a,b)]
    denom = k*x0*x1
    share = [k*v+total for v in b]
    r = D(r1-r0)/1000
    tau = sorted((D(0),r,((D(x1)/x0).ln()-D(c1-c0)/budget)/GAMMA))[1]
    excess = r-tau
    same = sum(x for x in dr if x*excess>0)
    M = 2*m+D(m)*100000/(GAMMA*x0)
    v = []
    for i in range(k):
        part = excess*dr[i]/same if dr[i]*excess>0 else D(0)
        v.append(D(dr[i])/1000-part-tau*share[i]/(k*x1))
    assert abs(sum(v))<D("1e-58") and max(map(abs,v))<=M
    partial,rounded = D(0),0
    w = [0]*k
    for i in order:
        partial += v[i]/M
        # Nearest-integer rounding with a fixed tie rule has the same interval bound.
        integer = int((partial+D("0.5")).to_integral_value(rounding="ROUND_FLOOR"))
        w[i] = integer-rounded
        rounded = integer
    assert not sum(w) and max(map(abs,w))<=1
    W = max(turns(labels,f) for f in inc(order))
    cumulative = [sum(w[j] for j in order[:i]) for i in range(k+1)]
    D0 = max(cumulative)-min(cumulative)
    J = 2*(D0+W)
    z = D(1)-D(sum(max(0,x) for x in delta))/(2*denom)
    LX = (2*m+4*W)/z+m*J
    LR = 4*W+2*m*J
    lower = z*max(0,1-LX*100000/x0)*(-GAMMA*LR).exp()
    def verify(base,claim):
        running = 0
        top,start = 0,0
        for j,i in enumerate(base,1):
            running += costs[i]*k*x1-(c1-c0)*share[i]
            if running>top:
                top,start = running,j
        assert not running
        final = base[start:]+base[:start]
        assert sorted(final)==list(range(k))
        score = D(1)
        peak,slack = 0,budget
        for f in inc(final):
            state = [flag^flip for flag in f]
            x,bad,cost,points = raw(data,state)
            u = sum(share[i] for i in range(k) if f[i])
            assert cost == c0+sum(costs[i] for i in range(k) if f[i])
            assert (cost-c0)*k*x1 <= (c1-c0)*u and cost<=budget
            t = D(u)/(k*x1)
            predicted_X = x0 + t*(x1-x0)
            ratio = points/min(s0,s1)
            score = min(score,ratio)
            peak = max(peak,turns(labels,state))
            slack = min(slack,budget-cost)
            if claim:
                assert x+D("1e-47") >= z*predicted_X-100000*(2*m+4*W)
                assert D(bad)/1000 <= D(r0)/1000+max(0,excess)+tau*t+M*J+4*W+D("1e-47")
                assert ratio+D("1e-47")>=lower and peak<=4*W
        return dict(order=final,rotation=start,ratio=f"{score:.12f}",peak=peak,slack=slack)
    shifted,swap = half(delta,order)
    return dict(name=name,input_sha256=native(data,name),labels=labels,flip=flip,
                n=2*k,swap=swap,tau=f"{tau:.15f}",excess=f"{excess:.15f}",base_W=W,
                base_D=D0,a=f"{z:.12f}",bound=f"{lower:.12f}",
                main=verify(shifted,True),control=verify(order,False))


def private_case(k):
    word = shape(k,3)
    labels = []
    seen = set()
    w = [1]*(k//2)+[-1]*(k//2)+[0]*(k%2)
    Random(SEED+k).shuffle(w)
    for i in word:
        labels.append(i)
        if i not in seen:
            labels.extend([k+i,k+i])
        seen.add(i)
    tasks = [(100000,0,1,1)]*(2*k)
    for h in w:
        tasks.extend([(100000,max(h,0),1,1),(100000,max(-h,0),1,1)])
    def edge(i,j,a,b):
        return (100000,500*(1+a*w[i-k]) if i==j else 1000*(a!=b))
    data = make(labels,tasks,200000,edge)
    counters = [0,0]
    if k<=6:
        states = list(product((0,1),repeat=2*k))
    else:
        a = [i+k for i,h in enumerate(w) if h==1]
        b = [i+k for i,h in enumerate(w) if h==-1]
        sequence = list(range(k))+[j for row in zip(a,b) for j in row]+[w.index(0)+k]
        states = [list(z) for z in inc(sequence)]
        states += [list(z) for z in inc(sequence[::-1])]
    for f in states:
        X,R,C,_ = raw(data,f)
        s = sum(z*u for z,u in zip(w,f[k:]))
        B = turns(labels,f)
        assert X==(8*k-1)*100000 and C==data["budget"]-s
        assert R==(k+s)*500+1000*B
        assert turns(word,f[k:])<=3*B
        assert (C<=data["budget"])==(s>=0)
        counters[int(s>=0)]+=1
    name = f"leaf{k}"
    return dict(name=name,labels=labels,input_sha256=native(data,name),w=w,states=states if k>6 else [],
                valid=counters[1],over=counters[0])


if __name__=="__main__":
    assert __debug__
    examples = [trial(pressure_input(k,b,m),f"p{k}-{b}-{m}")
                for k,b in ((13,3),(40,3),(121,3),(125,125),(250,1)) for m in range(5)]
    reverse = [private_case(k) for k in (1,2,3,4,5,6,125)]
    result = dict(seed=SEED,half=check_half(),front=examples,back=reverse)
    print(result["half"],len(examples),sum(u["swap"] for u in examples),
          sum(u["valid"] for u in reverse),sum(u["over"] for u in reverse))
    blob = (json.dumps(result,separators=(",",":"))+"\n").encode()
    (HERE/"pressure.json.gz").write_bytes(gzip.compress(blob,mtime=0))
