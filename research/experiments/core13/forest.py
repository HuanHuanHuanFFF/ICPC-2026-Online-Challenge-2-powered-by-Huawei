"""Independent synthetic season for out-of-family transfer.
Each instance has its own latent topology and material flow. The witness
is used for meeting all constraints and setting B, never for guessing
any official family. No solver output enters the generation process."""
from probe import root
import json,math,random,hashlib,sys

# n, nominal width in strands, skip-edge count, window radius, pins,
# role strength, raw noise strength, input/output heterogeneity, witness ratio
styles={
    'cedar':  (481,  0,  32,481,0., .45,.53,.60,1.29),
    'pine':   (500, 43,  15,500,0., .15,.85,1.1,1.02),
    'spruce': (467, 11,  80,143,0., .73,.25,1.3,1.10),
    'elm':    (419,  0,1227,180,0., .64,.36,.55,1.04),
    'beech':  (495,  0, 259,384,0., .36,.64,1.4,1.10),
    'ash':    (443,  0, 786, 71,.08,.52,.46,.65,1.05),
    'oak':    (338, 33,  41, 34,0., .81,.14,.70,1.02),
    'willow': (500,  0,  18,500,0., .77,.21,1.6,1.11),
    'larch':  (500,  0,4200,250,0., .31,.65,.96,1.06),
    'maple':  (351,  0, 122,205,0., .13,.86,1.1,1.03),
    'birch':  (407,  0, 527, 67,0., .42,.55,1.6,1.04),
    'fir':    (317,  0,   0,317,0., .84,.16,.38,1.41)
}
def gen(d,tag,seed):
    n,c,m,w,pin,role,scatter,sigma,ratio=styles[tag]
    rnd=random.Random(f'forest-1:{tag}:{seed}')
    u=rnd.random;r=rnd.randrange
    order=list(range(n));rnd.shuffle(order)
    groups=r(5,28)
    enter=[r(groups)for _ in order]
    exit=[r(groups)for _ in order]
    preferred=[[u()for j in range(groups)]for i in range(groups)]
    initial=r(1,200001)
    path=[0]*n
    size=initial;cost=0;cost0=0
    wires=[[]for _ in range(c)]
    jobs=[None]*n;timing=[None]*n
    def integer(center,shift,maxv):
        return max(1,min(maxv,int(center*math.exp(rnd.gauss(shift,sigma)))))
    for i,x in enumerate(order):
        path[x]=i
        dx=(exit[x]-.5*groups)/groups
        dy=(enter[x]-.5*groups)/groups
        a=integer(9300,dx,50000);b=integer(2950,-dy,10000)
        if (tag in ('elm','willow') and u()<.12):a=0
        k=r(1,10001)
        jobs[x]=(round(24+67*u(),3),a,b,k)
        cost+=size*b+a*k;size+=a;cost0+=initial*b+a*k
        if c:wires[r(c)].append(x)
        if u()<pin:timing[x]=(i+1,i+1)
        elif w==n or u()<.17:timing[x]=(1,n)
        else:timing[x]=(max(1,i+1-r(1,w)),min(n,i+1+r(1,w)))
    edges=set()
    for wire in wires:edges.update(zip(wire,wire[1:]))
    target=len(edges)+m
    while len(edges)<target:
        if u()<.55:
            i=r(n-1);j=r(i+1,min(n,i+1+r(3,90)))
        else:i,j=sorted(rnd.sample(range(n),2))
        edges.add((order[i],order[j]))
    gains=[];risks=[]
    for x in range(n):
        sx=[];rx=[]
        for y in range(n):
            q=preferred[exit[x]][enter[y]]
            if tag in ('willow','elm','cedar','ash'):q=.6*(exit[x]==enter[y])+.4*q
            if tag in ('spruce','larch','oak'):q=.63*q+.37*math.exp(-abs(path[x]+1-path[y])/42)
            if tag=='fir':q=(int(q*6)+.5)/6
            t,p=u(),u()
            g=role*q+scatter*t
            if tag in ('maple','willow','birch'):v=.26*t+.74*p
            elif tag in ('larch','fir','beech'):v=.42*(1.-q)+.58*p
            else:v=.65*p+.15*preferred[enter[y]][exit[x]]
            sx.append(0 if x==y else round(100*g,3))
            rx.append(0 if x==y else round(v,3))
        gains.append(sx);risks.append(rx)
    cap=math.ceil(ratio*cost)
    assert cost0<=cost<=cap<=10**15 and target<=5000
    rows=[(n,initial,cap),*jobs,*gains,*risks,(len(edges),),*((x+1,y+1)for x,y in sorted(edges)),*timing]
    text=('\n'.join(' '.join(map(str,row))for row in rows)+'\n').encode()
    path=d/f'{tag}-{seed}.in';path.write_bytes(text)
    return dict(name=path.name,witness_cost=cost,sha256=hashlib.sha256(text).hexdigest())

if __name__=='__main__':
    d=root/sys.argv[1];d.mkdir()
    items=[gen(d,key,int(sys.argv[2]))for key in styles]
    (d/'bank.json').write_text(json.dumps(items,indent=2))
    print(len(items),d.name)
