from math import *
W=48401088
C=3408065080189-10118739
Q=500000000*W/C
late=tuple(range(228,235))+(236,237,238)
G0=1498912
G2,G4,G11=28000,56400,154000
GT=(18130457-3700000-800000-3*G2-208*G4-G11)
RT=171466-37000-8000-3*225-208*519-1525
GTmax=ceil(GT/10)

def base(x,y,n,p,d):
    U=[y]*15
    for m,v in [(0,y),(x,236+x),(2,235+n if n else 0),(4,max(27,y)+p if p else 0),(11,27 if d else 0)]:
        for i in range(1,m+1):
            U[i]=max(U[i],v)
    return sum(472+x if i<=x else 2*U[i]-i for i in range(1,15)),U

def inspect():
    for x in range(14):
        for y in range(14,237+x):
            cnt=sum(a<=264-y for a in late)
            for c in range(min(2,max(0,247-y),14-x)+1):
                t=min(cnt,14-x-c)
                penalty=0
                if x==2 and c==2 and t==10:
                    penalty=100000
                if x<3: prefix=2*x
                else: prefix=x+2-(c==2)
                h=prefix+2*y-15
                for n in range(1+min(3,max(0,238-y))*(x<=2)):
                    pm=max(0,235-max(y,27))*(x<=4)
                    for d in range(1+int(x<=11 and y<=26)):
                        for p in sorted({0,int(pm>0),pm}):
                            f,u=base(x,y,n,p,d)
                            k=x+1 if c==2 else 0
                            g=(h+2*c)*100000+n*G2+p*G4+d*G11+t*GTmax-penalty
                            diff=(f+k-.91)*Q-(g-G0)
                            yield diff,(x,y,c,t,n,p,d,f,k,h,g)
if __name__=="__main__":
 print(GT,RT,Q)
 print([(g,r,g-r*W/499000) for g,r in ((100000,1000),(G2,225),(G4,519),(G11,1525),(GTmax,RT//10))])
 rows=sorted(inspect())
 print(len(rows),sum(1 for x,_ in rows if x<=0))
 for a in rows[:20]:print(a)
