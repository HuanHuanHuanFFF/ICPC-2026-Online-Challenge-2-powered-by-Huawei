"""Fourth diagnostic family. Latent roles, bursty prices, or a sequence of
rare arcs. Compare against a planted feasible route where one is specified.
Hidden routes are kept outside the solver. Never infer an official generator.
"""
import hashlib,random,math,json,sys
from probe import root,score

# n, class count, DAG density, window radius, objective model, price model
design={
    'batch':     (500,9,180,500,'batch','flat'),
    'chem':      (459,18,360,100,'chem','mild'),
    'cross':     (480,12,900,450,'cross','mild'),
    'hardcross': (500,45,35,500,'cross','flat'),
    'witness':   (500,35,195,250,'rare','regular'),
    'strings':   (500,18,450,100,'rare','flat'),
    'trails':    (465,14,33,465,'rare','flat'),
    'pages':     (500,8,300,120,'pages','flat'),
    'fragile':   (444,18,95,440,'rand','extreme'),
    'bursts':    (480,6,270,250,'chem','extreme'),
    'hurdle':    (465,8,1050,100,'rand','bursts'),
    'pivot':     (420,11,260,95,'pivot','regular'),
    'decline':   (400,9,190,125,'decline','regular'),
    'waltz':     (480,9,700,200,'waltz','mild')
}
def write(tag,seed,dest):
    n,g,m,radius,style,model=design[tag]
    rng=random.Random(f'reactor:{tag}:{seed}')
    u,r=rng.random,rng.randrange
    order=list(range(n));rng.shuffle(order)
    pos=[0]*n
    cost=0
    prefix=start=r(1000,200000)
    windows,agents=[None]*n,[None]*n
    roles=[r(g)for _ in order]
    need=[r(g)for _ in order]
    for i,x in enumerate(order):
        pos[x]=i
        if tag=='pages':
            roles[x]=i//14%g if u()<.77 else roles[x]
        a,b=r(1000,49000),r(300,9900)
        if model=='flat':
            a,b=r(8000,11000),r(850,1150)
        if model=='mild':
            a,b=r(3800,9600),r(1000,2500)
        if model=='extreme':
            a=r(20000,50000) if u()<.15 else r(30,830)
            b=r(4200,10000) if u()<.14 else r(12,150)
        if model=='bursts':
            if i//32%2:a//=8
            else:b//=8
        p=r(300,9800)
        agents[x]=(r(8000,90000)/1000,a,b,p)
        cost+=prefix*b+a*p
        prefix+=a
        if radius==n or u()<.18:windows[x]=(1,n)
        else:windows[x]=(max(1,i+1-r(max(1,radius//5),radius+1)),min(n,i+1+r(max(1,radius//5),radius+1)))
    arcs=set()
    while len(arcs)<m:
        i,j=sorted(rng.sample(range(n),2))
        arcs.add((order[i]+1,order[j]+1))
    budget=math.ceil(cost*(1.04+u()*.17))
    gains,risks=[],[]
    shifts=[u() for _ in order]
    table=[[u() for _ in range(g)]for _ in range(g)]
    for x in range(n):
        ga=[];ri=[]
        for y in range(n):
            s,v=u(),u()
            a,b=roles[x],roles[y]
            match=need[x]==b
            dist=abs(pos[x]+1-pos[y])
            if style in ('batch','pages'):
                s,v=.13+.15*s+.71*(a==b),.08*v+.65*(a!=b)
            elif style=='chem':
                s,v=.26*s+.73*table[a][b],.2*v+.6*(1-table[a][b])
            elif style=='cross':
                s,v=.16+.14*s+.69*match,.12*v+.65*(not match)
            elif style=='rare':
                special=dist==0 or u()<g/n/6.
                s,v=.22+.27*s+.5*special,.21*v+.49*(not special)
            elif style=='pivot':
                s,v=.02+.25*s+.35*shifts[x]+.36*shifts[y],.1+.15*v+.60*shifts[y]
            elif style=='waltz':
                s,v=.04+.24*s+.70*((a+1)%g==b),.12*v+.3*((a+1)%g!=b)
            elif style=='decline':
                s=.35+.58*s;v=.10*v+.78*s
            ga.append(round(100*s,3) if x!=y else 0)
            ri.append(round(v,3) if x!=y else 0)
        gains.append(ga);risks.append(ri)
    name=f'{tag}-{seed}'
    rows=[(n,start,budget),*agents,*gains,*risks,(m,),*sorted(arcs),*windows]
    case=dest/(name+'.in')
    data=('\n'.join(' '.join(map(str,row)) for row in rows)+'\n').encode()
    case.write_bytes(data)
    ref=dest/(name+'.witness.out')
    ref.write_text(' '.join(str(x+1) for x in order)+'\n')
    return dict(name=name,sha256=hashlib.sha256(data).hexdigest(),witness=score(case,ref))

if __name__=='__main__':
    d=root/sys.argv[1];d.mkdir()
    results=[write(t,int(sys.argv[2]),d) for t in design]
    (d/'bank.json').write_text(json.dumps(results,indent=2))
    print(len(results),'generated')
