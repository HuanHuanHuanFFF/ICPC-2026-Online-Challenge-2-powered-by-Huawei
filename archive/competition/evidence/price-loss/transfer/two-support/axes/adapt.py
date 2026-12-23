"""Diagnostic of exposed-face inequalities for these four fixed words."""
from pulse import *

def run(tag,steps=120,target=2000):
    s=Pulse()
    p=s.init()
    normals=[];ranges=[]
    hits=set()
    A=s.eq
    I=s.inve
    guard=lambda z:np.minimum(np.maximum(z,0),100000)
    best=1e30
    then=perf_counter()
    def plane(v):
        return v-A.T@(I@(A@v))
    for z in range(steps):
        ans=s.record(p)
        gap=ans[0]
        if -min(gap)<best:
            best=-min(gap)
            saved=p.copy()
        if z%10==0 or min(gap)>0:
            print(tag,z,len(hits),round(perf_counter()-then,3),"gap",np.rint(gap).astype(int),"box",round(p.min()),round(p.max()),"best",round(best),flush=True)
        if min(gap)>=10 and p.min()>-.1 and p.max()<100000.1:
            break
        for k in range(4):
            if gap[k]>target:continue
            a,b=s.pressure(k,ans[1][k],ans[2][k])
            key=a.tobytes()
            if key in hits:continue
            hits.add(key)
            v=plane(a)
            denom=np.linalg.norm(v)
            if denom<1e-6:
                print("fixed",k,b-a@p)
                continue
            normals.append(v/denom)
            ranges.append((b-a@p+v@p-target)/denom)
        M=np.asarray(normals)
        h=np.asarray(ranges)
        for sweep in range(70):
            d=plane(guard(p)-p)
            p+=d
            bad=M@p-h
            if max(bad)<.001 and np.linalg.norm(d)<.01:break
            for i in np.argsort(-bad)[:12]:
                err=M[i]@p-h[i]
                if err>0:p-=1.2*err*M[i]
        p=s.correct(p)
    p=saved
    s.diagnose(p,s.record(p))
    return p


if __name__=="__main__":
    run("tryA")
