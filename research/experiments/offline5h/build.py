"""Extract exact private branch sources. Compile untouched or offline-instrumented copies."""
from pathlib import Path
import subprocess, sys, os, hashlib, json, re, argparse
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
WORK=ROOT/'build/cf2291/offline5h'
SRC=WORK/'src'; BIN=WORK/'bin'
A='887bfc57b55237ea70a4219b6eaa119d4b3f3cbb'
B='ca30aaf829291835e4a5cc46ca524703c915b7ee'
PA=A+':research/experiments/dot-48h/A/H14-before/'
PB=B+':research/experiments/dot-48h/B/H00-handoff/research/experiments/dot-b48/'
PARENTS={
'Star':('3043998dcaaf6e11ba5efcc288f434955f199285:research/experiments/dot-48h/B/H14-before/research/experiments/dot-b48/candidates/B48-D175AreaStarLate-Compact.cpp','25b059a73f58402fcebb52db7ddfa883584d74043beedf4e75934d270a84862d'),
'AL262':(PA+'A-lead/scripts/circuit/AL262-Quay.cpp','00ad059878bb101454ce964fa96c20f69fb4e0d2784632093285e34c1c7be94b'),
'A299':(PA+'A-blank/a299.cpp','f70313eb6a2ccdeae7fd979482cd846f8ee7589beed742a62cf04a0a36251390'),
'AL255':(PA+'A-lead/scripts/circuit/AL255-Pontoon.cpp','eb58297a9de89d1ce344f309dd065283e9424fe911d9c7820810ce2a5661f9e0'),
'Probe':(PB+'candidates/B48-D175ProbePrice-Compact.cpp','79fcf72abe0f1086b6ecb71e15f9237715db37776634410a9c3ce0dcbea6adbd'),
'Area':(PB+'candidates/B48-D175AreaPairs-Compact.cpp','036bfc8caf529dd480ecebd3933e10ec4280143178b63f4029f3308523235ca4'),
'n48':(PB+'evidence/area-pair-witness-n48.in','72b6b86653d249b45dd9458d6b3b0040f7bb9e53defcbd6a14e87c43b4329a6f')}
def sha(data):return hashlib.sha256(data).hexdigest()
def original(name):
    obj,h=PARENTS[name]
    p=SRC/(name+Path(obj).suffix)
    SRC.mkdir(parents=True,exist_ok=True)
    if not p.exists():p.write_bytes(subprocess.check_output(['git','show',obj],cwd=ROOT))
    if sha(p.read_bytes())!=h:raise ValueError('source identity mismatch: '+name)
    return p

HOOK=r'''
namespace Offline {
FILE *file; char buf[1<<18]; int phase=0,events=0;
void start(double& limit,unsigned long long& key){
    if(auto v=getenv("OFF_SECONDS"))limit=atof(v);
    if(auto v=getenv("OFF_SEED"))key=strtoull(v,nullptr,10);
    if(auto v=getenv("OFF_TRACE")){
        file=fopen(v,"wb"); if(!file)abort(); setvbuf(file,buf,_IOFBF,sizeof buf);
    }
}
void hit(double t,int n,const int* p,long long loops,long long work){
    if(!file)return;
    ++events;
    unsigned short a[502];a[0]=phase;for(int i=1;i<=n;++i)a[i]=p[i];
    fwrite(&t,8,1,file);fwrite(&loops,8,1,file);fwrite(&work,8,1,file);fwrite(a,2,n+1,file);
}
void done(double t,long long loops,long long steps,long long work){
    if(file&&fclose(file))abort();
    fprintf(stderr,"OFF %.8f %lld %lld %lld %d\n",t,loops,steps,work,events);
}
}
'''.replace('void start(double& limit,unsigned long long& key)','template<class U>void start(double& limit,U& key)')
def one(s,x,y):
    if s.count(x)!=1: raise ValueError((x,s.count(x)))
    return s.replace(x,y)
def instrument(s,branch):
    b=branch in ('Probe','Area')
    stats='walks,hops,trials' if b else 'chains,steps,scanned'
    hook=HOOK+'extern long long '+stats+';\n'
    s=one(s,'using namespace std;',hook+'using namespace std;')
    if b:
        s=one(s,'int main(){t0=clock();','int main(){t0=clock();Offline::start(LIMIT,randstate);')
        s=one(s,'best=sc;ans=st;imps++;','best=sc;ans=st;imps++;Offline::hit(elapsed(),n,ans.a,walks,trials);')
        s=one(s,'heatBath(elapsed()+','Offline::phase=1;heatBath(elapsed()+')
        s=one(s,'repairWalk(LIMIT);','Offline::phase=2;repairWalk(LIMIT);')
        s=one(s,'State &a=best>','Offline::done(elapsed(),walks,hops,trials);State &a=best>')
    else:
        s=one(s,'int main(){','int main(){Offline::start(LIMIT,seed);')
        s=one(s,'best=cur;bestVal=v;','best=cur;bestVal=v;Offline::hit(cpu(),n,best.a,chains,scanned);')
        s=one(s,'best=trial;bestVal=trial.value();','best=trial;bestVal=trial.value();Offline::hit(cpu(),n,best.a,chains,scanned);')
        s=one(s,'anneal(now,now+','Offline::phase=1;anneal(now,now+')
        s=one(s,'chained(LIMIT);','Offline::phase=2;chained(LIMIT);')
        s=one(s,'Loom::run(end);Flux::final(end);','Offline::phase=3;Loom::run(end);Flux::final(end);Offline::phase=4;')
        s=one(s,'auto& res=feasible?best:cheap;', 'Offline::done(cpu(),chains,steps,scanned);auto& res=feasible?best:cheap;')
    return s
def compile_solver(name,source,parent,flags=None):
    if flags is None: flags=['-O2','-std=gnu++23']
    BIN.mkdir(parents=True,exist_ok=True)
    exe=BIN/(name+'.exe'); meta=BIN/(name+'.json')
    h=sha(source.read_bytes())
    cc=os.environ.get('CXX','g++')
    spec=dict(name=name,source_sha=h,parent=list(parent),flags=list(flags),compiler=subprocess.check_output([cc,'--version']).decode().splitlines()[0])
    if meta.is_file() and exe.is_file() and json.loads(meta.read_text())==dict(spec,exe_sha=sha(exe.read_bytes())):return
    temp=exe.with_suffix('.next.exe')
    subprocess.run([cc,*flags,str(source),'-o',str(temp)],check=True,timeout=150)
    temp.replace(exe)
    meta.write_text(json.dumps(dict(spec,exe_sha=sha(exe.read_bytes())),indent=2)+'\n')
    print(name,h,flush=True)
def build(name,raw):
    p=original(name)
    if name=='n48':return
    if name=='Star' and not raw:raise ValueError('frozen source only, use --raw')
    label=name+'-raw' if raw else name
    if not raw:
        s=instrument(p.read_text(),name)
        p=SRC/(name+'-trace.cpp')
        p.write_bytes(s.encode())
    compile_solver(label,p,PARENTS[name])
if __name__=='__main__':
    a=argparse.ArgumentParser()
    a.add_argument('name',nargs='+',choices=PARENTS)
    a.add_argument('--raw',action='store_true')
    args=a.parse_args()
    for name in args.name:build(name,args.raw)
