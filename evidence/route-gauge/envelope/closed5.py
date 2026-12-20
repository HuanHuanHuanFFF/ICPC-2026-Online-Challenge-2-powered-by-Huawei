"""Fixed five-by-five necessary determinant table for 99,792 interior winners."""
from fractions import Fraction as F

Q=10000
CAP=9020
T=39700
K=99792
COUNT=5
assert 100000*478>(K-1)*479 and 100000*477 <= (K-1)*478
assert F(499000*100008,K-1)<501000
assert F(K*K,501000*500)>F(T,1000)
assert 26*(1+F(13,K-26))<27
assert F(500000,479)*(F(1,K-1)-F(1,100008))+F(501000*13,479*K*(K-13)) < F(1,13500)
assert F(K,K+27)>F(999,1000)
assert F(K*K,(K+13)**2)>F(999,1000)
assert 2*(F(13**2,K-13)+F(27,2)*(1-F(K*K,(K+27)**2)))<F(2,100)
maximum=[int(F(4,27)*(F(CAP,1000)+i)**3/F(T,1000)) for i in range(COUNT)]
assert maximum==[2,3,4,6,8]


def possible(a,b,h,d):
    A,B=a+h,b+h
    scale=d*Q
    tax=T*scale**3

    def cross(x,y):
        i,m,k,z,Z,s=x
        j,n,l,w,W,t=y
        det=m*n-k*l
        if det<d or det%d:
            return False
        left=(500*(z+w)-(CAP+1000*(i+j))*scale)*Z*W
        return left+tax*(det//d)+999*scale*(s*W+t*Z)<=0

    first=(0,d,0,d*a,d*A,0)
    second=(0,d,0,d*b,d*B,0)
    if not cross(first,second):
        return False

    def options(X,x,Y,y,other):
        blocks=[]
        for i in range(1,COUNT):
            layer=[]
            for m in range(1,maximum[i]+1):
                lower=min(0,(d*x-m*X)//y+1)
                upper=max(0,(27*scale-m*x)//y)
                for k in range(lower,upper+1):
                    if (m-d)*(X if m>=d else x)+k*(Y if k>=0 else y)<=0:
                        continue
                    z=max(d*x,m*x+k*(y if k>=0 else Y))
                    Z=min(27*scale,m*X+k*(Y if k>=0 else y))
                    if Z<=d*x or z>=27*scale or z>Z:
                        continue
                    if cross((i,m,k,z,Z,i*d*x),other):
                        layer.append((m,k,z,Z))
            if not layer:
                return None
            blocks.append(layer)
        return blocks
    left=options(A,a,B,b,second)
    if not left:
        return False
    right=options(B,b,A,a,first)
    if not right:
        return False

    def complete(side,past,other):
        i=len(past)
        if i==COUNT:
            return True
        X,x,Y,y,choices=(A,a,B,b,left) if not side else (B,b,A,a,right)
        _,pm,pk,z0,_,s=past[-1]
        for m,k,z,Z in choices[i-1]:
            if Z<=z0 or (m-pm)*(X if m>=pm else x)+(k-pk)*(Y if k>=pk else y)<=0:
                continue
            if d==2 and any((m*w[2]-k*w[1])%2 for w in past):
                continue
            item=(i,m,k,max(z,z0),Z,s+z0)
            if all(cross(item,w) for w in other) and complete(1-side,other,past+[item]):
                return True
        return False
    return complete(0,[first],[second])


if __name__=="__main__":
    assert __debug__
    for d in (1,2):
        regions=[(Q,Q,18*Q)]
        for h in (Q//2,Q//10,Q//50,Q//200,Q//1000,1):
            checked=0
            next_boxes=[]
            for A,B,w in regions:
                assert not w%h
                for a in range(A,A+w,h):
                    for b in range(B,B+w,h):
                        if a<b:
                            continue
                        checked+=1
                        if possible(a,b,h,d):
                            next_boxes.append((a,b,h))
            print("det",d,"side",F(h,Q),"checked",checked,"kept",len(next_boxes),flush=True)
            if not next_boxes:
                break
            if len(next_boxes)>1000:
                raise ValueError("coarse necessary test",next_boxes[:3])
            regions=next_boxes
        else:
            raise AssertionError(next_boxes[:3])
