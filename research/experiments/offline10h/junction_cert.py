"""Recenter each T29 objective at its own output value. Integer zero is decisive."""
import junction as j
from lab import *
from types import SimpleNamespace
def code():
    s=j.program()
    s=one(s,'bool ok=query(cut,k-1,off,candidate);',r'''int ok=query(cut,k-1,off,candidate);
        assert(ok&&candidate.cost<=cap);
        int curD=d;d=candidate.g;
        // candidate is the reference for the quality marginal. The root serves as
        // the origin for comparing linear quantities, so use its actual g in delta.
        Solution t2;bool ok2=query(cut,k-1,off,t2);assert(ok2);
        H diff=H(cap)*(500000LL*(t2.g-candidate.g)-L(d)*(t2.e-candidate.e))-H(500000)*d*(t2.cost-candidate.cost);
        assert(diff>=0);
        if(diff==0)ok=2;
        if(diff>0&&t2.cost<=cap&&candidate.val<t2.val)ok=3;
        d=curD;''')
    s=one(s,'int r0;','int r0,refG;')
    s=one(s,'assert(d>0&&c0<=cap);','assert(d>0&&c0<=cap);refG=d;')
    return one(s,'500000LL*(g-d)','500000LL*(g-refG)')
def recenter():
    s=code();exe=compile_cpp('junction_certificate',s,('T29a',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
    rows=[];r=read(HERE/'evidence/junction-replay.csv')
    for c in dev():
        pack=j.sections(c,17)
        if not pack:continue
        z,h,perms,neigh,sample=pack
        orders=[old for _,old,_,_ in sample]
        jobs=[(i,cut,f) for i,(_,old,new,cut) in enumerate(sample) for f in [0,1]]
        path=j.DATA/'cert.bin'
        j.binfile(z,orders,jobs,path)
        st,out,err=invoke([exe],path,timeout=90)
        assert st['exit']==0,(st,err)
        for w,(i,cut,f),y in zip(out.decode().splitlines(),jobs,[x for x in r if x['case']==c],strict=True):
            a=w.split();assert tuple(map(int,a[:3]))==(i,len(cut),f)
            yes,better=int(a[3])==2,int(a[3])==3
            assert abs(float(a[10])-float(y['achieved'])-float(sample[i][0]['before']))<1.e-9
            rows.append(dict(case=c,index=sample[i][0]['index'],interval=y['interval'],forced=f,cuts=len(cut),cert=int(yes),counter=int(better),setup=int(a[4]),ns=int(a[5])))
    write(HERE/'evidence/junction-recenter.csv',rows)
    for f in (0,1):
        q=[x for x in rows if x['forced']==f]
        print(f,len(q),sum(x['cert'] for x in q),sum(x['counter'] for x in q))
if __name__=='__main__':recenter()
