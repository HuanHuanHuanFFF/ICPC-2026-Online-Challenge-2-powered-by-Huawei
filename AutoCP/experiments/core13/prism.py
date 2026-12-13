"""Open-DAG transfer test for the final independent occupation-price study.
No solver or scores participate in generation. Each family has its own DAG,
role mix, position-free witness and costs. Two controls have no peak bonus."""
from probe import root
import json,random,hashlib,sys,math

def emit(folder,tag,seed,prob,mode):
    r=random.Random(f'prism:{seed}:{tag}')
    n=r.randrange(380,501)
    l0=r.randint(2500,165000)
    groups=r.randint(7,18)
    jobs=[]
    order=list(range(n));r.shuffle(order)
    source=[r.randrange(groups)for _ in order]
    target=[r.randrange(groups)for _ in order]
    skill=[r.random() for x in order]
    for x in range(n):
        o=r.randint(1500,28000)
        p=r.randint(350,8900)
        if mode==2:o=round(o*(.15+1.6*skill[x]))
        jobs.append((r.randint(15000,80000)/1000,o,p,r.randint(350,8900)))
    size=l0;cost=0
    for x in order:
        q,o,p,a=jobs[x]
        cost+=size*p+o*a
        size+=o
    m=r.randrange(12,112)
    edges=set()
    while len(edges)<m:
        a,b=sorted(r.sample(range(n),2))
        edges.add((order[a]+1,order[b]+1))
    data=[(n,l0,math.ceil(cost*(1.08+.32*r.random()))),*jobs]
    risk=[];count=0
    for i in range(n):
        s=[];v=[]
        for j in range(n):
            peak=r.random()<prob
            count+=peak and i!=j
            q=r.random();t=r.random()
            related=source[j]==target[i]
            if mode==0:x=.12+.32*q+.53*peak;z=.1+.56*t
            if mode==1:x=.16+.24*q+.16*related+.42*peak;z=.04+.45*t+.29*peak
            if mode==2:x=.18+.17*q+.15*skill[j]+.47*peak;z=.08+.75*t+.09*related
            if mode==3:x=.1+.88*q;z=.03+.57*t
            s.append(0 if i==j else round(x*100,3))
            v.append(0 if i==j else round(z,3))
        data.append(s);risk.append(v)
    data.extend([*risk,(len(edges),),*sorted(edges),*[(1,n)]*n])
    path=folder/f'{tag}-{seed}.in'
    payload=''.join(' '.join(map(str,line))+'\n'for line in data).encode()
    path.write_bytes(payload)
    return dict(name=path.name,witness_cost=cost,selected=count,sha256=hashlib.sha256(payload).hexdigest())

if __name__=='__main__':
    dest=root/sys.argv[1];dest.mkdir()
    records=[]
    for j,(tag,p,m) in enumerate([('reed',.005,0),('violet',.035,0),
                                 ('spray',.012,1),('ashore',.042,1),
                                 ('canopy',.025,2),('lethe',.007,2),
                                 ('pearl',0.,3),('dawn',0.,3)]):
        records.append(emit(dest,tag,int(sys.argv[2])+j,p,m))
    (dest/'bank.json').write_text(json.dumps(records,indent=2))
    print(dest.name,len(records))
