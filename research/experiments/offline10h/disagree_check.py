"""Validate T77 logits in the full V213 environment. The deployed ring has capacity 32 including best."""
import inverse_fit as fit,prospects,disagree
from bench10 import *
def compile0():
    s=disagree.integrate(disagree.parent())
    s=one(s,'double L=bounded(vec,0),S=bounded(vec,1),q=L-S;',r'''double L=bounded(vec,0),S=bounded(vec,1),q=L-S;
printf("%d %d %.15g %.15g\n",x,y,L,S);''')
    s=s[:s.index('int main(){')]+r'''
int main(){
    read();auto f=fopen(getenv("HIST"),"r");assert(f);
    int h;assert(fscanf(f,"%d",&h)==1&&h<=Stitch::K);
    for(int j=0;j<h;j++){
        for(int i=1;i<=n;i++)assert(fscanf(f,"%d",cur.a+i)==1);
        cur.assess();assert(cur.c<=B);best=cur;Stitch::save();
    }
    assert(Stitch::r==h);fclose(f);
    cheap=cur;bestVal=cur.value();feasible=true;
    Trim::run();reset();lists(Q+n*85000.);initW();fluxCredit();Learn::init();
    Disagree::mode=2;Disagree::build();
    assert(std::isfinite(Disagree::spent));
}
'''
    return compile_cpp('diffcheck',s,('V213',disagree.P))
def test():
    exe=compile0()
    coef=read(HERE/'evidence/t73-beta.csv')
    def beta(name):
        x=next(v for v in coef if v['name']==name)
        return np.array([float(x[k]) for k in ['bias']+fit.FIELDS])
    w=np.stack([beta('clock_independent_'+z) for z in ['long','self']])
    rows=[]
    for c in dev(0):
        z,h=run.readcase(c);p,t,q=prospects.base(c,z,'first')
        t=t[:31];m=len(t);file=WORK/'audit-diff.txt'
        file.write_text(' '.join(map(str,[1+m]+sum(t[::-1],[])+p))+'\n')
        v,o,e=invoke([exe],run.inputfile(c),dict(HIST=str(file)),timeout=10)
        assert v['exit']==0,(v,e)
        d=fit.datum(c,'first');X=d['v'].copy()
        a=np.fromstring(o.decode(),sep=' ').reshape(-1,4)
        x,y=d['x'],d['y'];b=d['old']
        assert np.array_equal(x,a[:,0]) and np.array_equal(y,a[:,1])
        if m:
            old=fit.arcs(np.array(t));cnt=np.zeros((z.n+1,z.n+1))
            np.add.at(cnt,(np.broadcast_to(np.arange(z.n+1),old.shape),old),1)
            cnt[0,:]=0;cnt[:,0]=0
            has=old[:,x]==y
            X[:,11]=cnt[x,y]/m
            X[:,12]=np.any(has,axis=0)/(1+np.argmax(has,axis=0))
            X[:,13]=(cnt[x,b[x]]+cnt[np.argsort(b)[y],y])/(2*m)
            X[:,14]=np.minimum(1.,(has.sum(axis=0)+7*has[:4].sum(axis=0))/12.)
        pred=1./(1.+np.exp(-np.clip(w[:,0]+X@w[:,1:].T,-35.,35.)))
        err=np.max(abs(a[:,2:]-pred),axis=0)
        k=min(64,len(x))
        pick=lambda b:set(np.argsort(b[:,1]-b[:,0])[:k])
        overlap=len(pick(a[:,2:])&pick(pred))
        print(c,len(x),overlap,err,flush=True)
        rows.append(dict(case=c,n=len(x),k=k,same=overlap,long_error=err[0],self_error=err[1],**v))
        assert max(err)<.001 and overlap>=k-1
    write(HERE/'evidence/t77-check.csv',rows)
if __name__=='__main__':test()
