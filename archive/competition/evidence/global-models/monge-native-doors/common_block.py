"""A common, not separately optimized, exterior for all six local native orders.
Fixed physical triple selected at the branch baseline's x seat + closest B label.
"""
from doors500 import *
from itertools import permutations
def main():
 V,A,B,E,W,x,y,p,Q=make();z0=json.loads(Path('doors500.json').read_text());root=z0['branch_results']['0']['none']['actual_word'];s=root.index(x);_,_,z=min((abs(t-s),t,v)for t,v in enumerate(root)if v in B);D=W[:];S={x,y,z};e=E+[(x,y)]
 assert all(not(i in S and j in S)for i,j in E)
 assert all(l<=s<=s+2<=r for l,r in (W[u]for u in S))
 for h,u in enumerate((x,y,z)):D[u]=(s+h,s+h)
 for i,j in E:
  if i in S and j not in S:D[j]=(max(D[j][0],s+3),D[j][1])
  if i not in S and j in S:D[i]=(D[i][0],min(D[i][1],s-1))
 pr=propagated(500,e,D);assert pr
 T,off,XX=tables(V,A,B,False);sol=propose(T,pr[0]);assert sol
 a,alpha,beta=sol;pi,steps=uncross(a,e);assert nativelegal(pi,e,D);C0=sum(7*p+(1+i%7)*o for i,(o,p)in enumerate(V));represent=C0+truepair(pi,V);assert represent==off+sum(alpha)+sum(beta)
 six=[pi[:s]+list(h)+pi[s+3:]for h in((x,y,z),(y,z,x),(z,x,y),(x,z,y),(z,y,x),(y,x,z))]
 cs=[C0+truepair(w,V)for w in six];assert all(nativelegal(w,E,W)for w in six);contr=sum(cs[:3])-sum(cs[3:]);assert contr
 assert all(c-cs[0]==truepair(w[s:s+3],V)-truepair(pi[s:s+3],V)for c,w in zip(cs,six))
 out=dict(labels=[x,y,z],start=s,selection='x absolute seat in the true minimum of first orientation; nearest B-track task in that same full baseline',reference_minimum_among_common_exteriors=represent,worst_internal_surcharge=max(cs)-represent,certified_robust_minmax=max(cs),original_B=z0['hard_B'],all_six_hard_affordable=max(cs)<=z0['hard_B'],six_actual_C=cs,three_vs_three_contrast=contr,reference_word=pi,alpha=alpha,beta=beta)
 Path('common-block-six.json').write_text(json.dumps(out,separators=(',',':'))+'\n');print({k:v for k,v in out.items()if k not in ('reference_word','alpha','beta','selection')})
if __name__=='__main__':main()
