"""Exact integer arithmetic for native fee vs arbitrary identity×seat tariffs.
Data vectors are (O,p); positions are ranks among the freely permuted labels.
"""
from fractions import Fraction
from functools import cmp_to_key
from collections import Counter
from itertools import permutations
def det(a,b):return a[0]*b[1]-a[1]*b[0]
def pair(xs):
 o=p=0;total=0
 for x,y in xs:total+=o*y;o+=x;p+=y
 return total
def signed(xs):
 a=b=val=0
 for x,y in xs:val+=a*y-b*x;a+=x;b+=y
 return val
def polar_ids(w):
 def half(v):
  x,y=v;return 0 if y>0 or(y==0 and x>=0)else 1
 def cmp(i,j):
  a,b=w[i],w[j]
  if a==(0,0)or b==(0,0):
   if a==b:return (i>j)-(i<j)
   return -1 if a==(0,0) else 1
  pa,pb=half(a),half(b)
  if pa!=pb:return pa-pb
  z=det(a,b)
  if z:return -1 if z>0 else 1
  return (i>j)-(i<j)
 return tuple(sorted(range(len(w)),key=cmp_to_key(cmp)))
class Gauge:
 def __init__(self,V):
  self.V=tuple(V);m=self.m=len(V);assert m>=1;V0=self.total=tuple(map(sum,zip(*V)))
  self.w=tuple((m*x-V0[0],m*y-V0[1])for x,y in V)
  self.h=tuple(det(z,V0) for z in V);assert sum(self.h)==0
  self.sym2=V0[0]*V0[1]-sum(x*y for x,y in V)
  self.maxword=polar_ids(self.w);self.area_numerator=signed([self.w[i]for i in self.maxword])
  self.E=Fraction(self.area_numerator,2*m*m);assert self.E>=0
  sxx=sum(x*x for x,y in self.w);syy=sum(y*y for x,y in self.w);sxy=sum(x*y for x,y in self.w)
  self.rms2=Fraction(sxx*syy-sxy*sxy,12*m**4)
 def rank2m(self,pi):
  return self.sym2*self.m+sum((self.m-1-2*j)*self.h[u]for j,u in enumerate(pi))
 def value(self,pi):return Fraction(self.rank2m(pi),2*self.m)
 def err(self,pi):return Fraction(signed([self.w[i]for i in pi]),2*self.m**2)
 def bill(self,pi):return pair([self.V[i]for i in pi])
 def decomp(self,pi):return self.value(pi)+self.err(pi)
def rotations(pi):
 for r in range(len(pi)):yield pi[r:]+pi[:r]
# A universal balanced signed measure on four original labels. Its positive
# and negative masses are each 9. The coefficient of every seat or directed
# adjacency is zero, while raw pair coefficients are e01−e02+e12.
TRADE={'0132':1,'0312':1,'0321':-2,'1032':-1,'1302':-1,'1320':2,'2013':-1,'2031':1,'2103':1,'2130':-1,'2301':1,'2310':-1,'3021':1,'3120':-1,'3201':-1,'3210':1}
# Explicit affine + directed-contact upper witness on four normalized labels.
def four_opt():
 A=((-7,-5,-5,-3),(0,0,0,0),(2,0,0,0),(0,0,0,0))
 # Nonself list index order: row 0: 1,2,3; row1:0,2,3; row2:0,1,3; row3:0,1,2.
 fixed=(-0,6,2,0,0,0,-4,2,0,-2,0,2)
 H=dict(zip(((i,j)for i in range(4)for j in range(4)if i!=j),fixed))
 out=[]
 for pi in permutations(range(4)):
  pp={v:t for t,v in enumerate(pi)};s=(pp[0]<pp[1])-(pp[0]<pp[2])+(pp[1]<pp[2]);a=sum(A[u][t]for t,u in enumerate(pi))+sum(H[u,v]for u,v in zip(pi,pi[1:]));out.append(6*s+a)
 return A,H,out
