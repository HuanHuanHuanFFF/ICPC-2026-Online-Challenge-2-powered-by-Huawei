# Extract from original local test_v4.py (source hash in PLAN.md).
import random, math

def family(kind, sn):
    n,m,w,factor = {
        'mix': (450,700,150,1.10),
        'wide':(500,40,500,1.12),
        'dense':(400,3700,400,1.12),
        'small':(140,300,12,1.03),
        'cluster':(480,800,100,1.10),
        'chains':(330,0,330,1.15),
        'risk':(490,400,65,1.07),
        'cost':(430,220,430,0.79),
        'tight':(500,1350,27,1.05),
        'sparse':(350,480,60,1.16),
        'corr':(420,360,90,1.10),
        'fixed':(300,300,19,1.12),
    }[kind]
    r=random.Random(sn)
    L=r.randint(1000,150000)
    order=list(range(n))
    r.shuffle(order)
    cls=[r.randrange(10) for _ in order]
    target=[r.randrange(10) for _ in order]
    pos=[0]*n
    agents=[(r.randrange(15000,90001)/1000, r.randint(200,30000), r.randint(200,8400),r.randint(200,9300)) for _ in order]
    edges=set()
    if kind=='chains':
        edges.update((order[i]+1,order[i+12]+1) for i in range(n-12))
    else:
        while len(edges)<m:
            a,b=sorted(r.sample(range(n),2))
            edges.add((order[a]+1,order[b]+1))
    c=L
    cost=0
    intervals=[None]*n
    for k,i in enumerate(order,1):
        pos[i]=k
        _,o,pin,pout=agents[i]
        cost+=c*pin+o*pout
        c+=o
        if kind=='fixed' and r.random()<0.17: intervals[i]=(k,k)
        elif w==n or (kind in ('mix','risk','corr') and r.random()<0.3):intervals[i]=(1,n)
        else: intervals[i]=(max(k-r.randint(w//3,w),1),min(k+r.randint(w//3,w),n))
    if kind=='cost':
        # Keep a feasible witness on the budget-sensitive DAG.
        partial=[0]*n
        for u,v in edges: partial[v-1]+=1
        used=set()
        c=L
        cheap=0
        while len(used)<n:
            x=min((i for i in order if i not in used and not partial[i]),key=lambda i:agents[i][1]/agents[i][2])
            used.add(x)
            _,o,pin,pout=agents[x]
            cheap+=c*pin+o*pout
            c+=o
            for u,v in edges:
                if u-1==x:partial[v-1]-=1
        cost=max(math.ceil(cheap*1.04),math.ceil(cost*factor))
    else:cost=math.ceil(cost*factor)
    rows=[[n,L,cost],*agents]
    gains=[]
    risks=[]
    for i in range(n):
        sg=[];sr=[]
        for j in range(n):
            g,e=r.random(),r.random()
            if kind=='cluster':
                g=0.23+0.49*g+0.28*(target[i]==cls[j])
                e=.3*e+.3*(1-g)+.08
            elif kind=='risk':g=.5+.2*g
            elif kind=='sparse':
                g=.35*g+.62*(r.random()<.042)
                e=.6*e
            elif kind=='corr':
                h=.9*math.exp(-abs(pos[j]-pos[i]-1)/25)+.1*(target[i]==cls[j])
                g=.43*g+.51*h
                e=.4*e+.2*(1-h)
            elif kind!='dense':e*=.55
            sg.append(round(g*100,3) if i!=j else 0)
            sr.append(round(e,3) if i!=j else 0)
        gains.append(sg);risks.append(sr)
    rows.extend([*gains,*risks,[len(edges)],*sorted(edges),*intervals])
    return '\n'.join(' '.join(map(str,row)) for row in rows)+'\n'

names='mix wide dense small cluster chains risk cost tight sparse corr fixed'.split()
