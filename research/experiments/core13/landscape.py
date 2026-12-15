"""A third synthetic bank. No data are copied or inferred from official tests.

The labels refer only to the construction. In particular, cases with groups
do not have corresponding hidden test numbers. Each file gets its own RNG.
"""
from pathlib import Path
import argparse, hashlib, json, math, random
from probe import root

design={
    # n, nominal parallel chains (0: none), random arcs, window radius,
    # output/price model, pair model, budget multiple of the witness
    'braid6':(480,6,8,480,'flat','random',1.16),
    'braid24':(480,24,22,480,'volatile','random',1.14),
    'braid60':(480,60,35,145,'regular','ports',1.12),
    'gamut':(500,0,800,130,'regular','geometry',1.16),
    'runway':(500,0,0,500,'flat','random',1.26),
    'scattercost':(462,0,85,462,'volatile','ports',1.06),
    'shock':(480,0,320,130,'volatile','needle',1.08),
    'density':(500,0,4950,500,'regular','random',1.13),
    'switching':(450,0,250,250,'volatile','top',1.08),
    'saddle':(395,0,700,95,'regular','ridge',1.10),
    'drift':(480,0,340,450,'volatile','drift',1.04),
    'stairs':(400,0,800,100,'staged','random',1.14)
}

def write(label,seed,folder):
    rng=random.Random('landscape-13-'+label+':'+str(seed))
    r=rng.randrange
    u=rng.random
    n,c,m,w,kind,arc,beta=design[label]
    ids=list(range(n));rng.shuffle(ids)
    position=[0]*n
    for i,x in enumerate(ids):position[x]=i
    start=r(8000,190000)
    s=start
    cost=0
    jobs=[None]*n
    slots=[None]*n
    arcs=set()
    chain=[[] for _ in range(c)]
    for i,x in enumerate(ids):
        a,b=r(3000,47000),r(300,9600)
        if kind=='flat':
            a=r(11500,15800);b=r(3400,5900)
        elif kind=='volatile':
            a=r(150,6000) if u()<.63 else r(28000,50001)
            b=r(200,1200) if u()<.57 else r(4100,10001)
        elif kind=='staged':
            if i//20%2==0:b//=3
            else:a//=5
        e=r(200,9800)
        jobs[x]=(r(20000,94000)/1000,a,b,e)
        cost+=b*s+e*a
        s+=a
        if w==n or u()<.083:
            slots[x]=(1,n)
        else:
            slots[x]=(max(1,i+1-r(w//3,w+1)),min(n,i+1+r(w//3,w+1)))
        if c:chain[r(c)].append(x)
    for route in chain:
        arcs.update(zip(route,route[1:]))
    size=len(arcs)+m
    while len(arcs)<size:
        i,j=sorted(rng.sample(range(n),2))
        if label=='stairs' and j//40<=i//40:continue
        arcs.add((ids[i],ids[j]))
    src=[r(16) for _ in ids]
    dst=[r(16) for _ in ids]
    home=[(u(),u()) for _ in ids]
    target=[(u(),u()) for _ in ids]
    latent=[u() for _ in ids]
    slopes=[math.log(a/b) for q,a,b,e in jobs]
    gains=[];risks=[]
    for x in range(n):
        sg=[];sr=[]
        for y in range(n):
            a,b=u(),u()
            z=abs(position[x]-position[y]+1)
            if arc=='random':
                g=.11+.88*a;v=.6*b
            elif arc=='ports':
                g=.19+.45*a+.36*(dst[x]==src[y]);v=.1+.48*b-.07*a
            elif arc=='geometry':
                d=math.dist(target[x],home[y])/1.42
                g=.06+.65*(1-d)+.28*a;v=.42*d+.34*b
            elif arc=='needle':
                g=.14+.25*a+.60*(u()<.022);v=.12+.66*b
            elif arc=='ridge':
                q=math.exp(-z/90.)
                g=.10+.25*a+.47*q+.17*(src[x]==src[y]);v=.26*(1-q)+.40*b
            elif arc=='top':
                g=.50+.29*a+.2*(a>.97);v=.12*a+.87*b
            else:
                q=math.exp(-abs(slopes[x]-slopes[y])/2.)
                g=.2+.35*a+.31*(1-q)+.14*latent[y];v=.15+.50*b+.14*q
            sg.append(0 if x==y else round(g*100,3))
            sr.append(0 if x==y else round(v,3))
        gains.append(sg);risks.append(sr)
    rows=[(n,start,math.ceil(cost*beta)),*jobs,*gains,*risks,(len(arcs),),
          *((x+1,y+1) for x,y in sorted(arcs)),*slots]
    path=folder/f'{label}-{seed}.in'
    data=('\n'.join(' '.join(map(str,row))for row in rows)+'\n').encode()
    path.write_bytes(data)
    return {'name':path.name,'sha256':hashlib.sha256(data).hexdigest(),
            'n':n,'arcs':len(arcs),'witness_cost':cost}

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('folder')
    p.add_argument('seed',type=int)
    p.add_argument('--labels',nargs='*',choices=list(design))
    a=p.parse_args()
    folder=root/a.folder
    folder.mkdir()
    records=[write(label,a.seed,folder)for label in a.labels or design]
    (folder/'bank.json').write_text(json.dumps(records,indent=2))
    print(a.folder,len(records))
