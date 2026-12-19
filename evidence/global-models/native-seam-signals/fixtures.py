#!/usr/bin/env python3
"""Native CF2291A input and checks for a duplex-seam witness; no hidden inputs."""
import argparse,io,random,hashlib,gzip,json,subprocess,sys
from pathlib import Path
H=Path(__file__).resolve().parent
def h(b):return hashlib.sha256(b).hexdigest()
def write_in(j,inn,win,arc,S,R,L,B):
    n=len(j)
    def dec(v):return f'{v//1000}.{v%1000:03d}'.rstrip('0').rstrip('.')
    print(n,L,B,file=inn)
    for quality,o,p,q in j:print(dec(quality),o,p,q,file=inn)
    for M in (S,R):
        for row in M:print(*map(dec,row),file=inn)
    print(len(arc),file=inn)
    for i,k in sorted(arc):print(i+1,k+1,file=inn)
    for lo,hi in win:print(lo+1,hi+1,file=inn)
def fee(j,w,L):
    z=0
    for x in w:
        _,o,p,q=j[x];z+=p*L+o*q;L+=o
    return z
def witness():
    n=500;d=173;D=[17,21,28,34,39,47,55,63,72];K=len(D)
    A=D;Rpos=[x+d for x in D];L=200000
    j=[(10000,14,100,4) for _ in range(n)];w=[(i,i)for i in range(n)]
    arcs=[];S=[[0]*n for _ in range(n)];R=[[0]*n for _ in range(n)]
    for z,(p,q) in enumerate(zip(A,Rpos)):
        j[p]=(10000,10,100,4);j[q]=(10000,20,95-z,4)
        w[p]=w[q]=(p,q)
        if z:arcs.extend([(A[z-1],p),(Rpos[z-1],q)])
        if 2<=z<K-2:S[q][p+1]=S[p][q+1]=100000
    old=list(range(n));new=old.copy()
    for p,q in zip(A,Rpos):new[p],new[q]=new[q],new[p]
    base=fee(j,old,L);C=fee(j,new,L);single=0
    for p,q in zip(A,Rpos):
        x=old.copy();x[p],x[q]=x[q],x[p];single+=fee(j,x,L)-base
    b=io.StringIO();write_in(j,b,w,arcs,S,R,L,C)
    return b.getvalue().encode(),old,new,dict(n=n,d=d,dates=A,base_fee=base,joint_fee=C,budget=C,naive_unary_fee=base+single,true_interaction=C-base-single)
def small(sd):
    r=random.Random(sd);n=r.randint(6,15);L=r.randint(1,200000)
    seq=list(range(n));r.shuffle(seq)
    j=[(r.choice([0,r.randrange(100001)]),r.randint(0,50000),r.randint(1,10000),r.randint(1,10000)) for _ in seq]
    W=[None]*n;edges=[];S=[[r.randrange(100001) for _ in seq]for _ in seq];R=[[r.randrange(1001) for _ in seq] for _ in seq]
    for i,x in enumerate(seq):
        W[x]=(r.randrange(i+1),r.randrange(i,n)) if r.random()<.5 else (0,n-1)
        if r.random()<.08:W[x]=(i,i)
        for y in seq[i+1:]:
            if r.random()<r.choice([.04,.22]):edges.append((x,y))
    C=fee(j,seq,L);B=C+r.choice([0,1,r.randrange(C//2+1)])
    out=io.StringIO();write_in(j,out,W,edges,S,R,L,B)
    return out.getvalue().encode(),seq
def order_bytes(z):return (' '.join(str(x+1)for x in z)+'\n').encode()
def main():
    a=argparse.ArgumentParser();a.add_argument('kind',choices=['witness','audit']);a.add_argument('--binary',type=Path);a.add_argument('--tmp',type=Path,required=True);a.add_argument('--count',type=int,default=80);args=a.parse_args();args.tmp.mkdir(exist_ok=True,parents=True)
    if args.kind=='witness':
        b,root,w,details=witness();(args.tmp/'input.in').write_bytes(b);(args.tmp/'identity.out').write_bytes(order_bytes(root));(args.tmp/'joint.out').write_bytes(order_bytes(w));print(json.dumps(details|{'input_sha256':h(b),'root_sha256':h(order_bytes(root)),'joint_sha256':h(order_bytes(w))},sort_keys=True));return
    rows=[];bin=args.binary.resolve();p=args.tmp/'audit-root.ord'
    for sd in range(args.count):
        b,root=small(61034400+sd);p.write_bytes(order_bytes(root));z=subprocess.run([bin,'--root',p,'--audit'],input=b,stdout=subprocess.PIPE,stderr=subprocess.PIPE);assert z.returncode==0 and not z.stdout,(sd,z.stderr)
        rows.append({'seed':61034400+sd,'input_sha256':h(b),'n':len(root),**json.loads(z.stderr)})
    print(json.dumps({'mode':'brute original permutation vs dense and sparse mask compression','cases':len(rows),'totals':{k:sum(x[k] for x in rows)for k in ('masks','geometry','budget_legal','bad_feasible_closure')},'raw':rows},sort_keys=True,indent=1))
if __name__=='__main__':main()
