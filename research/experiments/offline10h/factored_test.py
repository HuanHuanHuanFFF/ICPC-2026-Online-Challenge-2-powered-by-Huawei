"""T42 table identity and larger witnessed locks, reusing the independent v206 verifier."""
from lab import *
import lattice,lattice_verify,inspect,argparse
import factored,publish
NEWDIR=WORK/'factored';NEWDIR.mkdir(exist_ok=True)
def instrument():
    s=factored.integrate('V209',check=True)
    s=s[:s.index('int main(){')]+r'''
int main(){
    read();cheap.c=1LL<<62;construct(0.);
    Sweep::prepare();Sweep::Lattice::run(6.);
    using namespace Sweep::Lattice;
    printf("%d %d %lld %d %d %lld %d %lld\n",Sweep::m,r,lookups,nstate,ncut,nodes,int(feasible),cheap.c);
    for(int j=1;j<=n;j++)printf("%d%c",cheap.a[j],j==n?'\n':' ');
}
'''
    return s
def validate_seed(name,exe):
    p=WORK/'cases'/(name+'.in')
    if not p.exists():p=CACHE/'cases'/p.name
    z=bench.parse(p)
    t,out,e=invoke([exe],p,timeout=12)
    assert t['exit']==0,(name,t,e)
    first,order=out.decode().splitlines()
    m,r,count,num,cuts,nodes,ok,c=map(int,first.split())
    assert r in range(2,9) and count==m*m*(1<<r) and num==(m+1)*(1<<r)
    v=bench.inspect(z,order)
    if ok:assert v['status']=='ok' and v['cost']==c
    return dict(case=name,m=m,r=r,cells=count,states=num,cuts=cuts,nodes=nodes,ok=ok,cost=c,B=z.B,delta=c-z.B,input_sha=sha(p),**t)
def native():
    s=instrument()
    exe=compile_cpp('fact-check',s,('V209',sha(publish.file('V209'))))
    rows=[]
    for a in read(HERE/'evidence/pressure-inputs.csv'):
        name=a['case']
        if not (name.startswith('lat') or a['group']=='boundary'):continue
        r=validate_seed(name,exe);rows.append(r)
        print(name,r['m'],r['r'],r['ok'],r['delta'],round(r['wall'],4),r['peak_ws'],flush=True)
    assert len(rows)==30
    write(HERE/'evidence/factored-check.csv',rows)
def build_offline():
    header=factored.patch((OLD/'lattice.hpp').read_text(),guard=False,check=False,compact=False)
    header=one(header,'CAP=128','CAP=40')
    s=al().split('int main(){')[0]+'\n'+lattice.sweep_code()+'\nnamespace Sweep{\n'+header+r'''
}
int main(){
    read();cheap.c=1LL<<62;construct(0.);
    Sweep::Lattice::run(atoi(getenv("LAT_K")),atof(getenv("LAT_SEC")));
}
'''
    return compile_cpp('fact_search',s,('T42',build.sha(s.encode())))
def validator():
    # Counting admitted paths can exceed uint64 for seven or eight exceptions.
    # Only the count array changes representation. Keep the original integer prices.
    s=inspect.getsource(lattice_verify.validate)
    s=one(s,' and n_path_bound(len(slots),k)<2**63','')
    s=one(s,'ways=np.zeros((s0,m+1),dtype=np.int64)','ways=np.zeros((s0,m+1),dtype=object)')
    s=one(s,'r_ways=np.zeros(m+1,dtype=np.int64)','r_ways=np.zeros(m+1,dtype=object)')
    ns=vars(lattice_verify).copy();ns['OUT']=WORK/'cases';cases.OUT=WORK/'cases';ns['casefile']=cases.casefile
    exec(s,ns)
    return ns['validate']
def specs():
    for d in [7,8]:
        for i,k in enumerate(['uniform','rail','pins','dual','dag','shards']):
            yield f'new42x{d}-{k}',[490,500,457,484,465,500][i],k,d,971491022+184051*d+7737*i
def new_material():
    exe=build_offline();lattice.BIN=BIN
    check=validator();proofs=[];summary=[];fail=[]
    for name,n,k,d,seed in specs():
        if memory()<2350:break
        dest=NEWDIR/(name+'.json')
        if not dest.exists():
            raw=lattice.many_data(n,k,d,seed);t=lattice.operate(raw,d,10.,program='fact_search')
            if t is None:fail.append(dict(case=name,reason='missed'));continue
            dump(dest,dict(case=name,n=n,kind=k,nominal=d,seed=seed,source=sha(SRC/'fact_search.cpp'),exe=sha(exe),cutoff=10.,input_sha=build.sha(raw),**t))
        rec=json.loads(dest.read_text());assert rec['source']==sha(SRC/'fact_search.cpp')
        if not rec['complete']:fail.append(dict(case=name,reason='capped'));print(name,'incomplete',rec['qty'],flush=True);continue
        out=check(rec);proofs.append(rec);summary.append(out)
        print(name,rec['r'],rec['m'],rec['qty'],rec['cpu'],rec['peak_ws'],out['paths'],flush=True)
    if summary:write(HERE/'evidence/factored-locks.csv',summary)
    if proofs:
        f=HERE/'evidence/factored-proof.jsonl'
        f.write_text(''.join(json.dumps(x,sort_keys=True,separators=(',',':'))+'\n' for x in proofs),newline='\n')
    if fail:write(HERE/'evidence/factored-fail.csv',fail)
def replay():
    validate=validator()
    for s in (HERE/'evidence/factored-proof.jsonl').read_text().splitlines():
        q=validate(json.loads(s))
        print('verified',q['case'],q['paths'],q['upper'],flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--check',action='store_true');p.add_argument('--generate',action='store_true');p.add_argument('--replay',action='store_true')
    a=p.parse_args()
    if a.check:native()
    if a.generate:new_material()
    if a.replay:replay()
