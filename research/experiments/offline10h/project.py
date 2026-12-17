"""T74 real paid student. Rebuild from numeric coefficients; no runtime file access."""
import prospects,inverse_fit
from qview import parent,P
from bench10 import *
def header():
    raw=read(HERE/'evidence/t73-beta.csv')
    index={x['name']:x for x in raw}
    cols='bias mark old rare distance rank moveX moveY'.split()
    keys=['cheap_joint_long','base_joint_long','cheap_row_long','cheap_independent_long','cheap_joint_self']
    entries=[]
    for k in keys:
        assert all(float(index[k][q])==0 for q in index[k] if q not in cols+['name'])
        entries.append('{'+','.join('%.13g'%float(index[k][q]) for q in cols)+'}')
    return one((HERE/'project.hpp').read_text(),'WEIGHTS_HERE',',\n'.join(entries))
def integrate(s):
    s=one(s,'void chained(double end){',header()+'\nvoid chained(double end){')
    return one(s,'Flux::capture(progress);','if(!(chains&15))Project::tick(progress);Flux::capture(progress);')
def source():
    return harness(integrate(parent()),'Project',stats=r'''fprintf(stderr,"Project %d %d %d %d %d %.7g %.7g\n",Project::tries,Project::total,Project::kept,Project::unit,Project::restored,Project::sec,Project::peak);''')
def audit():
    # Match feature inference against T70's frozen states. Use original AL262
    # preprocessing, because those training records did not include Hall.
    s=integrate(al());s=s[:s.index('int main(){')]+r'''
int main(){
    read();FILE* f=fopen(getenv("INPUT_PLAN"),"r");assert(f);
    for(int i=1;i<=n;i++)if(fscanf(f,"%d",cur.a+i)!=1)abort();
    fclose(f);cur.assess();best=cheap=cur;bestVal=cur.value();feasible=true;
    Trim::run();reset();lists(Q+n*85000.);initW();Learn::init();Project::mode=1;Project::build();
}
'''
    compile_cpp('project_audit',s,parent=('AL262',PARENT[1]),flags=['-O2','-std=gnu++23','-DCHECK_PROJECT'])
    beta=next(x for x in read(HERE/'evidence/t73-beta.csv') if x['name']=='cheap_joint_long')
    vec=np.array([float(beta[k]) for k in ['bias']+prospects.FIELDS])
    out=[]
    for c in dev(0):
        z,h=run.readcase(c);a=inverse_fit.datum(c,'first')
        u,e=inverse_fit.predict(a,vec)
        y=prospects.base(c,z,'first')[0];file=WORK/'p-audit.in';file.write_text(' '.join(map(str,y))+'\n')
        p=WORK/'p-audit.out'
        m,o,err=invoke([BIN/'project_audit.exe'],run.inputfile(c),dict(INPUT_PLAN=str(file),PROJECT_TEST=str(p)))
        assert m['exit']==0,(m,err)
        r=np.loadtxt(p,ndmin=2)
        assert len(r)==len(a['x']) and np.array_equal(r[:,0],a['x']) and np.array_equal(r[:,1],a['y'])
        g=float(np.max(abs(np.log(r[:,2])-u[0])));t=float(np.max(abs(r[:,3]-u[2])))
        k=min(64,len(r))
        overlap=len(set(np.argsort(-r[:,3])[:k])&set(np.argsort(-u[2])[:k]))
        out.append(dict(case=c,n=len(r),k=k,overlap=overlap,logit_error=g,prob_error=t,**m))
        print(c,len(r),overlap,g,t,flush=True)
        assert g<.002 and t<.0005
    write(HERE/'evidence/t74-check.csv',out)
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['check','make','run']:a.add_argument('--'+k,action='store_true')
    a.add_argument('--variants',default=','.join(map(str,range(20))));a.add_argument('--dev',default='2');a.add_argument('--slots',type=int,default=1)
    a.add_argument('--seconds',type=float,default=2.2);a.add_argument('--label',default='t74')
    q=a.parse_args()
    if q.check:audit()
    if q.make:modes('T74',source(),range(20),parent=('V213',P))
    if q.run:
        jobs=panel(['T74_'+k for k in q.variants.split(',')],dev(*map(int,q.dev.split(','))),q.seconds,[293860871,694132703] if q.label=='t74' else [159668113,219829451])
        execute(q.label,jobs,q.slots);report(q.label,'T74_0',True)
