from decimal import Decimal as D, getcontext, ROUND_FLOOR
from random import Random
from functools import lru_cache
getcontext().prec=85
S=1<<56
def part(a,b):
 if a==b:return 0,0
 den=a+b;num=(a-b)*S
 lo,hi=num//den,-(-num//den)
 x,y=lo*lo//S,-(-hi*hi//S)
 l=r=0
 for d in range(1,48,2):
  l+=2*lo//d;r+=-(-2*hi//d)
  lo=lo*x//S;hi=-(-hi*y//S)
 return l,r+1
@lru_cache(None)
def logq(x):
 d=x.bit_length()-1;lo,hi=part(x,1<<d);a,b=part(2,1)
 return lo+d*a,hi+d*b
@lru_cache(None)
def truth(x):return D(x).ln()
def cmp(c,g,r,d,h,s,B):
 if not g or not h:return (g>h)-(g<h)
 fd=(c-d)*500000+(r-s)*B
 if g==h:return (fd<0)-(fd>0)
 u,v=logq(g),logq(h)
 for b,j in [(u,g),(v,h)]:
  t=truth(j)*S
  assert b[0]<=t<=b[1]
 den=B*500000;num=fd*S
 L,H=num//den,-(-num//den)
 if u[0]-v[1]>H:return 1
 if u[1]-v[0]<L:return -1
 return 2
R=Random(8472);y=u=0;ext=[1,2,3,99900000]+[2**i+j for i in range(2,27) for j in [-1,0,1]]
for t in range(8000):
 g,h=(R.choice(ext),R.choice(ext)) if t%3==0 else (R.randint(1,99900000),R.randint(1,99900000))
 B=10**15 if t%4 else R.randint(1,10**15)
 r,s=R.randrange(499001),R.randrange(499001)
 d=R.randrange(B+1)
 if t%2:
  z=(truth(g)-truth(h)-D(r-s)/500000)*B+d
  c=max(0,min(B,int(z.to_integral_value(rounding=ROUND_FLOOR))+R.choice([-1,0,1,2])))
 else:c=R.randrange(B+1)
 q=cmp(c,g,r,d,h,s,B)
 exact=truth(g)-truth(h)-D(c-d)/B-D(r-s)/500000
 if q==2:u+=1
 elif q==1:assert exact>0
 elif q==-1:assert exact<0
 else:assert exact==0
 y+=1
print(y,'cmp; near-tie abstains',u,'log intervals tested',logq.cache_info().currsize)
