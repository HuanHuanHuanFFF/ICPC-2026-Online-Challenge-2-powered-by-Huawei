"""Independent, synthetic route families. Costs use the hidden feasible witness, never the solver."""
from pathlib import Path
import random, argparse, hashlib, json
from math import exp

FAMILIES={
    # n, groups, max window, random edges, budget relative to witness.
    'cloud': (420,10,180,850,1.26),
    'tier': (480,12,105,3200,1.18),
    'riskgrid': (500,14,205,1350,1.14),
    'needles': (375,8,95,500,1.15),
    'corridor': (350,7,20,1100,1.08),
    'interlace': (465,15,465,0,1.12),
    'chainmix': (476,28,172,85,1.06),
    'wide': (355,7,355,92,1.13),
    'nodag': (310,10,310,0,1.22),
    'gates': (450,15,160,780,1.11),
    'scatter': (361,12,180,64,1.32),
    'small': (83,7,60,132,1.05),
}

def generate(key,seed,folder):
    n,g,w,m,scale=FAMILIES[key]
    rng=random.Random(f'{seed}:{key}')
    u=rng.random
    ri=rng.randrange
    order=list(range(n));rng.shuffle(order)
    hidden=[0]*n
    initial=ri(1000,185000)
    cls=[ri(g) for _ in order]
    dst=[ri(g) for _ in order]
    cost=0
    size=initial
    agents,windows=[None]*n,[None]*n
    edges=set()
    for i,x in enumerate(order):
        hidden[x]=i
        out=min(50000,int(8800*exp(rng.gauss(-.25,1.05))))
        pin=max(1,min(10000,int(2900*exp(rng.gauss(0,.85)))))
        if key=='tier':out,pin=ri(2100,7500),ri(500,3800)
        if key=='nodag':out,pin=ri(0,1600),ri(2000,5200)
        pout=ri(1,10001)
        agents[x]=(round(22+65*u(),3),out,pin,pout)
        cost+=pin*size+out*pout
        size+=out
        if key=='scatter' and i%3!=1 or key=='gates' and (i%18==0 or u()<.06):
            windows[x]=(i+1,i+1)
        elif w==n or (key not in ('corridor','scatter') and u()<.13):
            windows[x]=(1,n)
        else:
            windows[x]=max(1,i+1-ri(w//5,w+1)),min(n,i+1+ri(w//5,w+1))
    if key in ('chainmix','interlace'):
        for i in range(n-g):
            edges.add((order[i]+1,order[i+g]+1))
    target=len(edges)+m
    while len(edges)<target:
        i,j=sorted(rng.sample(range(n),2))
        if key=='tier' and i//40==j//40:continue
        if key=='corridor' and j-i>66 and u()<.7:continue
        edges.add((order[i]+1,order[j]+1))
    rows=[(n,initial,int(cost*scale)),*agents]
    gains,risks=[],[]
    for i in range(n):
        s,r=[],[]
        for j in range(n):
            x,y,z=u(),u(),u()
            ok=dst[i]==cls[j]
            near=exp(-abs(hidden[i]+1-hidden[j])/35.)
            if key=='cloud':
                a,b=.18+.48*x+.32*ok,.07+.26*y+.13*(1-x)
            elif key=='riskgrid':
                a,b=.55+.3*x+.12*ok,.75*y+.20*x
            elif key=='needles':
                a,b=.14+.23*x+.60*(z<.055),.1+.60*y
            elif key in ('tier','gates'):
                a,b=.10+.49*x+.30*near+.09*ok,.41*y+.19*(1-near)
            elif key=='chainmix':
                a,b=.65*x+.31*ok,.46*y+.13*(1-z)
            else:
                a,b=.1+.9*x,.52*y
            s.append(0 if i==j else round(a*100,3))
            r.append(0 if i==j else round(b,3))
        gains.append(s);risks.append(r)
    rows.extend([*gains,*risks,(len(edges),),*sorted(edges),*windows])
    data=('\n'.join(' '.join(map(str,row)) for row in rows)+'\n').encode()
    name=f'{key}-{seed}.in'
    (folder/name).write_bytes(data)
    return dict(name=name,sha256=hashlib.sha256(data).hexdigest(),witness_cost=cost,n=n,m=len(edges))

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('label')
    parser.add_argument('seeds',type=int,nargs='+')
    args=parser.parse_args()
    folder=Path(__file__).resolve().parents[3]/'build'/'cf2291'/'core13'/args.label
    folder.mkdir()
    records=[generate(f,s,folder) for s in args.seeds for f in FAMILIES]
    (folder/'manifest.json').write_text(json.dumps(records,indent=2))
    print(len(records),args.label)

if __name__=='__main__':main()
