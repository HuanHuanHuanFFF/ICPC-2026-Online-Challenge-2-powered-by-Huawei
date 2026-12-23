"""All values are audits on two supplied schedules' known event population."""
import math,subprocess,sys,hashlib
from fractions import Fraction as F
from pathlib import Path
here=Path(__file__).resolve().parent;LAB=here.parent;MP=LAB/'geometry-pricing/cycle-area/chords/orbit-audit/seam-information/membership-projection';TP=MP/'two-trace-prices';P=TP/'staircase'
sys.path.insert(0,str(TP));from coder import fit
DEL=(F(0),F(1,1000),F(1,100),F(1,20),F(1,10));KS=(1,2,4,8,16,32,64)
def native(n,E,rt,A,B,cap,g):
 N=len(E);ld=list(range(N));rd=sorted(ld,key=rt.__getitem__);m=fit(n,E,ld,rd,A,B);L,R,_,beta,gamma,_=m
 s=f'{N} {cap} {g}\n'+''.join(' '.join(map(str,(rt[i],L[i],R[i],E[i][4],*gamma[i],*beta[i])))+'\n'for i in ld);rr=[list(map(int,r.split()))for r in subprocess.check_output(['/tmp/cfpr-valleys'],input=s.encode()).splitlines()];assert len(rr)==N and all(len(r)==15 for r in rr);return m,rr
def reconstruct(e,rr,rt):
 n=len(rr);row=rr[e];a,b=row[5:7];bef=[]
 while a>=0:bef.append(a);a=rr[a][0]
 aft=[]
 while b<n:aft.append(b);b=rr[b][1]
 maxima=bef[::-1]+[e]+aft;I=0;p=-1;y=n
 for v in maxima:
  assert v>p and rt[v]<y;I|=sum(1<<f for f in range(p+1,v+1)if rt[f]<=rt[v]);p,y=v,rt[v]
 return I,maxima
def run(d,U,T,ep,E,rt,A,B,base):
 word=lambda k:(' '.join(map(str,k))+'\n').encode();j0=d.judge(word(U));jt=d.judge(word(T));assert j0['valid']and jt['valid'];H=min(j0['score'],jt['score']);ivh=j0['score']<=jt['score'];jH=j0 if ivh else jt;g=jH['quality_milli'];CB=d.B;GQ=d.Q;n=d.n;N=len(E)
 def terms(j):return tuple(j[k]for k in('cost','quality_milli','risk_milli'))
 def raw(t):
  c,s,r=t;assert c<=CB;return 100*s/(GQ+100000*(n-1))*math.exp(-c/CB-r/500000)
 def h(c,s,r):return CB*(500000*s-g*r)-500000*g*c
 def reduce(v,st):return tuple(x+y for x,y in zip(v,st))
 base=tuple(base);assert base==terms(j0);target=terms(jt);den=500000*CB*g;iH=h(*terms(jH))-h(*base);m,rr=native(n,E,rt,A,B,CB,g);L,R,_,beta,gamma,_=m
 cmin=[];cmax=[];prebest=[];postbest=[];choices=[];score=lambda st:raw(st)
 for seq,read in [(range(N),A),(sorted(range(N),key=rt.__getitem__),B)]:
  vals=[raw(base)];st=base
  for j in seq:st=reduce(st,(E[j][4],*read[j]));vals.append(raw(st))
  assert st==target;cmin.append(min(vals));cmax.append(max(vals))
 if not N:return dict(N=0,weak=H,raw_ends=[j0['score'],jt['score']],raw_extreme_min=cmin,certified_drop=0,achieved_path_min=H,macro=[]),rr
 # Each budget k can absorb at most k distinct one-event log changes. Bound them by exact rational common denominator.
 Du=500000*CB*GQ;ups=[];dns=[]
 for i,ev in enumerate(E):
  u=z=0;gs,gr=gamma[i];l=L[i];r=R[i]
  for c in range(1+(l>=0)):
   for f in range(1+(r>=0)):
    ds=gs+(beta[l][0]if c else 0)+(beta[i][0]if f else 0);dr=gr+(beta[l][1]if c else 0)+(beta[i][1]if f else 0);de=500000*GQ*ev[4]+CB*GQ*dr
    u=max(u,CB*500000*max(0,ds)-de);z=max(z,CB*500000*max(0,-ds)+de)
  ups.append(u);dns.append(z)
 def cumulative(a):
  v=[0]
  for x in sorted(a,reverse=True)[:min(max(KS),N)]:v.append(v[-1]+x)
  return v
 u=cumulative(ups);z=cumulative(dns)
 mi=[row[2]for row in rr];pre=[row[3]for row in rr];post=[row[4]for row in rr];e=min(range(N),key=mi.__getitem__);loss=iH-mi[e];rho=F(max(0,loss),den);hi=H*math.exp(-float(rho));assert max(cmin)<=hi+1e-8
 def rational(a):return[str(a.numerator),str(a.denominator)]
 macro=[]
 if Du:
  for k in KS:
   v=min(k,N);p=max(min(z[s],u[v-s])for s in range(v+1));l=max(F(0),rho-F(p,Du));macro.append(dict(k=k,proof_log=rational(l),minimum_drop=H*(-math.expm1(-float(l)))))
 widths=[]
 for delta in DEL:
  cutoff=lambda p:(iH-p)*delta.denominator>delta.numerator*den
  a=sum(map(cutoff,pre));b=sum(map(cutoff,post));atleast=sum(map(cutoff,mi));both=sum(cutoff(max(x,y))for x,y in zip(pre,post));assert 0<=both<=min(a,b)and atleast>=max(a,b);bound=max(a,b,(atleast+both+1)//2);widths.append(dict(log=str(delta),before=a,after=b,either=atleast,both=both,minimum_distinct_low_words=bound))
 I,cb=reconstruct(e,rr,rt);q=ep.lift(I);r=ep.lift(I^(1<<e));jq=d.judge(word(q));jr=d.judge(word(r));assert jq['valid']and jr['valid']and I>>e&1
 aft=reduce(base,rr[e][9:12]);bef=tuple(a-b for a,b in zip(aft,rr[e][12:15]));assert aft==terms(jq)and bef==terms(jr);assert rr[e][2]==min(h(*aft),h(*bef))-h(*base)
 return dict(N=N,weak=H,weak_end='source' if ivh else 'donor',raw_ends=[j0['score'],jt['score']],raw_extreme_min=cmin,achieved_path_min=max(cmin),every_path_min_upper=hi,certified_drop=H-hi,strict_rho=rational(rho),uncapped_mandatory_gap_integer=str(loss),source_tangent_at_weak=str(iH),denominator=str(den),n_gate_contexts=sum(r[8]for r in rr),min_of_separate_vs_same_context_event_count=sum(rr[i][2]<min(rr[i][3:5])for i in range(N)),width=widths,macro=macro,critical=dict(e=e,physical=list(E[e]),right_time=rt[e],achieved_endpoint_scores=[jr['score'],jq['score']],selected_maxima=cb,before=hashlib.sha256(word(r)).hexdigest(),after=hashlib.sha256(word(q)).hexdigest(),F=rr[e][5],K=rr[e][6],neighbor_mask=rr[e][7],C_G_R_after=aft,C_G_R_before=bef,at_most_best_during_step_true=hi)),rr
