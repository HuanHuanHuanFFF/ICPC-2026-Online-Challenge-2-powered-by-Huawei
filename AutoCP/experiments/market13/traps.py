"""Small mechanism witnesses only. n=8 V11 as a full solver enumerates."""
from itertools import product
from statistics import pstdev

def trap():
    x=tuple(range(1,9))
    def route(a,b,c):
        return (1,*(2+a,3-a),*(4+b,5-b),*(6+c,7-c),8)
    def links(p):return list(zip(p,p[1:]))
    y=route(1,1,1)
    gain={**dict.fromkeys(links(x),60),**dict.fromkeys(links(y),73)}
    options=set(e for bits in product(range(2),repeat=3) for e in links(route(*bits)))
    scale=pstdev(gain.get(e,0) for e in options)*(800+420)/(800+560)
    scores={}
    for bits in product(range(2),repeat=3):
        a=[gain.get(e,0) for e in links(route(*bits))]
        real=sum(a)
        account=real+sum(.86*min(.98*scale,max(0,73-v-13)) for v in a)
        scores[bits]=real,account
    assert max(real for b,(real,p) in scores.items() if 1<=sum(b)<=2)<420
    assert max(p for b,(real,p) in scores.items() if sum(b)==1)<420
    assert scores[(1,1,0)][1]>420 and scores[(1,1,1)][0]>scores[(1,1,0)][1]
    print('debt trap',scale,scores)
    v=dict(zip('ABCDEF',(3,5,6,8,14,0)))
    def cost(s):return sum((len(s)-i-1)*v[t] for i,t in enumerate(s))
    for s in ('ABCDEF','AECDBF'):
        q=s[1:3]
        d=[cost(q+'AD'+s[4:])-cost(s),cost('AD'+q+s[4:])-cost(s)]
        print('transport',s,d)
        assert (s=='ABCDEF' and d==[5,5]) or (s=='AECDBF' and d==[14,-4])
    assert cost('ADFBCE')-cost('ABCDFE')==-6
if __name__=='__main__':trap()
