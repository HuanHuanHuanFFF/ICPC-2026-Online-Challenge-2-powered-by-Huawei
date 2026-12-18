"""Independent enumerator for three chronological tracks around two nested novel prefixes."""
from pathlib import Path
import sys,subprocess,random,json,itertools
sys.path.insert(0,'bench_evidence')
from judge import Instance
d=Path('evidence/nested-envelope-proof');d.mkdir(parents=True,exist_ok=True)
R=random.Random(13892251662)
word=lambda z:' '.join(map(str,z))
def inter(U):
 if not any(U):yield [];return
 for j in range(3):
    if U[j]:
       D=U[:];D[j]=D[j][1:]
       for s in inter(D):yield [U[j][0],*s]
def cost(V,w):
 O=1;s=0
 for x in w:
    _,o,p,q=V[x-1];s+=O*p+o*q;O+=o
 return s
def write(name,V,D,W,G,Ri,B):
 n=len(V);f=d/(name+'.in')
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(D),),*D,*W]))+'\n')
 return f,Instance(f)
def solve(f,I,a,params):
 z=subprocess.run(['bin/nestedenvelope-replay'],input=f.read_text()+word(a)+'\n'+params.split(maxsplit=1)[1],text=True,capture_output=True,check=True,timeout=8)
 values=I.judge(z.stdout.encode());assert values['valid']
 r=z.stderr.split('NESTSELECT ')[1].split();return list(map(int,z.stdout.split())),values,[int(x)for x in r],z.stderr.strip()
cases=[]
for t in range(240):
 n=R.randrange(8,14);a=list(range(1,n+1));R.shuffle(a);p=R.randrange(2,n-3);q=R.randrange(p+2,n-1)
 base=[set(a[:p]),set(a[:q])];tabs=[a[:p],a[p:q],a[q:]]
 ref=a[:];R.shuffle(ref)
 L,H=set(ref[:p]),set(ref[:q])
 if L==base[0]or H==base[1]:continue
 cohorts=[[ [x for x in tab if x in C]for tab in tabs]for C in [L,H-L,set(a)-H]]
 domains=[list(inter(U)) for U in cohorts]
 b=sum((R.choice(v)for v in domains),[])
 ax={x:i for i,x in enumerate(a,1)};bx={x:i for i,x in enumerate(b,1)}
 W=[(R.randint(1,min(ax[x],bx[x])),R.randint(max(ax[x],bx[x]),n))for x in range(1,n+1)]
 D=[(x,y)for x in a for y in a if ax[x]<ax[y]and bx[x]<bx[y]and R.random()<.21]
 V=[(R.randrange(101),R.randrange(50001),R.randint(1,10000),R.randint(1,10000))for x in a]
 B=max(cost(V,a),cost(V,b))if t%3 else cost(V,a)
 G=[[R.randrange(101)for _ in a]for _ in a];rr=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 f,I=write('last',V,D,W,G,rr,B);reference=list(itertools.product(*domains))
 qv,j,s,tr=solve(f,I,a,f'1 {p} {q}\n'+word(sorted(L))+'\n'+word(sorted(H))+'\n')
 scores=[I.judge(word(x+y+z).encode())for x,y,z in reference];ok=[z for z in scores if z['valid']]
 assert bool(s[0])==bool(ok),(n,a,b,Nest if False else s,tr,ok)
 if ok:
     best=max(x['score']for x in ok)
     assert L==set(qv[:p])and H==set(qv[:q])and j['score']<=best+1e-9
     import math
     tokens=tr.splitlines()[0].split();dif=math.log(best/j['score'])
     gap=float(tokens[tokens.index('lastGap')+1]);cuts=int(tokens[tokens.index('cuts')+1]);closed=int(tokens[tokens.index('certificates')+1])
     if cuts:assert gap+1e-8>=dif,(tr,best,j)
     if closed:assert dif<2e-9,(tr,best,j)
 else:cuts=closed=0
 cases.append(dict(upper=bool(cuts),closed=bool(closed),n=n,profiles=len(reference),legal=len(ok),feasible=bool(ok),hit=bool(ok)and abs(j['score']-max(w['score']for w in ok))<1e-9,trace=tr))
n=160;a=list(range(1,n+1));p=46;q=106;U=[list(range(43,47)),list(range(47,51)),list(range(103,107)),list(range(107,111))]
target=a[:42]+U[1]+U[0]+a[50:102]+U[3]+U[2]+a[110:]
W=[(x,x)for x in a]
for j,s in enumerate(U):
 for x in s:W[x-1]=(43,50)if j<2 else (103,110)
D=[z for u in U for z in zip(u,u[1:])]
E=set(zip(target,target[1:]));S=[[100 if (i,j)in E else 1 for j in a]for i in a]
f,I=write('two-new-ideals',[(1,1,1,1)]*n,D,W,S,[[0]*n for _ in a],n*(n+3)//2)
first=I.judge(word(a).encode());expected=I.judge(word(target).encode());records=[]
for mode in (1,):
 ask='0\n'if mode==0 else f'1 {p} {q}\n'+word(target[:p])+'\n'+word(target[:q])+'\n'
 out,j,stat,tr=solve(f,I,a,ask)
 assert stat[0]and j==expected and stat[1:]==[p,q],(mode,stat,tr,j,expected)
 records.append(dict(mode='blind'if mode==0 else 'provided',result=j,trace=tr))
s=dict(small=dict(has_upper=sum(c['upper']for c in cases),certificate=sum(c['closed']for c in cases),cases=len(cases),profiles=sum(c['profiles']for c in cases),legal=sum(c['legal']for c in cases),had_feasible=sum(c['feasible']for c in cases),also_best_nonlinear=sum(c['hit']for c in cases)),
       wide=dict(n=n,old=first,expected=expected,records=records))
(d/'summary.json').write_text(json.dumps(s,indent=2)+'\n')
(d/'small.jsonl').write_text('\n'.join(map(json.dumps,cases))+'\n')
print(json.dumps(s),flush=True)
