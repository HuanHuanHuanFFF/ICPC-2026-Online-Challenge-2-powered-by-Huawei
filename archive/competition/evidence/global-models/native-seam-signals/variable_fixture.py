#!/usr/bin/env python3
"""Handdesigned differential witness separating all equal-offset folds from ordered unequal-offset recruitment."""
import argparse,io,json,itertools,hashlib,math,subprocess,sys
from pathlib import Path
from fixtures import write_in,order_bytes,fee
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
a=argparse.ArgumentParser();a.add_argument('--tmp',required=True,type=Path);a.add_argument('--cones',type=Path,required=True);a.add_argument('--bound',type=Path,required=True);a=a.parse_args()
a.tmp.mkdir(exist_ok=True,parents=True);n=500;A=[18,22,29,30,41,51,60,71,80];B=[190,196,202,208,218,229,240,251,262];sz=len(A);old=list(range(n));new=old.copy();J=[(10000,14,100,4)for _ in old];W=[(i,i)for i in old];S=[[0]*n for _ in old];R=[[0]*n for _ in old];D=[];L=200000
for k,(u,v)in enumerate(zip(A,B)):
    J[u]=(10000,10,100,4);J[v]=(10000,20,95-k,4);W[u]=W[v]=(u,v);new[u],new[v]=new[v],new[u]
    if k:D.extend([(A[k-1],u),(B[k-1],v)])
    if 2<=k<sz-2:
        S[u][v+1]=100000
        if u+1 not in A:S[v][u+1]=100000
S[B[2]][B[3]]=100000 # Only adjacent vacant physical slots are A_2,A_3. The input-native new interior arc is absent from the seed.
budget=fee(J,new,L);s=io.StringIO();write_in(J,s,W,D,S,R,L,budget);raw=s.getvalue().encode();inp=a.tmp/'variable.in';inp.write_bytes(raw)
rootp=a.tmp/'variable-root.ord';rootp.write_bytes(order_bytes(old));zed=subprocess.run([a.cones.resolve()],input=raw,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True);(a.tmp/'variable-blind.ord').write_bytes(zed.stdout);assert zed.stdout==order_bytes(new)
ro=json.loads(subprocess.run([a.bound.resolve(),'--root',rootp,'--split'],input=raw,stdout=subprocess.PIPE,check=True).stdout)
assert int(ro['full_numerator_upper_twice'])==0
I=Instance.read(inp);orig=I.judge(rootp,True);blind=I.judge(zed.stdout,True);cols=A+B;orderidx={x:z for z,x in enumerate(cols)};flag=set(cols)
fix=sum(L*p+o*q for _,o,p,q in J);fo=[0]*(n+1);fp=[0]*(n+1)
for t in range(n):
    _,o,p,_=J[t];fo[t+1]=fo[t];fp[t+1]=fp[t]
    if t not in flag:fix+=fo[t]*p;fo[t+1]+=o;fp[t+1]+=p
affected=[(i,i+1)for i in range(n-1)if i in flag or i+1 in flag];assert all(S[x][y]==0 for x in range(n)if x not in flag for y in range(n))
def tab(seq):
    po=0;c=fix;at=dict(zip(cols,seq));g=0
    for t,z in zip(cols,seq):
        _,o,p,_=J[z];c+=(fo[t]+po)*p+o*(fp[-1]-fp[t+1]);po+=o
    for x,y in affected:g+=S[at.get(x,x)][at.get(y,y)]
    return c,g
def swaps(seq):
    seen=set();ct=0
    for z in range(len(seq)):
        if z in seen:continue
        ct-=1
        while z not in seen:ct+=1;seen.add(z);z=orderidx[seq[z]]
    return ct
def isfold(seq):
    moved=[i for i,z in enumerate(seq)if z!=cols[i]]
    if not moved:return True
    if any(seq[orderidx[seq[i]]]!=cols[i]for i in moved):return False
    pairs=[(cols[i],seq[i])for i in moved if cols[i]<seq[i]];ds={y-x for x,y in pairs}
    return len(ds)==1 and max(x for x,y in pairs)-min(x for x,y in pairs)<=next(iter(ds))-2
max_eq=-1;max_all=-1;bseq=None;mindist=999;ok=0;eq=0;Q=sum(j[0]for j in J);den=Q+100000*(n-1)
for setL in itertools.combinations(range(2*sz),sz):
    ids=set(setL);la=iter(A);rb=iter(B);seq=[next(la)if x in ids else next(rb)for x in range(2*sz)]
    if any(not W[z][0]<=t<=W[z][1]for z,t in zip(seq,cols)):continue
    c,g=tab(seq)
    if c>budget:continue
    ok+=1;sc=100*(Q+g)/den*math.exp(-c/budget)
    if sc>float(orig['score'])+1e-12:mindist=min(mindist,swaps(seq))
    if isfold(seq):eq+=1;max_eq=max(max_eq,sc)
    if sc>max_all:max_all=sc;bseq=seq
gw=old[:]
for x,t in zip(bseq,cols):gw[t]=x
gbo=I.judge(order_bytes(gw),True);assert abs(float(gbo['score'])-max_all)<1e-12 and abs(max_eq-float(orig['score']))<1e-12
print(json.dumps(dict(input_sha256=hashlib.sha256(raw).hexdigest(),A=A,B=B,true_global=gbo,global_orders_covered=math.comb(2*sz,sz),global_legal=ok,full_equal_d_orders_legal=eq,full_equal_d_best=max_eq,equal_d_integer_upper=ro,blind=blind,root=orig,minimum_arbitrary_swaps_for_gain=mindist,solver_log=json.loads(zed.stderr),new_internal_arc_original_ids_1based=[B[2]+1,B[3]+1]),sort_keys=True,indent=1))
