"""Independent word-domain checking and native side-spectator fee identity."""
import argparse,itertools,json,random,subprocess as sp,tempfile
from pathlib import Path
from audit import rawcost,bill,score,write,tiny,pressure,apply
def grid(d,exe,total):
    ret=dict(cases=0,quartet_matchings=0,native_geo=0,paid=0,positive=0,positive_tangents=0,positive_cases=0)
    for s in range(total):
        n=9+s%14;w=2+s%3;phase=(s//3)%w
        p,J,L,B,S,R,E,W=tiny(n,9420030+s);inp=d/'g.in';root=d/'g.out';write(inp,J,L,B,S,R,E,W);root.write_text(' '.join(str(i+1) for i in p)+'\n')
        r=json.loads(sp.check_output([exe,inp,root,'micro','64',str(w),str(phase)]))
        starts=list(range(phase,n-w+1,w));q=sum(j[0] for j in J);base=bill(p,J,L,S,R,E,W);basev=score(base,q,n,B);X=q+base[2]
        best=0;geo=paid=cnt=tan=allp=0
        for a,b,c,e in itertools.combinations(starts,4):
          for pairs in [((a,b),(c,e)),((a,c),(b,e)),((a,e),(b,c))]:
            allp+=1;new=p[:]
            for i,j in pairs:new[i:i+w],new[j:j+w]=new[j:j+w],new[i:i+w]
            z=bill(new,J,L,S,R,E,W)
            if not z[0]:continue
            geo+=1
            if z[1]>B:continue
            paid+=1;dv=score(z,q,n,B)-basev;cnt+=dv>1e-11;best=max(best,dv)
            if X>0:tan+=(B*500000*(z[2]-base[2])-X*(500000*(z[1]-base[1])+B*(z[3]-base[3])))>0
        x=r['modes']['all'];assert abs(best-x['gain'])<1e-10 and cnt==x['positive_proposals'], (n,w,phase,best,x)
        if X>0:assert tan==x['positive_tangent_after_feasibility'],(n,w,phase,tan,x)
        for k,v in [('cases',1),('quartet_matchings',allp),('native_geo',geo),('paid',paid),('positive',cnt),('positive_tangents',tan),('positive_cases',best>1e-11)]:ret[k]+=v
    return ret
def side(J,L,pi,positions,out):
    a,c,b,d=positions;xv=lambda i:(J[pi[i]][1],J[pi[i]][2])
    vA,vB,vC,vD=map(xv,(a,c,b,d));pa,pb,pc,pd=vA[1],vB[1],vC[1],vD[1]
    sub=lambda x,y:(x[0]-y[0],x[1]-y[1]);det=lambda x,y:x[0]*y[1]-x[1]*y[0]
    def vec(i,j):return tuple(sum(xv(k)[t] for k in range(i,j))for t in range(2))
    up,mid,vp=vec(a+1,c),vec(c+1,b),vec(b+1,d);h=mid[1]
    m,n=sub(vC,vA),sub(vD,vB)
    val=lambda ed:rawcost(J,L,apply(pi,ed));r=val([]);A,B,AB=(val(k)-r for k in [[(a,b)],[(c,d)],[(a,b),(c,d)]])
    corr=(pb-pd)*det(m,up)+(pc-pa)*det(n,vp)
    assert (h+pb+pc)*AB==(h+pc+pd)*A+(h+pa+pb)*B+corr
    assert AB-A-B==det(m,n)
    out['identities']+=1
    for sl in {0,max(0,min(A,B)-1),max(0,AB),max(0,min(A,B))}:
        if A>sl and B>sl and AB<=sl:
            assert corr<-(h+pa+pd)*sl and -det(m,n)>=sl+2;out['two_unpaid_at_a_slack']+=1
    return dict(Dx=A,Dy=B,Dxy=AB,slack_correction=corr,p_left=pb,p_right=pc,middle_p=h)
def sideaudit():
    r=random.Random(384911);out={'identities':0,'two_unpaid_at_a_slack':0}
    for _ in range(10000):
        n=r.randrange(4,23);j=[(0,r.randrange(50001),r.randrange(1,10001),r.randrange(1,10001))for x in range(n)];p=list(range(n));r.shuffle(p)
        side(j,500,p,sorted(r.sample(range(n),4)),out)
    (p,J,L,B,S,R,E,W),(a,c,b,d)=pressure(500,99,'fee');out['native_500']=side(J,L,p,[a,c,b,d],out)
    return out
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('binary');ap.add_argument('output');ap.add_argument('--seeds',type=int,default=108);a=ap.parse_args()
 with tempfile.TemporaryDirectory(prefix='cf-word-bridge-')as tmp:r={'grid':grid(Path(tmp),a.binary,a.seeds),'side':sideaudit()}
 Path(a.output).write_text(json.dumps(r,sort_keys=True,indent=2)+'\n');print(r)
