"""Exact minimum budget for a NONCOLLINEAR CONSECUTIVE six-permutation
antichain trade on the 500-task before instance. Common outside optimized once;
does not assert the threshold of every other conceivable obstruction.
"""
from native_bands import *
from itertools import permutations
def main():
 V,T,bands,E,W,x,y,first,last=native();X,Y=[[i for s in tr for i in s]for tr in T];C0=sum(7*p+(i%9+1)*o for i,(o,p)in enumerate(V));k=X.index(x);assert X[k+1]==y
 w=251;NN=w*w;Big=10**30;P=[0];Q=[0]
 for i in X:P.append(P[-1]+V[i][0])
 for i in Y:Q.append(Q[-1]+V[i][0])
 f=[Big]*NN;h=[Big]*NN;fp={};hp={};f[0]=C0;h[-1]=0
 def nxt(i,j):
  if i<250:yield i+1,j,X[i],(P[i]+Q[j])*V[X[i]][1]
  if j<250 and (i or j<249):yield i,j+1,Y[j],(P[i]+Q[j])*V[Y[j]][1]
 for i in range(251):
  for j in range(251):
   t=i*w+j
   if f[t]==Big:continue
   for I,J,v,e in nxt(i,j):
    s=I*w+J
    if f[t]+e<f[s]:f[s]=f[t]+e;fp[s]=(t,v)
 for i in range(250,-1,-1):
  for j in range(250,-1,-1):
   t=i*w+j
   if t in(250,NN-1):continue
   h[t],s,v=min((e+h[I*w+J],I*w+J,v)for I,J,v,e in nxt(i,j));hp[t]=(s,v)
 values=[]
 for j,z in enumerate(Y):
  area=det((V[y][0]-V[x][0],V[y][1]-V[x][1]),(V[z][0]-V[x][0],V[z][1]-V[x][1]))
  if not area:continue
  pre=f[k*w+j];post=h[(k+2)*w+j+1];outside=pre+post+(P[k]+Q[j])*(V[x][1]+V[y][1]+V[z][1])
  worst=outside+max(truepair(s,V)for s in permutations((x,y,z)));values.append((worst,j,z,area))
 best,j,z,ar=min(values);a=k*w+j;b=(k+2)*w+j+1;lp=[];rp=[]
 while a:a,v=fp[a];lp.append(v)
 while b!=NN-1:b,v=hp[b];rp.append(v)
 yy=[lp[::-1]+list(s)+rp for s in((x,y,z),(y,z,x),(z,x,y),(x,z,y),(z,y,x),(y,x,z))];C=[C0+truepair(p,V)for p in yy];assert max(C)==best and sum(C[:3])-sum(C[3:])==ar and all(calendar(p,E,W)for p in yy)
 main=json.loads(Path('one-arrow-native-500.json').read_text());B=main['all_contact_support']['common_B'];out=dict(noncollinear_consecutive_before_six_threshold=best,comparison_B=B,all_six_meet_comparison_B=best<=B,gap_to_B=best-B,noncollinear_B_track_occurrences_examined=len(values),physical_zero_based_start=k+j,three_labels=[x,y,z],genuine_fee_trade=ar,actual_six_C=C,actual_six_words=yy)
 Path('minimum-budget-for-consecutive-six.json').write_text(json.dumps(out,separators=(',',':'))+'\n');print({k:v for k,v in out.items()if 'words'not in k})
if __name__=='__main__':main()
