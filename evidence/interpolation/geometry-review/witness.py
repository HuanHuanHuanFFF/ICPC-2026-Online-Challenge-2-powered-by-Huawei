"""Physical witnesses for the stated finite and asymptotic conditions."""
from collections import Counter
from random import Random
from capacity import limits
from trees import Panel,names,inner,side


def half(values,loss,b):
    n=len(values)
    start=[]
    used=[0,0,0]
    releases=list(limits(n,b,loss))
    for v,sig in values.items():
        if min(sig)>0:
            start.append((1,v))
            continue
        j=sig.index(-1)
        used[j]+=1
        first=next((s for s,g,k in releases if (k if j==2 else g)>=used[j]),n+1)
        start.append((first,v))
    start.sort()
    possible=all(i>=r for i,(r,v) in enumerate(start,1))
    return [v for _,v in start],possible,n-2*max(used[:2])


def capacity(signs,loss):
    bits={v:int(sum(t)>0) for v,t in signs.items()}
    x,y,middle=inner(bits)
    b=max(x,y)//2
    h=len(next(iter(bits)))
    u,s,v=half({j:t for j,t in signs.items() if bits[j]},loss,b)
    d,r,w=half({j:tuple(-y for y in t) for j,t in signs.items() if not bits[j]},loss,b)
    ok=s and r and 1000*max(v,w)>=loss*2*(b+h-1)
    return u+middle+d[::-1],ok


def rotation(panel):
    order=list(panel.groups)
    increments=[-panel.signs.get(v,(0,0,0))[2] for v in order]
    total=sum(increments)
    prefix=[0]
    for x in increments:
        prefix.append(prefix[-1]+len(order)*x-total)
    cut=prefix.index(max(prefix))
    return order[cut:]+order[:cut]


def macro(signs,rng):
    h=len(next(iter(signs)))
    groups=names(h-1)
    rng.shuffle(groups)
    children={v:[v+(j,) for j in range(3)] for v in groups}
    net={v:tuple(sum(signs[x][i] for x in children[v]) for i in range(3))
         for v in groups}
    bits={v:int(sum(1 if a>0 else -1 for a in vector)>0) for v,vector in net.items()}
    def wing(color):
        vals={v:tuple(1 if (w>0)==color else -1 for w in net[v]) for v in groups if bits[v]==color}
        order=side(vals,0)[0]
        seeds={v for v in order if min(vals[v])>0 and min(map(abs,net[v]))==3}
        order.sort(key=lambda v: v not in seeds)
        return [x for v in order for x in children[v]+[v]]
    return wing(1)+inner(bits)[2]+wing(0)[::-1]


def report():
    rng=Random(534981)
    tie=Random(341513)
    # Keep the original 32 h=4 panels, including all failed comparisons.
    for h in (3,4):
        for _ in range(12*3**h):
            rng.randrange(2)
    stats=Counter()
    for i in range(32):
        signs={v:tuple(rng.choice((-1,1)) for j in range(3)) for v in names(4)}
        panel=Panel(4,signs)
        for loss in (100,200,500):
            path,ok=capacity(signs,loss)
            for label,route in (("capacity",path),("rotation",rotation(panel)),
                                ("macro",macro(signs,tie))):
                hard,endpoint,score=panel.verify(route,loss,ok and label=="capacity")
                if label=="rotation": assert hard
                if label=="capacity": stats[loss,label,"sufficient"]+=ok
                stats[loss,label,"hard"]+=hard
                stats[loss,label,"score"]+=score
                stats[loss,label,"dominates"]+=endpoint
    for key,value in sorted(stats.items()):
        print(*key,f"{value}/32")
    # Explicit large-cushion configurations; these are not independent samples.
    for number in (11,13,15):
        signs={v:((1,1,1) if i//3<number else (-1,-1,-1)) for i,v in enumerate(names(4))}
        panel=Panel(4,signs)
        panel.verify(macro(signs,tie),500,True)
    print("h=4 forced buffers: 3 complete routes at loss=500/1000, all OK")


if __name__=="__main__":
    report()
