from slices import *
Lx,Hx,Mx=(10118782,3408078990130,1171088149031)


def reduction():
 counts=[0,0,0]
 out=[]
 for mu,p,s,e,E,t,Y,rest,J,jmax,Tcap in planes()[1]:
  d=p-s
  L=L0-14*d-13*s-e-E
  H=H0-4860001*d-4870013*s-e*(650001-s)-E*(700001-p)
  M=L+1171500000000+t*d-10000*Y
  for j in range(min(1,jmax)+1):
   step=(s if s else 1) if not j else 1
   rate=min(639*s,487*s)
   for v in range(0,(12+e+E)*s+1,step):
    zlo=max(0,-((Mx*H-(M+v)*Hx)//Mx))
    zhi=min(12*s,(W*(M+v-L-j)-A*(H-L-j))//A)
    zlo=-(-zlo//step)*step
    if zlo>zhi:continue
    counts[0]+=1
    ymax=-10**9
    for k in range(max(0,t-E),min(4,t)+1):
     b=t-k
     if not j and v<s*min(e+b,k):continue
     G=d*min(486,(2343-k)//(k+1))
     g=s*639-38*max(0,v-(e+E)*s)
     g=min(g,487*s)
     G+=5*(14*b+(E-b)*k+k*(1+e))+g
     ymax=max(ymax,G)
    if Y>ymax:continue
    counts[1]+=1
    out.append((mu,p,s,e,E,t,Y,j,v,zlo,zhi,(L,H+zlo,M+v),float((F(Mx,Hx)-F(M+v,H+zlo))*H)))
 return counts,out
if __name__=='__main__':
 n,q=reduction()
 print(n)
 for row in sorted(q,key=lambda r:-r[-1]):print(*row)
