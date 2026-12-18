import hashlib,json,os,resource,signal,subprocess,sys,time
from pathlib import Path
p=Path(__file__).resolve().parent
bench=p.parents[1]; root=bench.parent
sys.path.insert(0,str(bench))
from judge import Instance
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
old=root/'src/CycleWeir-live.cpp'; new=root/'src/CycleWeirFlex-live.cpp'
raw=new.read_text()
hot='''       const bool a0=l&&desc[x][l],b0=r&&anc[x][r];
       if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))continue;
       const auto e=E[l][x]+E[x][r]-old;
       double merit=value(G,cross(i,j),e)+(1-fund)*G*invB*cross(i,j)-14500.*(a0+b0);'''
cold='''       if((l&&anc[x][l])||(r&&desc[x][r]))continue;
       const auto e=E[l][x]+E[x][r]-old;
       double merit=value(G,cross(i,j),e)+(1-fund)*G*invB*cross(i,j);'''
assert raw.count(hot)==1 and raw.replace(hot,cold)==old.read_text()
if len(sys.argv)>1:
 s='#include <unistd.h>\n#include <sys/wait.h>\n'+raw
 s=s.replace('inline double cpu(){return clock()*(1./CLOCKS_PER_SEC);}', '''static double offsetCPU; static int role; static bool legacy; static int rotateRole;
inline double cpu(){return clock()*(1./CLOCKS_PER_SEC)+offsetCPU;}''')
 s=s.replace(hot,'''       const bool a0=l&&desc[x][l],b0=r&&anc[x][r];
       if(legacy ? ((l&&anc[x][l])||(r&&desc[x][r])) : ((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r)))continue;
       const auto e=E[l][x]+E[x][r]-old;
       double merit=value(G,cross(i,j),e)+(1-fund)*G*invB*cross(i,j)-(legacy?0.:14500.*(a0+b0));''')
 a='''   weave=true;Plan q;
   if(CycleWeir::run(q,best,0,min(end-.084,now+.164))&&q.value()>bestVal+1.e-13){
     cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
   }'''
 b='''   weave=true;Plan q;const double stamp0=cpu(); const Plan pre=best;
   fflush(nullptr);
   for(int i=0;i<3;++i){
     int choice=2+(i+rotateRole)%3;pid_t ch=fork();
     if(ch==0){role=choice;break;}
     if(ch<0){perror("FORK");exit(17);}
     int status=-1;int got=waitpid(ch,&status,0);
     if(got<0||!WIFEXITED(status)||WEXITSTATUS(status)){fprintf(stderr,"FAILED_ROLE %d\\n",choice);exit(18);}
   }
   if(!role)role=1;
   legacy=role==3;
   offsetCPU=stamp0-clock()*(1./CLOCKS_PER_SEC);
   const uint64_t seed0=seed;
   const bool found=CycleWeir::run(q,best,0,min(end-.084,now+.164))&&q.value()>bestVal+1.e-13;
   int moved=0;for(int i=1;found&&i<=n;++i)moved+=q.a[i]!=pre.a[i];
   const bool apply=found&&role!=2;
   if(apply){cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];}
   fprintf(stderr,"SITE %d %llu %lld %d %d %d %d %lld %d %d %d %d %d %.9f\\n",role,(unsigned long long)seed0,pre.c,pre.g,pre.e,found,apply,found?q.c:0,found?q.g:0,found?q.e:0,moved,CycleWeir::tried,CycleWeir::newSets,cpu()-stamp0);'''
 assert s.count(a)==1;s=s.replace(a,b)
 s=s.replace('int main(){read();','int main(){if(const char* r=getenv("ROOT_SEED"))seed=strtoull(r,nullptr,10);rotateRole=seed%3;read();',1)
 a='for(int i=1;i<=n;++i)printf("%d%c",res.a[i]," \\n"[i==n]);}'
 assert s.count(a)==1;s=s.replace(a,'''printf("%d %.9f",role,cpu());for(int i=1;i<=n;++i)printf(" %d",res.a[i]);puts("");}''')
 (p/'presite.cpp').write_text(s);sys.exit(0)
H=bench/'cross_family'
cases=json.loads((H/'manifest.json').read_text())
inputs=[(c,seed)for seed in (16803349639321608677,939274108232229551)for c in cases]
exe=p/'presite';dig=sha(exe)
(p/'plan.json').write_text(json.dumps(dict(legacy=sha(old),flex=sha(new),own=sha(p/'presite.cpp'),binary=dig,cases=inputs,modes={'1':'FLEX','2':'FLEX-HOLD','3':'OLD','4':'FLEX-REPEAT'}),indent=2)+'\n')
with (p/'runs.jsonl').open('x')as f:
 for i,(c,seed) in enumerate(inputs):
  loc=H/'inputs'/c['file']; data=loc.read_bytes();assert sha(loc)==c['sha256']; J=Instance(loc)
  q=subprocess.Popen([exe],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,start_new_session=True,env={**os.environ,'ROOT_SEED':str(seed)})
  try:out,err=q.communicate(data,timeout=30)
  except subprocess.TimeoutExpired:
   os.killpg(q.pid,signal.SIGKILL);out,err=q.communicate()
  (p/f'{i}.out').write_bytes(out);(p/f'{i}.trace').write_bytes(err)
  arms={}
  for l in out.splitlines():
   r=l.split()
   if len(r)==J.n+2:arms[int(r[0])]=dict(cpu=float(r[1]),**J.judge(b' '.join(r[2:])))
  print(json.dumps(dict(case=c,seed=seed,rc=q.returncode,arms=arms,trace=err.decode())),file=f,flush=True)
