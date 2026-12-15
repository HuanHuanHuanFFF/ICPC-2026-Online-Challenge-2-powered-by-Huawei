"""Feed identical C++ and Rust solvers a start permutation from the V21 constructor.
Compare the rolling checksum after *every* paired rotation (including no-ops)."""
from lab import *
src=r"""
int main(int argc,char**argv){
    readInput();
    prepare();
    for(int j=0;j<5;j++)for(bool b:{false,true})construct(b,j);
    if(best.cost>budget)return 2;
    cur=best;refresh(1,n);
    for(int j=1;j<=n;j++)cout<<cur.a[j]<<" ";
    cout<<"\n";
    for(int i=0;i<32768;++i)twin::jit[i]=float(-log(-log((i+.5)/32768.)));
    twin::price();twin::temperature=3.5f;
    seed=strtoull(argv[1],nullptr,10);int count=atoi(argv[2]);
    uint64_t sig=0;
    double t=elapsed();
    for(int i=0;i<count;i++){
        int j=1+rnd(n-1),v=rnd(20);
        int r=v<5?5:v<11?11:v<16?22:v<19?40:85;
        twin::draw(j,r,v>=16 && rnd(2)?5:r);
        sig=sig*13331+seed+cur.cost+cur.quality+cur.risk;
    }
    double duration=elapsed()-t;
    for(int j=1;j<=n;j++)sig=sig*13331+cur.a[j];
    cout<<sig<<" "<<cur.cost<<" "<<cur.quality<<" "<<cur.risk<<" "<<seed<<" "<<duration<<endl;
}
"""
def compile_cross():
    s=base().split('int main()')[0]+src
    with cf.ThreadPoolExecutor(3) as pool:
        jobs=[pool.submit(build,s,'x'+tag,cc,flags[tag[2:]] if tag[2:] in flags else []) for cc,tag in [('14','14base'),('13','13base'),('14','14o3')]]
        for j in jobs:j.result()
def run(label,count,debug=False):
    with (here/(label+'.csv')).open('x',newline='')as f:
        w=csv.writer(f);w.writerow('case seed draws build checksum cost quality risk rng seconds match'.split())
        for i,case in enumerate(bank('screen')):
            data=case.read_bytes()
            for seed in [711073,981553]:
                ref=None;args=[str(seed),str(count)]
                init=None
                for tag in ['14base','13base','14o3']+(['rsdbg'] if debug else ['rs']):
                    exe=d/('x'+tag+'.exe')
                    if tag.startswith('rs'):
                        args2=[*args,*init]
                    else:args2=args
                    result=sp.check_output([exe,*args2],input=data,timeout=40).decode().strip().splitlines()
                    if init is None:init=result[0].split()
                    fields=result[-1].split()
                    if ref is None:ref=fields[:5]
                    match=fields[:5]==ref
                    if not match:print('DIFFERENCE',tag,case.name,seed,fields[:5],ref)
                    w.writerow([case.stem,seed,count,tag,*fields,int(match)]);f.flush()
            print(case.stem,flush=True)
if __name__=='__main__':
    if sys.argv[1]=='build':compile_cross()
    else:run(sys.argv[1],int(sys.argv[2]),len(sys.argv)>3)

