"""Check the written four permutations and the exact rational sign witness only."""
from fractions import Fraction as F
from decimal import Decimal as D, localcontext
import json
from pathlib import Path
n=451
U=tuple(range(n)); V=U[::-1]
edges=[list(zip(w,w[1:])) for w in (U,V)]
assert not (set(edges[0])&set(edges[1]))
mom=[]
for scores in [[(20000,450),(44400,300)],[(32854,150),(8103,0)]]:
 S={};R={}
 for path,(g,r) in zip(edges,scores,strict=True):
    for i,e in enumerate(path):
       S[e]=min(100,max(0,g-100*i))
       R[e]=int(i<r)
 for w in (U,V):
    assert len(set(w))==len(w)==n and all(0<=x<n for x in w)
    L=1;C=0
    for _ in w:
       C+=L*1+1*0
       L+=0
    arcs=list(zip(w,w[1:]))
    assert n==C
    mom.append([sum(S.get(e,0) for e in arcs),sum(R.get(e,0) for e in arcs),C])
assert [row[:2] for row in mom]==[[20000,450],[44400,300],[32854,150],[8103,0]]
zs=['0.76','0.745','0.735','0.72']
diffs=[]
for i,s in enumerate(zs):
 z=F(s);z2=z*z
 d1=z2*(20000*z-44400);d2=32854*z-8103
 diff=d1+d2;f=(100*z-73)*(50*z-37)*(4*z-3)
 assert diff==f and d1<0<d2 and (diff>0)==(i%2==0)
 diffs.append(dict(z=s,panel_product=str(diff),graph1=str(d1),graph2=str(d2)))
assert F('0.72') * 32854 - 8103 > 0 and F('0.76') * 20000 - 44400 < 0
a,b,c,e=20000,32854,44400,8103
assert b*c-9*a*e==177600
with localcontext() as ctx:
 ctx.prec=38
 βroots=[str(-D(z).ln()/150) for z in ['0.73','0.74','0.75']]
 original=-(150*D('0.002'))
 assert D('0.72') < original.exp() < D('0.76')
 assert D('0.74') < original.exp() < D('0.75')
out=dict(order=['1..451','451..1'],score_components=mom,component_order=['G','R','C'],
         exact_points=diffs,ratio_excess_at_d2=b*c-9*a*e,informational_decimal_parameter_roots=βroots)
(Path(__file__).parent/'witness-check.json').write_text(json.dumps(out,indent=2)+'\n')
