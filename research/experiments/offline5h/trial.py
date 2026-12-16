"""Development comparison. CLI variants are aliases for the same measured binary."""
from analyze import *
import build
from build import one
DEVSEED=[95618247139,61386793727,25701723839,73713955769,40537638263,31030054159,7748317309,8602036877]
def al():return build.original('AL262').read_text()
def add_mode(s,ns,diagnostic=''):
    s=one(s,'int main(){',r'''int main(){
    if(auto x=getenv("OFF_SECONDS"))LIMIT=atof(x);
    if(auto x=getenv("OFF_SEED"))seed=strtoull(x,nullptr,10);
    if(auto x=getenv("OFF_VARIANT")){auto v=strrchr(x,'_');if(v)'''+ns+r'''::mode=atoi(v+1);}
    ''')
    return one(s,'auto& res=feasible?best:cheap;',
               'auto& res=feasible?best:cheap;'+diagnostic+
               'fprintf(stderr,"OFF %.8f %lld %lld %lld 0\\n",cpu(),chains,steps,scanned);')
def r1():
    s=one(al(),'namespace Learn {','\n'+(HERE/'locks.hpp').read_text()+'\n'+(HERE/'r1.hpp').read_text()+'\nnamespace Learn {')
    s=one(s,'x[i]=int(out[i]),y[i]=int(in[i]);','x[i]=int(out[i])+Joint::rw[i],y[i]=int(in[i])+Joint::cl[i];')
    s=one(s,'Repair r{};r.pivot=pick(n+1);','Joint::refresh(progress);Repair r{};r.pivot=pick(n+1);')
    s=one(s,'auto w=[](int k){return W[cur.a[k]][cur.a[k+1]];};','auto w=[](int k){return Joint::key(k);};')
    return add_mode(s,'Joint','fprintf(stderr,"Joint %d %.6f\\n",Joint::rounds,Joint::spent);')
def r2():
    s=one(al(),'void anneal(double start','namespace Repeat {void pre(double);} void anneal(double start')
    s=one(s,'if(!(f<1.))break;double T=initial','if(!(f<1.))break;if(!cost)Repeat::pre(f);double T=initial')
    s=one(s,'void chained(double end){','\n'+(HERE/'r2.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'Repair r{};r.pivot=pick(n+1);','Repeat::visit(progress);Repair r{};r.pivot=pick(n+1);')
    s=one(s,'auto w=[](int k){return W[cur.a[k]][cur.a[k+1]];};','auto w=[](int k){return Repeat::key(k);};')
    return add_mode(s,'Repeat','fprintf(stderr,"Repeat %d %d %d %d\\n",Repeat::ns,Repeat::warm,Repeat::stage,(int)Repeat::edges.size());')
def query_body(s):
    s=one(s,'struct Repair {','\n'+(HERE/'r4.hpp').read_text()+'\nstruct Repair {')
    s=one(s,'if(pick(100)<swapprob){','if((Query::asked=pick(100)<Query::allowance())){')
    s=one(s,'r.prepare(wait,k+2<depth,k);r.scan();','r.prepare(wait,k+2<depth,k);r.scan();Query::note(r.highest> -1.e10 && r.move.b!=r.move.c);widthChord=Query::width();')
    s=one(s,'if(j<i-1){if(ri(p[j])<i)','if(Query::screen()&&W[p[i-1]][p[j]]<Query::threshold&&W[p[j]][p[i+1]]<Query::threshold)continue;if(j<i-1){if(ri(p[j])<i)')
    s=one(s,'int weak=min(min(x,y),min(z,t)),paid=-1;', 'if(Query::screen()&&max(z,t)<Query::threshold)return;int weak=min(min(x,y),min(z,t)),paid=-1;')
    return one(s,'initW();Learn::init();','initW();Learn::init();Query::threshold=int(-.38*edgeScale);if(Query::mode==6){arcGate=260;arcMin=.06;arcMax=.26;}')
def r4():
    return add_mode(query_body(al()),'Query','fprintf(stderr,"Query %lld %lld %d\\n",Query::swaps,Query::seals,Query::rate);')
def r6():
    s=one(al(),'void chained(double end){','\n'+(HERE/'r6.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'if(r.highest< -1e10)break;double before=', 'if(r.highest< -1e10)break;Option::revise(r,progress,k,depth-k);double before=')
    return add_mode(s,'Option','fprintf(stderr,"Fork %lld %lld\\n",Option::cnt,Option::flipped);')
def r8():
    import shadow
    return add_mode(shadow.body(al(),False),'Close','fprintf(stderr,"Close %lld %lld %lld %lld %lld\\n",Close::calls,Close::checks,Close::copies,Close::updates,Close::used);')
def r9():
    import shadow
    s=shadow.body(al(),False)
    s=one(s,'void chained(double end){','\n'+(HERE/'r6.hpp').read_text()+'\nnamespace Pairing{int mode;}\nvoid chained(double end){')
    s=one(s,'initW();Learn::init();','initW();Learn::init();Option::mode=(Pairing::mode&1)?3:0;Close::mode=(Pairing::mode&2)?5:0;')
    s=one(s,'if(r.highest< -1e10)break;double before=', 'if(r.highest< -1e10)break;Option::revise(r,progress,k,depth-k);double before=')
    return add_mode(s,'Pairing','fprintf(stderr,"Joint %lld %lld %lld %lld\\n",Option::cnt,Option::flipped,Close::updates,Close::used);')
def aliases(name,s,modes,parent='AL262',flags=None):
    p=build.SRC/(name+'.cpp');p.write_bytes(s.encode())
    build.compile_solver(name,p,build.PARENTS[parent],flags)
    for mode in modes:
        for ext in ['.json','.exe']:
            f=BIN/(name+ext);target=BIN/(f'{name}_{mode}'+ext)
            if not target.exists() or sha(f)!=sha(target):shutil.copyfile(f,target)
def make(name):
    if name=='R1':aliases(name,r1(),range(5));return
    if name=='R2':aliases(name,r2(),range(6));return
    if name=='R4':aliases(name,r4(),range(7));return
    if name=='R6':aliases(name,r6(),range(7));return
    if name=='R8':aliases(name,r8(),range(6));return
    if name=='R9':aliases(name,r9(),range(4));return
    raise ValueError(name)
def design(names,split='dev',start=0,count=16,seconds=1.6,seed_indices=(0,1),rng=349005):
    cases=[x[0] for x in spec(split)][start:start+count]
    assert len(cases)==count
    r=random.Random(rng);jobs=[]
    for k in seed_indices:
        r.shuffle(cases)
        for case in cases:
            group=[(v,case,seconds,DEVSEED[k]) for v in names]
            r.shuffle(group);jobs.extend(group)
    return jobs
def compare(label,base=None,verbose=False):
    rows=load(label);names=sorted(set(r['version'] for r in rows))
    if not names:return
    if base is None:base=names[0]
    groups=collections.defaultdict(dict)
    for row in rows:groups[row['case'],row['seed'],row['seconds']][row['version']]=row
    print(label,'rows',len(rows),'baseline',base,collections.Counter(r['status'] for r in rows),'maxwall',round(max(r['wall'] for r in rows),3))
    for name in names:
        paired=[(a[base],a[name]) for a in groups.values() if base in a and name in a]
        if not paired:continue
        x=np.array([r['score']-b['score'] for b,r in paired]);g=collections.defaultdict(list)
        for (b,r),d in zip(paired,x):g[b['case']].append(d)
        v=np.array([np.mean(t) for t in g.values()])
        lo,hi=bootstrap(v)
        steps=[r['steps']/b['steps'] for b,r in paired if b.get('steps',0)>0 and 'steps' in r]
        cpu=[r['cpu']/b['cpu'] for b,r in paired if b.get('cpu') and r.get('cpu')]
        print('%s %3d pairs %+9.5f mean %+9.5f med %+9.5f wins %d/%d/%d n%d [%+.5f,%+.5f] steps %.4f cpu %.4f'%(
              name,len(x),x.sum(),x.mean(),np.median(x),sum(x>1.e-9),sum(abs(x)<=1.e-9),sum(x< -1.e-9),
              len(v),lo,hi,np.median(steps) if steps else 0,np.median(cpu) if cpu else 0))
        if verbose and name!=base:print(' '.join(f'{k}:{np.mean(g[k]):+.4f}' for k in sorted(g)))
def cli():
    p=argparse.ArgumentParser()
    p.add_argument('label');p.add_argument('--make')
    p.add_argument('--names');p.add_argument('--indices',default='0,1')
    p.add_argument('--start',type=int,default=0);p.add_argument('--count',type=int,default=16)
    p.add_argument('--split',default='dev')
    p.add_argument('--time',type=float,default=1.6);p.add_argument('--slots',type=int,default=2)
    p.add_argument('--until');p.add_argument('--base');p.add_argument('--verbose',action='store_true')
    opt=p.parse_args()
    if opt.make:make(opt.make)
    if opt.names:
        jobs=design(opt.names.split(','),opt.split,opt.start,opt.count,opt.time,list(map(int,opt.indices.split(','))))
        execute(opt.label,jobs,opt.slots,dt.datetime.fromisoformat(opt.until).timestamp() if opt.until else None,False)
    compare(opt.label,opt.base,opt.verbose)
if __name__=='__main__':cli()
