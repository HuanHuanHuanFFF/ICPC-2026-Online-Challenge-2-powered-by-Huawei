"""Fixed rational verifier for the two contact inequalities. No grid approximations."""
from fractions import Fraction as F
from itertools import product
from math import comb, factorial
from hashlib import sha256
from pathlib import Path
import json


def common(t):
    l=F(1,2)-t/12+t**3/800
    u=F(1,2)-t/12+t**3/720
    ep=2+t*t/10
    em=2+23*t*t/250
    cp=ep-t*(1-u)
    kappa=F(1,8)-t*t/48
    j=1-t*kappa
    return l,u,ep,em,cp,kappa,j


def G(t,d,q):
    l,u,_,_,cp,k,j=common(t)
    D=1+d
    m0=1-u+q*l*d/D
    m1=1-l+q*u*d/D
    h0=(1-u)*(1-d)-q*u*d*d/D
    h1=(1-l)*(1-d)-q*l*d*d/D
    val=h0*l*j/cp-u*h1*(1+t*d*m1)/(8-t*d)
    val+=l*d*m0*m0-m1*(F(1,6)-(1-u)*k)-(1-l)/(12*D)
    return val*D*D*(8-t*d)*cp


def P(t,n,y,baseline=False):
    l,u,ep,em,cp,k,j=common(t)
    if baseline:
        k,j=F(1,8),1-t/8
    d=n+(1-n)*y
    N=1+n
    H=l*N+d*(N-u)
    h=u*N+d*(N-l)
    A=N-t*d*l
    Rm=F(1,2)-t*u/3-t*t*(F(1,2)-t/16)**2/6
    Rp=F(1,2)-t*(F(1,2)-t/12)/3
    om=F(1,6)-t*(F(1,2)-t/12)/12
    r=F(1,6)-t*t/360
    b=em+1-1/l
    m=1-u-k-1/(12*u)
    delta=H/A*(j-t/(12*l))+t/(12*u)-1+b
    val=-t/10 + m*(N-u)/N+r/N-b*u*(N-u)/N**2-ep*(u/N)**2*om
    val+=l/N*(1-u*Rp/H)*delta
    val-=cp/(8-t*d)*((h-l*Rm)/N + t*n*(u/N)**2*om)
    return val*l*u*N**2*H*A*(8-t*d)


def fit(vals):
    # Values at i/(i+1), i=0..n. Interpolate (1+y)^n F(y/(1+y)) at y=i.
    n=len(vals)-1
    v=[a*(i+1)**n for i,a in enumerate(vals)]
    coeff=[F(0)]*(n+1)
    basis=[1]
    for k in range(n+1):
        scale=v[0]/factorial(k)
        for i,a in enumerate(basis):
            coeff[i]+=a*scale
        basis=[a-k*b for a,b in zip([0]+basis,basis+[0])]
        v=[b-a for a,b in zip(v,v[1:])]
    return [a/comb(n,i) for i,a in enumerate(coeff)]


def check_node(n,i):
    return F(2*i+1,4*(n+1))


def evaluate(coeff):
    n=len(coeff)-1
    out=[]
    for i in range(n+1):
        u,w=2*i+1,4*(n+1)
        out.append(sum(c*comb(n,j)*u**j*(w-u)**(n-j)
                       for j,c in enumerate(coeff))/w**n)
    return out


def keys(deg):
    return product(*(range(n+1) for n in deg))


def action(table,deg,transform):
    data=dict(table)
    for axis,n in enumerate(deg):
        for idx in keys(deg[:axis]+deg[axis+1:]):
            row=[idx[:axis]+(j,)+idx[axis:] for j in range(n+1)]
            values=transform([data[i] for i in row])
            data.update(zip(row,values))
    return data


def verify(func,deg):
    def sample(node):
        data={}
        for idx in keys(deg):
            t,x,y=[node(n,j) for n,j in zip(deg,idx)]
            data[idx]=func(2*t,x,y)
        return data
    coeff=action(sample(lambda n,i:F(i,i+1)),deg,fit)
    assert action(coeff,deg,evaluate)==sample(check_node)
    zeros=0
    payload=sha256()
    for (i,j,k),v in sorted(coeff.items()):
        expected=(i+j==0) if func is G else (i+j+k==0)
        assert v>=0 and (v==0)==expected
        zeros+=expected
        payload.update(f"{i},{j},{k},{v}\n".encode())
    val,idx=min((v,key) for key,v in coeff.items() if v>0)
    return dict(degrees=deg,total=len(coeff),zero=zeros,minimum_positive=str(val),
                index=idx,stream_sha256=payload.hexdigest())


if __name__=="__main__":
    assert __debug__
    old=P(F(2),F(7,10),F(0),baseline=True)
    assert old<0
    data=dict(G=verify(G,(14,4,2)),P=verify(P,(26,6,3)),old_at_2_07_0=str(old))
    text=json.dumps(data,indent=2)+"\n"
    Path(__file__).with_name("values.json").write_bytes(text.encode())
    print(text,end="")
