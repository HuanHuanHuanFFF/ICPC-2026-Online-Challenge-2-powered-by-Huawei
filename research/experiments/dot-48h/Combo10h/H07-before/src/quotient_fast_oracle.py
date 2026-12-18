"""Independent explicit legal-word oracle and interleaved builder timing; only generated inputs."""
from pathlib import Path
import random,statistics,subprocess,json,sys,itertools
sys.path.insert(0,'bench_evidence')
from judge import Instance
out=Path('evidence/quotient-fast-proof');out.mkdir(parents=True,exist_ok=True)
R=random.Random(2081435728899154)
def generate(n,g,Dmax,interval_style):
 a=list(range(1,n+1));R.shuffle(a);b=a[:]
 groups=[[] for _ in range(g)]
 if interval_style:
    cuts=[i*n//g for i in range(g+1)]
    for k,G in enumerate(groups):G.extend(range(cuts[k],cuts[k+1]))
 else:
    for i in range(n):groups[i%g].append(i)
 for S in groups:
    if len(S)<2:continue
    if R.randrange(7)==0:continue
    R.shuffle(S)
    for i,j in zip(S,S[1:]+S[:1]):b[i]=a[j]
 pa={x:i for i,x in enumerate(a,1)};pb={x:i for i,x in enumerate(b,1)}
 l=[R.randint(1,min(pa[x],pb[x])) for x in range(1,n+1)]
 w=[R.randint(max(pa[x],pb[x]),n)for x in range(1,n+1)]
 v=[(R.randrange(101),R.randrange(50001),R.randint(1,10000),R.randint(1,10000)) for x in a]
 DAG=[(x,y)for x in a for y in a if pa[x]<pa[y]and pb[x]<pb[y]and R.random()<min(.21,5*Dmax/n**2)]
 if len(DAG)>Dmax:DAG=R.sample(DAG,Dmax)
 S=[[R.randrange(101)for _ in a]for _ in a];rr=[[R.randrange(1001)/1000 for _ in a]for _ in a]
 def cost(q):
    o=153;s=0
    for x in q:
       _,od,p,r=v[x-1];s+=o*p+od*r;o+=od
    return s
 low=max(cost(a),cost(b));budget=low if R.randrange(4) else 10**15
 data='\n'.join(' '.join(map(str,line))for line in [(n,153,budget),*v,*S,*rr,(len(DAG),),*DAG,*zip(l,w)])+'\n'
 return data,a,b
def test(n,g,Dmax,interval_style,loops):
 d,a,b=generate(n,g,Dmax,interval_style);ip=out/'last.in';ip.write_text(d);I=Instance(ip)
 word=lambda q:' '.join(map(str,q))
 q=subprocess.run(['bin/quotientfast-replay'],input=d+word(a)+'\n'+word(b)+'\n'+str(loops)+'\n',text=True,capture_output=True,timeout=42,check=True).stdout.split()
 build=int(q[0]);old=float(q[1]);new=float(q[2]);m=int(q[3]);raw=int(q[4]);got=I.judge(' '.join(q[5:]).encode());assert got['valid'],(n,got)
 qa=I.judge(word(a).encode());qb=I.judge(word(b).encode());assert qa['valid']and qb['valid']
 tested=legal=0;score=max(qa['score'],qb['score'])
 if loops==1:
    covers=[];seen=set();role={x:i for i,x in enumerate(a)}
    for i in range(n):
       if i in seen:continue
       j=i;cover=[]
       while j not in seen:
          seen.add(j);cover.append(j);j=role[b[j]]
       if len(cover)>1:covers.append(cover)
    for z in itertools.product([0,1],repeat=len(covers)):
       ro=a[:]
       for i,c in enumerate(covers):
          if z[i]:
             for h in c:ro[h]=b[h]
       o=I.judge(word(ro).encode());tested+=1
       if o['valid']:legal+=1;score=max(score,o['score'])
    assert abs(score-got['score'])<1e-9,(n,g,score,got)
 return dict(n=n,planned_groups=g,av=qa['score'],bv=qb['score'],stated_optimal=got['score'],tested=tested,legal=legal,ticks=loops,completed=bool(build),groups=m,raw=raw,old_seconds=old,new_seconds=new)
small=[]
for k in range(420):
 n=R.randrange(6,21)
 small.append(test(n,R.randint(2,n//2),4*n,bool(k%2),1))
big=[]
for k in range(16):
 n=R.randrange(320,501)
 g=5+k%8 if k<12 else min(250,n//2)
 big.append(test(n,g,5000 if k%3!=0 else 0,k%4==3,128))
samples=[x for x in big if x['completed']]
s=dict(small=dict(cases=len(small),profiles=sum(x['tested']for x in small),legal=sum(x['legal']for x in small),strict_beats_both=sum(x['stated_optimal']>max(x['av'],x['bv'])+1e-9 for x in small)),
       big=dict(cases=len(big),same_scope=len(samples),total_paired_builds=128*len(big),full_paired_builds=128*len(samples),cpu_speed_ratio_median=statistics.median(x['old_seconds']/x['new_seconds']for x in samples),
                cpu_per_build_old_median=statistics.median(x['old_seconds']/128 for x in samples),cpu_per_build_new_median=statistics.median(x['new_seconds']/128 for x in samples)))
(out/'summary.json').write_text(json.dumps(s,indent=2)+'\n')
(out/'rows.jsonl').write_text('\n'.join(map(json.dumps,small+big))+'\n');print(json.dumps(s),flush=True)
