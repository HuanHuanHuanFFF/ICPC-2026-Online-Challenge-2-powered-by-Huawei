"""Manufacture contrasts on matched graphs. Light/heavy terms, sparse jackpots and gauge terms."""
from pathlib import Path
from probe import root,build
import random, sys

def fmt(i):
    return str(i//1000) if i%1000==0 else ('%.3f'%(i*.001)).rstrip('0')
def generate(src,tag,rng):
    tokens=src.read_text().split()
    n=int(tokens[0]);base=3+4*n
    bias=[rng.randrange(20000) for _ in range(n)]
    tax=[rng.randrange(18000) for _ in range(n)]
    for i in range(n):
        for j in range(n):
            if i==j:continue
            p=base+i*n+j
            a,b=round(float(tokens[p])*1000),round(float(tokens[p+n*n])*1000)
            if tag=='affine':g,r=42000+bias[i]+tax[j]+a//12,80+b//12
            elif tag=='mild':g,r=55000+a//9,120+b//9
            elif tag=='binary':g,r=78500 if a>57000 else 41000,250 if b>200 else 110
            elif tag=='risk':g,r=48000+a//4,1000 if b>300 else 0
            elif tag=='tail':g,r=(93000 if rng.random()<.012 else 30000+a//5),20+b//4
            elif tag=='fight':g,r=(26000+int(a*.72)),min(980,a//110+b//12)
            else:raise ValueError(tag)
            tokens[p]=fmt(g);tokens[p+n*n]=fmt(r)
    return ' '.join(tokens)+'\n'
if __name__=='__main__':
    d=root/sys.argv[1];d.mkdir()
    for i,kind in enumerate(('wide','dense','chains','cost','mix','tight')):
        for z in range(2):
            tag=('affine','mild','binary','risk','tail','fight')[(2*i+z)%6]
            path=build/f'bench{sys.argv[2]}-{kind}.in'
            (d/f'{kind}-{tag}.in').write_text(generate(path,tag,random.Random(1297+i*17+z)))
