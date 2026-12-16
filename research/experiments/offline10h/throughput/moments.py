"""Exact statistics of the structurally feasible family. Indices are ranks in the old order."""
from itertools import product
from random import Random
from pathlib import Path
import json,csv,time,hashlib
def build(n,l,r,edges):
    out=[[] for _ in range(n+1)]
    pre=[[] for _ in range(n+1)]
    for x,y in edges:pre[y].append(x)
    for i in range(1,n+1):
        for u in pre[i]:out[u].append(i)
    at=[0]*(n+1);pos=[0]*(n+1);rows=[[] for _ in range(n+1)]
    for b in range(1,n):
        d=min(n-b,r[b]-b,out[b][0]-b-1 if out[b] else n)
        w=0;pos[0]=n
        while w<d and l[b+w+1]<b+w+1:
            w+=1;pos[w]=min(pos[w-1],b+w-l[b+w])
        for i in range(b,0,-1):
            if not w:break
            while at[i]<len(out[i]) and out[i][at[i]]<=b:at[i]+=1
            w=min(w,r[i]-i,out[i][at[i]]-b-1 if at[i]<len(out[i]) else n)
            while w>0 and pos[w]<b+1-i:w-=1
            if w:rows[b].append(w)
    return rows
def cumulative(q):
    s=[0]
    for x in q:s.append(s[-1]+x)
    return s
def tail(q):
    s=q[:]+[0]
    for i in range(len(q)-1,-1,-1):s[i]+=s[i+1]
    return s
def add(d,a,b,x):
    if a>b:return
    d[a]+=x;d[b+1]-=x
def caps(rows):
    # For fixed b and right length w, the allowed left cuts are [a_min,b-1].
    for b,q in enumerate(rows):
        j=len(q)
        if not j:continue
        for w in range(1,q[0]+1):
            while q[j-1]<w:j-=1
            yield b,w,b-j
def measure(n,l,r,edges,o,p,full=False):
    rows=build(n,l,r,edges)
    pairs=[[] for _ in range(n+1)]
    for b,q in enumerate(rows):
        for h,w in enumerate(q,1):pairs[b-h].append((b,b+w))
    f=[0]*(n+1);d=[0]*(n+2);current=0
    for a in range(n+1):
        current+=d[a];f[a]=(f[a-1] if a else 1)+current
        for b,e in pairs[a]:add(d,b+1,e,f[a])
    total=f[n];s=[0]*(n+1);S=[0]*(n+2);S[n]=s[n]=1
    for a in range(n-1,-1,-1):
        s[a]=s[a+1]+sum(S[b+1]-S[e+1] for b,e in pairs[a])
        S[a]=S[a+1]+s[a]
    assert s[0]==total
    O=cumulative(o)[1:];P=cumulative(p)[1:]
    T=tail([i*y for i,y in enumerate(s)]);U=tail([i*i*y for i,y in enumerate(s)])
    tO=tail([x*y for x,y in zip(O,s)]);tP=tail([x*y for x,y in zip(P,s)])
    delta=0;M1,M2,K1,K2,J,H=[[0]*(n+2) for _ in range(6)]
    for a,t in enumerate(pairs):
        for b,e in t:
            h=b-a
            m=S[b+1]-S[e+1];t1=T[b+1]-T[e+1];t2=U[b+1]-U[e+1]
            delta+=f[a]*((P[b]-P[a])*(tO[b+1]-tO[e+1]-O[b]*m)-(O[b]-O[a])*(tP[b+1]-tP[e+1]-P[b]*m))
            for x,c,z in [(M1,K1,-h),(M2,K2,h*h)]:
                add(c,b+1,e,f[a]*z)
                add(x,b+1,e,-f[a]*z*S[e+1])
            add(M1,a+1,b,f[a]*(t1-b*m));add(M2,a+1,b,f[a]*(t2-2*b*t1+b*b*m))
            add(J,a+1,b-1,f[a]*m);add(H,b+1,e-1,f[a]);add(J,b+1,e-1,-f[a]*S[e+1])
    def recover(x,c,u):
        t=z=0;ans=[]
        for j in range(1,n+1):
            t+=x[j];z+=c[j];ans.append(t+z*S[j+u])
        return ans
    mean=recover(M1,K1,0);second=recover(M2,K2,0)
    keep=recover(J,H,1)[:-1]
    single=[f[i-1]*s[i] for i in range(1,n+1)]
    assert sum(mean)==0 and all(x>=0 for x in second)
    assert sum(2*i*x+y for i,(x,y) in enumerate(zip(mean,second),1))==0
    assert all(0<=x<=total for x in keep+single)
    stay=[k+f[i-1]*s[i+1] for i,k in enumerate(keep,1)]
    info=dict(n=n,ways=total,rows=sum(map(len,rows)),first=sum(x[0] for x in rows if x),single=single,mean=mean,second=second,keep=stay,delta=delta)
    if not full:return info
    def mat():return [[0]*(n+2) for _ in range(n+2)]
    rank=mat();inv=mat();arc=mat()
    for i,mass in enumerate(single,1):rank[i][i]=mass
    # Each displacement gets a data-dependent multiplier and an additive constant.
    G=cumulative(f)
    for side in range(2):
        A=mat();C=mat()
        if side==0:
            for b,w,lo in caps(rows):
                add(A[w],lo+1,b,s[b+w]);add(C[w],lo+1,b,-s[b+w]*G[lo])
        else:
            for a,t in enumerate(pairs):
                for b,e in t:
                    h=b-a
                    add(A[h],b+1,e,f[a]);add(C[h],b+1,e,-f[a]*S[e+1])
        for d in range(1,n):
            u=v=0
            for j in range(1,n+1):
                u+=A[d][j];v+=C[d][j]
                if u or v:
                    dest=j-d if side else j+d
                    assert 1<=dest<=n
                    rank[j][dest]+=u*(S[j] if side else G[j])+v
    def rect(arr,i,j,m,q,w):
        arr[i][m]+=w;arr[j+1][m]-=w;arr[i][q+1]-=w;arr[j+1][q+1]+=w
    A=mat();C=mat()
    for a,t in enumerate(pairs):
        for b,e in t:
            rect(A,a+1,b,b+1,e,f[a]);rect(C,a+1,b,b+1,e,-f[a]*S[e+1])
    for i in range(1,n+1):
        for j in range(1,n+1):
            for z in (A,C):z[i][j]+=z[i-1][j]+z[i][j-1]-z[i-1][j-1]
            inv[i][j]=A[i][j]*S[j]+C[i][j]
    assert sum((o[j]*p[i]-o[i]*p[j])*inv[i][j] for i in range(1,n+1) for j in range(i+1,n+1))==delta
    A=mat()
    for a,t in enumerate(pairs):
        for b,e in t:add(A[a+1],b+1,e,1)
    for x in range(1,n+1):
        y=0
        for j in range(1,n+1):
            y+=A[x][j];arc[j][x]+=f[x-1]*s[j]*y
    for i,v in enumerate(keep,1):arc[i][i+1]+=v
    heads=[[(i+1,s[i+1])] if i<n else [] for i in range(n+1)]
    tails=[[(i,f[i-1])] if i else [] for i in range(n+1)]
    for b,w,lo in caps(rows):tails[b+w].append((b,G[b]-G[lo]))
    for a,t in enumerate(pairs):
        for b,e in t:heads[a].append((b+1,S[b+1]-S[e+1]))
    for i in range(1,n):
        assert sum(z for _,z in heads[i])==s[i] and sum(z for _,z in tails[i])==f[i]
        for x,r1 in tails[i]:
            for y,r2 in heads[i]:arc[x][y]+=r1*r2
    for i in range(1,n+1):
        assert all(x>=0 for x in rank[i]) and sum(rank[i])==sum(q[i] for q in rank)==total
        assert sum((j-i)*v for j,v in enumerate(rank[i]))==mean[i-1]
        assert sum((j-i)**2*v for j,v in enumerate(rank[i]))==second[i-1]
        assert sum(arc[i])+rank[i][n]==sum(q[i] for q in arc)+rank[i][1]==total
        if i<n:assert arc[i][i+1]==stay[i-1]
    return dict(info,rank=rank,arc=arc,inv=inv)
def small():
    rng=Random(94123);tested=0
    for j in range(440):
        n=2+j%8
        l=[0]+[rng.randint(1,i) if j%4 else 1 for i in range(1,n+1)]
        r=[0]+[rng.randint(i,n) if j%4 else n for i in range(1,n+1)]
        e=[(x,y) for x in range(1,n) for y in range(x+1,n+1) if rng.randrange(10)==0]
        o=[0]+[rng.randrange(50001) for _ in range(n)];p=[0]+[rng.randrange(1,10001) for _ in range(n)]
        a=measure(n,l,r,e,o,p,True)
        rank=[[0]*(n+2) for _ in range(n+2)];inv=[[0]*(n+2) for _ in range(n+2)];arc=[[0]*(n+2) for _ in range(n+2)]
        found=set();fee=0
        def cost(z):return sum(o[x]*p[y] for i,x in enumerate(z) for y in z[i+1:])
        def walk(q):
            nonlocal fee
            i=len(q)
            if i<n:
                walk(q+[i+1])
                for b in range(i+1,n):
                    for d in range(b+1,n+1):walk(q+list(range(b+1,d+1))+list(range(i+1,b+1)))
                return
            v=[0]*(n+1)
            for i,x in enumerate(q,1):
                if not l[x]<=i<=r[x]:return
                v[x]=i
            if any(v[x]>=v[y] for x,y in e):return
            assert tuple(q) not in found;found.add(tuple(q))
            fee+=cost(q)
            for i in range(1,n+1):
                rank[i][v[i]]+=1
                for j in range(i+1,n+1):inv[i][j]+=v[i]>v[j]
            for i,j in zip(q,q[1:]):arc[i][j]+=1
        walk([])
        assert (rank,inv,arc)==(a['rank'],a['inv'],a['arc'])
        assert len(found)==a['ways'] and fee-len(found)*cost(list(range(1,n+1)))==a['delta']
        tested+=len(found)
    return tested
def run():
    start=time.process_time()
    print('small',small(),flush=True)
    folder=Path(__file__).resolve().parent;cache=folder.parents[3]/'build/cf2291/offline5h'
    result=[]
    for f in sorted((cache/'runs/ref').glob('dev0-*__AL262__5__7189214737.json')):
        j=json.loads(f.read_text());case=j['case'];data=(cache/'cases'/(case+'.in')).read_bytes()
        assert hashlib.sha256(data).hexdigest()==j['input_sha']
        t=data.split();n=int(t[0]);idx=3+4*n+2*n*n;m=int(t[idx]);idx+=1
        z=[None]+j['order'];where={x:i for i,x in enumerate(z)}
        edges=[(where[int(t[idx+2*i])],where[int(t[idx+2*i+1])]) for i in range(m)]
        idx+=2*m
        l=[0]+[int(t[idx+2*x-2]) for x in z[1:]];r=[0]+[int(t[idx+2*x-1]) for x in z[1:]]
        o=[0]+[int(t[3+4*x-3]) for x in z[1:]];p=[0]+[int(t[3+4*x-2]) for x in z[1:]]
        full=case[5:] in ['chains8480','tight465','dense480']
        a=measure(n,l,r,edges,o,p,full)
        h=a['ways']
        result.append(dict(case=case,ways=h,rows=a['rows'],first=a['first'],mean_stay=sum(a['keep'])/((n-1)*h),
                             fixed=sum(a['single'])/(n*h),rms=(sum(a['second'])/(n*h))**.5,expected_dc=a['delta']/h,full=full))
    assert len(result)==16
    with (folder/'moments.csv').open('w',newline='') as f:
        x=csv.DictWriter(f,fieldnames=list(result[0]),lineterminator='\n')
        x.writeheader();x.writerows(result)
    print('graphs',len(result),'CPU',time.process_time()-start)
if __name__=='__main__':run()
