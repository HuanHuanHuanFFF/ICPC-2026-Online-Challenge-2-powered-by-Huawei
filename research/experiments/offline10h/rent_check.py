"""Locate any arithmetic threshold failures in the offline estimator separately."""
from rent import *
def main():
    s=one(code(),(HERE/'rent.hpp').read_text(),(HERE/'rent_fp64.hpp').read_text())
    s=one(s,'if(v<-.05)abort();','if(v<-.05){fprintf(stderr,"negative fee %.12f i %d pos %.12f\\n",v,i,a);fflush(stderr);abort();}')
    s=one(s,'if(abs(sum-plan.c)>.25)abort();','if(abs(sum-plan.c)>.25){fprintf(stderr,"sum error %.12f total %lld\\n",sum-plan.c,plan.c);fflush(stderr);abort();}')
    s=s.replace('abort();','{fprintf(stderr,"abort %d\\n",__LINE__);fflush(stderr);exit(3);}')
    prefix='#undef assert\n#define assert(A) do{ if(!(A)) {fprintf(stderr,"bad %s line %d\\n",#A,__LINE__);fflush(stderr);exit(3);} }while(false)\n'
    s=one(s,'using namespace std;',prefix+'using namespace std;')
    exe=compile_cpp('rent_debug',s,flags=trace.FLAGS+['-DMEASURE'])
    for p in sorted((CACHE/'reach').glob('dev0-mix500*.json')):
        j=json.loads(p.read_text());case=j['case']
        with tempfile.TemporaryDirectory(dir=WORK) as tmp:
            ft=Path(tmp)/'clock';data=Path(tmp)/'data'
            ft.write_bytes(zlib.decompress(p.with_suffix('.tape').read_bytes()))
            skip=max(1,round(j['stat'][4]/2500))
            env=dict(OFF_TAPE=str(ft),OFF_SECONDS=str(j['seconds']),OFF_SEED=str(j['seed']),FORK_OUT=str(data),FORK_SKIP=str(skip))
            st,out,err=invoke([exe],run.inputfile(case),env=env,timeout=90)
            print(case,st,err)
if __name__=='__main__':main()
