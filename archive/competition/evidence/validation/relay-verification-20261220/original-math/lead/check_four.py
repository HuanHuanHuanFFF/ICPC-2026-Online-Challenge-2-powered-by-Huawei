"""Regrade the sixteen already specified proof-corners, not new schedules."""
import itertools, json
from fractions import Fraction as F
from pathlib import Path
blocks=[(1,2,3),(5,6,7),(9,10,11),(13,14)]
rows=[((0,0),(500,2499)),((0,0),(500,2500)),((750,3750),(0,0)),((250,1250),(0,0))]
order = lambda bits: tuple(x for i,k in enumerate(bits) for x in
    (blocks[i][::(-1 if k else 1)] + ((4,8,12)[i:i+1] if i<3 else ())))
S={};R={}
for j in range(4):
 for b in (0,1):
    order0=order(tuple(b if i==j else 0 for i in range(4)))
    arc=[(x,y) for x,y in zip(order0,order0[1:]) if x in blocks[j] or y in blocks[j]]
    assert len(arc)==[3,4,4,2][j] and not (set(arc)&S.keys())
    G,r=rows[j][b]
    assert 0<=G<=100000 and 0<=r<=1000*len(arc)
    for i,e in enumerate(arc):
       S[e]=G if i==0 else 0
       R[e]=max(0,min(1000,r-1000*i))
corners=[]
for bits in itertools.product(range(2),repeat=4):
 word=order(bits); assert len(word)==len(set(word))==14
 assert all(word[i-1]==i for i in (4,8,12))
 assert all(set(word[min(block)-1:max(block)])==set(block) for block in blocks)
 edges=list(zip(word,word[1:]))
 C=0
 L=1
 for _ in word:
    C+=L*1+0*1
    L+=0
 assert C==14
 x=99000+sum(S[e] for e in edges); r=sum(R[e] for e in edges)
 corners.append(dict(bits=list(bits),word=word,G_milli=x-99000,C=C,R_milli=r,X_milli=x))
rbase=corners[0]['R_milli']
for ent in corners:
 u=F(ent['X_milli']-100000,100000)
 d=F(ent['R_milli']-rbase,500000)
 assert u-d==F(ent['bits'][0],500000)
 if 0<sum(ent['bits'])<4:
    assert F(1,400)<=abs(u)<=F(1,100)
    assert u*u/(2*(1+abs(u)))>F(1,500000)
    ent['proved_log_increment_sign']='negative'
 elif sum(ent['bits'])==4:
    assert u==0 and d==-F(1,500000)
    ent['proved_log_increment_sign']='positive'
 else:
    assert u==d==0
    ent['proved_log_increment_sign']='zero'
out=Path(__file__).parent/'fixed_four.json'
out.write_text(json.dumps(corners,indent=2)+'\n')
