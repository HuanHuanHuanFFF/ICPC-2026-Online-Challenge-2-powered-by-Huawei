from pathlib import Path
from fractions import Fraction as F
import sys,subprocess,math
here=Path(__file__).resolve().parent;sys.path[:0]=[str(here.parent),str(here.parent/'switches')];from valley import TP,MP,DEL,reconstruct
from switch import meet,make,word,sha
sys.path.insert(0,str(TP));from coder import fit
MASK=('G','R','C','GR','GC','CR','GCR')
def endpoint_order(v0,v1,cap,m):
 c,s,r=v0;d,t,q=v1;diff=(F(d-c,cap)if'C'in m else 0)+(F(q-r,500000)if'R'in m else 0)
 if 'G'not in m or s==t:return (diff>0)-(diff<0),0
 # log(s/t) = 2*(a+a^3/3+...), |a|<1. All endpoint comparisons are certified rational signs.
 a=F(s-t,s+t);v=F(0);p=a;i=0
 while i<1000:
  v+=2*p/(2*i+1);p*=a*a;err=2*abs(p)/((2*i+3)*(1-a*a));lk=diff+v
  if lk>err:return 1,i+1
  if lk< -err:return -1,i+1
  i+=1
 raise ArithmeticError('unresolved true endpoint order')
def prices(n,rt,model,E,cap,g,m):
 L,R,_,beta,gamma,_=model;c=int('C'in m);s=int('G'in m);r=int('R'in m)
 lines=f'{len(E)} {cap} {g}\n'+''.join(' '.join(map(str,(rt[i],L[i],R[i],ev[4]*c,gamma[i][0]*s,gamma[i][1]*r,beta[i][0]*s,beta[i][1]*r)))+'\n'for i,ev in enumerate(E))
 return [list(map(int,z.split()))for z in subprocess.check_output(['/tmp/cfpr-valleys'],input=lines.encode()).splitlines()]
def model(n,X):
 e,rt,A,B,st=X;L=list(range(e.N));return fit(n,e.e,L,sorted(L,key=rt.__getitem__),A,B)
def terms(j):return tuple(j[k]for k in('cost','quality_milli','risk_milli'))
def util(cgr,cap,m):
 c,g,r=cgr;return (math.log(g)if'G'in m else 0)-(c/cap if'C'in m else 0)-(r/500000 if'R'in m else 0)
def measure(d,x0,x1,AM,BM,M,m,modA,modB):
 E,rt,_,_,sta=AM;F0,stt,_,_,stb=BM;N=E.N;na,trm=endpoint_order(x0,x1,d.B,m);weak=x0 if na<=0 else x1;g=weak[1]if'G'in m else 1;den=500000*d.B*g
 def h(s):c,gs,r=s;return d.B*((500000*gs if 'G'in m else 0)-(g*r if'R'in m else 0))-(500000*g*c if'C'in m else 0)
 if not N:return dict(N=0,weak='tie',proof_log=0)
 A=prices(d.n,rt,modA,E.e,d.B,g,m);B=prices(d.n,stt,modB,F0.e,d.B,g,m);da=h(weak)-h(sta);db=h(weak)-h(stb)
 vv=[];wds=[[0,0,0,0]for _ in DEL]
 for i,(ca,cb)in enumerate(zip(M['AA'],M['BB'])):
  a=min(ca,key=lambda e:A[e][2]);b=min(cb,key=lambda e:B[e][2]);u=da-A[a][2];v=db-B[b][2];vv.append((min(u,v),u,v,i,a,b))
  for j,x in enumerate(DEL):
   # Positive n means the whole lower of the two adjacent true states lies below the weaker endpoint.
   did=lambda h:h*x.denominator>x.numerator*den;left=[sum(did(da-A[e][k])for e in ca)for k in(3,4,2)]+[sum(did(da-max(A[e][3:5]))for e in ca)];right=[sum(did(db-B[e][k])for e in cb)for k in(4,3,2)]+[sum(did(db-max(B[e][3:5]))for e in cb)]
   for k in range(4):wds[j][k]+=min(left[k],right[k])
 margin,u,v,i,a,b=max(vv,key=lambda z:(z[0],-z[3]));ww=[]
 for e,xx,ep,tt,z in ((a,A,E,rt,da),(b,B,F0,stt,db)):
  I,ma=reconstruct(e,xx,tt);pp=ep.lift(I^(1<<e));qq=ep.lift(I);p=d.judge(word(pp));q=d.judge(word(qq));assert p['valid']and q['valid'];pc=terms(p);qc=terms(q);t0=h(weak)-z;assert xx[e][2]==min(h(pc),h(qc))-t0;ww.append(dict(e=e,raw_before=pc,raw_after=qc,physical_SHA=[sha(word(pp)),sha(word(qq))],true_counterfactual_min_log_rel=min(util(pc,d.B,m),util(qc,d.B,m))-util(weak,d.B,m)))
 lower=F(max(0,margin),den);bounds=[max(a,b,(c+e+1)//2)for a,b,c,e in wds];return dict(N=N,weak='U'if na<0 else'T'if na>0 else'tie',atanh_terms=trm,proof_log=float(lower),strict_num=str(max(0,margin)),denominator=str(den),unclamped_source_tangent_integer=str(margin),individual_orbits=[max(0,max(z[1]for z in vv))/den,max(0,max(z[2]for z in vv))/den],switch_component=i,size=len(M['AA'][i]),width=bounds,critical_faces=ww)
