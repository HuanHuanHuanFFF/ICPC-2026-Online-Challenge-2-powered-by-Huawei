L0,H0=10120013,3408509470013
W,A=48401088,16631545
Lx,Hx,Mx=(10118739,3408065080189,1171083369279)
counts=[0]*5
for mu in range(486*84,486*106+710):
 qty=1171500000000*W-A*(H0-L0-10000*mu)
 Y=(qty+5000*W)//(10000*W)
 R=qty-Y*10000*W
 counts[0]+=1
 if not -1682*W<=R<1045*W:continue
 counts[1]+=1
 for p in (mu//486,mu//486-1):
  r=mu-486*p
  if not 84<=p<=106 or r>709: continue
  for h in range(max(0,(r-9+69)//70),min(10,r//65)+1):
   for s in (r%5,r%5+5):
    E=(r-65*h-s)//5; e=h-E; d=p-s
    if not 0<=E<=h or 42955*d+145924*s+107700*E+92900*e>=4553400:continue
    counts[2]+=1
    if Y>486*p+s+70*E+20*(1+e):continue
    counts[3]+=1
    L=L0-14*d-13*s-h
    H=H0-4860001*d-4870013*s-e*(650001-s)-E*(700001-p)
    M=L+1171500000000-10000*Y
    for z in range(12*s+1):
     lo=max(0,-((W*(M-L)-A*(H+z-L))//W))
     hi=min((4+E)*d+(12+h)*s,(Mx*(H+z)-M*Hx)//Hx)
     for n in range(lo,hi+1):
      counts[4]+=1
      for t in range(max(0,-(((12+h)*s-n)//d)),min(E+4,n//d)+1):
       v=n-t*d
       can_j=W*(M+n-L-1)>=A*(H+z-L-1)
       if not can_j and s>0:
        if z%s or v%s or v<s*min(e+max(0,t-4),max(0,t-E)):continue
       if not s and (z or v):continue
       print(mu,p,s,e,E,t,Y,z,v,can_j,L,H+z,M+n)
print(counts)
