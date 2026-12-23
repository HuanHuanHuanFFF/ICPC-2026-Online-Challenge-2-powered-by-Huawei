#!/usr/bin/env python3
"""3-rail score barrier against all products of disjoint transpositions; independent ground truth from 3 short chains."""
from pathlib import Path
import argparse,io,itertools,json,math,hashlib,subprocess,sys
from fixtures import write_in,order_bytes,fee
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
p=argparse.ArgumentParser();p.add_argument('--binary',type=Path,required=True);p.add_argument('--tmp',type=Path,required=True);a=p.parse_args();a.tmp.mkdir(exist_ok=True,parents=True);n=500;L=200000
rows=[[18,29,45,62],[175,190,207,222],[365,381,400,424]];A,B,C=rows;active=A+B+C;K=len(A);inv={x:i for i,x in enumerate(active)};fixed=set(range(n))-set(active);J=[(1000,15,100,4)for _ in range(n)];W=[(i,i)for i in range(n)];D=[];S=[[0]*n for _ in range(n)];R=[[0]*n for _ in range(n)];root=list(range(n));target=root[:]
for r,row in enumerate(rows):
    for s,u in enumerate(row):
        dest=rows[(r+1)%3][s]
        o,pr=[(0,80),(15,100),(40,90)][r];J[u]=(1000,o,pr,4);W[u]=(0,n-1)
        if s:D.append((row[s-1],u))
        S[u][u+1]=60000;S[u][dest+1]=100000;target[dest]=u
Bcap=fee(J,target,L);b=io.StringIO();write_in(J,b,W,D,S,R,L,Bcap);raw=b.getvalue().encode();ip=a.tmp/'tri-witness.in';ip.write_bytes(raw);rootp=a.tmp/'tri-witness-root.ord';rootp.write_bytes(order_bytes(root));I=Instance.read(ip)
z=subprocess.run([a.binary.resolve()],input=raw,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True);(a.tmp/'tri-witness-blind.ord').write_bytes(z.stdout)
old=I.judge(rootp,True);neo=I.judge(z.stdout,True);tar=I.judge(order_bytes(target),True);assert neo['legal'] and z.stdout==order_bytes(target),(neo,json.loads(z.stderr))
base=sum(L*p+o*q for _,o,p,q in J);o0=[0]*(n+1);p0=[0]*(n+1)
for i in range(n):
    o0[i+1]=o0[i];p0[i+1]=p0[i]
    if i in fixed:
        _,o,p,_=J[i];base+=o0[i]*p;o0[i+1]+=o;p0[i+1]+=p
Q=sum(t[0]for t in J);den=Q+100000*(n-1)
def comp(seq):
    g=0;c=base;u=0
    for t,x in zip(active,seq):
        _,o,p,_=J[x];c+=(o0[t]+u)*p+(p0[-1]-p0[t+1])*o;u+=o;g+=S[x][t+1]
    return c,g
minswap=99;maxall=(-1,None);maxinvol=-1;valid=0;invol=0;count=0;minC=10**40;maxG=0
for left in itertools.combinations(range(3*K),K):
    left=set(left);rest=[j for j in range(3*K)if j not in left]
    for middle in itertools.combinations(rest,K):
        mids=set(middle);inds=[0,0,0];seq=[]
        for j in range(3*K):
            r=0 if j in left else 1 if j in mids else 2;seq.append(rows[r][inds[r]]);inds[r]+=1
        c,g=comp(seq);count+=1;minC=min(minC,c);maxG=max(maxG,g)
        if c>Bcap:continue
        valid+=1;sc=100*(Q+g)/den*math.exp(-c/Bcap)
        if all(seq[inv[seq[i]]]==active[i]for i in range(len(active))):invol+=1;maxinvol=max(maxinvol,sc)
        if sc>maxall[0]:maxall=(sc,seq)
        if sc>float(old['score'])+1e-12:
            seen=set();moves=0
            for i in range(3*K):
                if i in seen:continue
                moves-=1
                while i not in seen:seen.add(i);moves+=1;i=inv[seq[i]]
            minswap=min(minswap,moves)
assert maxall[1]==[target[t]for t in active]and abs(maxinvol-float(old['score']))<1e-12 and minC==old['C']
print(json.dumps(dict(input_sha=hashlib.sha256(raw).hexdigest(),dates=rows,all_full_orders=count,hard_legal=valid,involutive_orders=invol,best_involutive_score=maxinvol,global_min_C=minC,global_max_Gm=maxG,minimum_transpositions_for_any_gain=minswap,old=old,blind=neo,actual_global_optimum=tar,solver=json.loads(z.stderr),separation='every disjoint-transposition involution over original names, not only 2-rail switches'),indent=1,sort_keys=True))
