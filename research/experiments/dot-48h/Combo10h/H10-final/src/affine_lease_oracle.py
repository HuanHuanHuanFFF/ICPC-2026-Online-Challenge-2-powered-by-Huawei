"""Independently exhaust selections and test the real C++ affine assignment and residual."""
from pathlib import Path
import itertools,random,math,json,sys,subprocess
sys.path.insert(0,'bench_evidence')
from judge import Instance
d=Path('evidence/affine-lease-proof');d.mkdir(exist_ok=True,parents=True)
R=random.Random(9881964019)
word=lambda q:' '.join(map(str,q))
def graph(f,n,B,vec,E,Risk,A,W):
    vals=[(n,1,B)]+vec+E+Risk+[(len(A),)]+A+W
    f.write_text('\n'.join(map(word,vals))+'\n')
    return Instance(f)
def testfile(f,I,a,slots,mode):
    recipe=f'{word(a)}\n{len(slots)} {mode if mode>=0 else 9}\n{word(slots)}\n'.encode()
    out=subprocess.run(['bin/affinelease-replay'],input=f.read_bytes()+recipe,capture_output=True,check=True,timeout=4)
    seq=list(map(int,out.stdout.split()));q=I.judge(out.stdout)
    yes,L,U,gr,ex,shape=map(int,out.stderr.decode().split()[1:])
    assert yes and q['valid'],(f,mode,yes,q,out.stderr)
    return seq,q,L,U,gr,ex,shape
def cost(x,v):
    L=1;c=0
    for k in x:
       _,o,p,q=v[k-1];c+=L*p+q*o;L+=o
    return c
def vpair(vec,x,y):
    _,O,p,_=vec[x-1];_,L,q,_=vec[y-1]
    return O*q-L*p
def assign(a,positions,perm):
    out=list(a)
    for j,x in zip(positions,perm):out[j-1]=x
    return out
def audit_roles(a,w,slots,vec):
    P={x:i for i,x in enumerate(a,1)};N={x:i for i,x in enumerate(w,1)}
    moves=[a[i-1]for i in slots];m=set(moves)
    u={x:vpair(vec,x,moves[0])for x in moves}
    outside=lambda x,pos:sum(
       (vec[z-1][1]*vec[x-1][2])if pos>i else (vec[x-1][1]*vec[z-1][2])
       for i,z in enumerate(a,1)if z not in m)
    linear=sum(outside(x,N[x])-outside(x,P[x])-(slots.index(N[x])-slots.index(P[x]))*u[x]for x in moves)
    invert=lambda x,y:N[x]>N[y]
    residual=sum(-vpair(vec,x,y)+u[x]-u[y] for x,y in itertools.combinations(moves,2)if invert(x,y))
    assert cost(w,vec)-cost(a,vec)==linear+residual
    return residual
proof=dict(collinear_scopes=0,other_scopes=0,profiles=0,geometry_legal=0,fee_bound_valid=0,exact_affine_decodes=0,approx_decodes=0)
for trial in range(260):
    k=R.randrange(2,8);n=2*k+1;a=list(range(1,n+1));slots=list(range(2,n,2));M=set(slots)
    style=trial%4
    v=[]
    for x in a:
       p=R.randrange(1,6500)
       if x in M:
          O=R.randrange(50001)if style==3 else (4500 if style==0 else (50000-5*p if style==1 else (4*p+19)))
          if style==0 and trial%8==0:p=700
       else:O=R.randrange(50001)
       v.append((R.randrange(0,101),O,p,R.randrange(1,9000)))
    A=[];W=[]
    tags={x:R.randrange(2)for x in a if x not in M}
    for x in a:
       if x not in M:W.append((x,x))
       else:
          W.append((R.randrange(1,x+1),R.randrange(x,n+1)))
          prev=[i for i in a[:x-1]if i not in M and tags[i]==0]
          after=[i for i in a[x:]if i not in M and tags[i]==1]
          if prev and R.random()<.4:A.append((R.choice(prev),x))
          if after and R.random()<.4:A.append((x,R.choice(after)))
    E=[[R.randrange(101)for x in a]for y in a]
    RR=[[f'{R.randrange(1001)/1000:.3f}'for x in a]for y in a]
    B=10**13;f=d/'last.in';I=graph(f,n,B,v,E,RR,A,W)
    original=I.judge(word(a).encode());assert original['valid']
    mode=0 if trial%3==0 else (1+trial%4)
    S,got,L,U,_,_,_=testfile(f,I,a,slots,mode)
    pfs=[]
    for p in itertools.permutations(slots):
        h=assign(a,slots,p)
        q=I.judge(word(h).encode())
        proof['profiles']+=1
        if q['valid']:
           proof['geometry_legal']+=1
           rr=audit_roles(a,h,slots,v)
           assert L<=rr<=U,(trial,rr,L,U)
           proof['fee_bound_valid']+=1
           pfs.append(q)
    if style!=3:
       assert L==U==0
       proof['collinear_scopes']+=1
       if mode==0:fun=lambda q:-q['cost']
       else:fun=lambda q:q['quality_milli']-original['quality_milli']*(.000002*q['risk_milli']+[0,.31,1.,3.1,11.][mode]*q['cost']/B)
       assert abs(fun(got)-max(map(fun,pfs)))<8e-6,(trial,mode,got,pfs)
       proof['exact_affine_decodes']+=1
    else:
       proof['other_scopes']+=1
       proof['approx_decodes']+=1
# Larger case: non-proportional affine line O=3p+7; thirteen freely assignable, spaced slots.
n=68;a=list(range(1,n+1));P=list(range(3,64,5));k=len(P);assert k==13
v=[(1,30007,10000,1)if x not in P else (1,3*(101+len(P)-1-P.index(x))+7,101+len(P)-1-P.index(x),1)for x in a]
rots=[assign(a,P,P[1:]+P[:1]),assign(a,P,P[-1:]+P[:-1])]
target=max(rots,key=lambda q:cost(q,v));B=cost(target,v);assert cost(a,v)<=B
bestEdges=set(zip(target,target[1:]));oldEdges=set(zip(a,a[1:]))
G=[[100 if (x,y)in bestEdges else 94 if (x,y)in oldEdges else 0 for y in a]for x in a]
W=[(min(P),max(P))if x in P else (x,x)for x in a]
f=d/'thirteen-affine.in';I=graph(f,n,B,v,G,[[0]*n for _ in a],[],W)
original=I.judge(word(a).encode());expected=I.judge(word(target).encode())
assert original['valid']and expected['valid']and expected['cost']==B
fixed=testfile(f,I,a,P,-1)
blind=testfile(f,I,a,[],-1)
assert fixed[0]==target and blind[0]==target and fixed[2]==fixed[3]==0
# Because true cost is unary, this separate min-cost assignment provides exact Cmin.
cheapest=testfile(f,I,a,P,0)[1]['cost']
assert math.log(expected['quality_milli']/(expected['quality_milli']-6000))>(B-cheapest)/B
delta=expected['score']-original['score']
proof.update(wide=dict(n=n,free=k,Cmin=cheapest,old=original,target=expected,raw_gain=delta,
    closest_nonbest_margin=math.log(expected['quality_milli']/(expected['quality_milli']-6000))-(B-cheapest)/B,
    fixed_stats=list(fixed[2:]),blind_stats=list(blind[2:]),proven_true_optimum=True),
    scope='arbitrary assignment of chosen nonadjacent antichain slots; fixed affine objectives, true nonlinear proof only for the separately certified witness')
(d/'summary.json').write_text(json.dumps(proof,indent=2)+'\n')
print(json.dumps(proof),flush=True)
