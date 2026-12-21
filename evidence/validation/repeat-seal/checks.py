#!/usr/bin/env python3
from pathlib import Path
from hashlib import sha256
import time,sys,os,subprocess,resource,json
src,repo,temp,out=map(Path,sys.argv[1:5]);temp.mkdir(exist_ok=True,parents=True);out.mkdir(exist_ok=True,parents=True);h=lambda x:sha256(x.read_bytes()).hexdigest();engine=repo/'engine_math';old=engine/'Gale.cpp';fixed=engine/'score-reuse/record_clock.cpp' # state-logger actual link material checked below
receipt=[];cpu_core=min(os.sched_getaffinity(0));os.sched_setaffinity(0,{cpu_core})
def run(label,cmd,inp=None,env=None,limit=0):
 o=temp/(label+'.out');e=temp/(label+'.err');start=time.monotonic();pid=os.fork();
 if pid==0:
  with (inp.open('rb') if inp else open('/dev/null','rb'))as fi,o.open('wb')as fo,e.open('wb')as fe:
   os.dup2(fi.fileno(),0);os.dup2(fo.fileno(),1);os.dup2(fe.fileno(),2);resource.setrlimit(resource.RLIMIT_CORE,(0,0));
   if limit:resource.setrlimit(resource.RLIMIT_CPU,(limit,limit));resource.setrlimit(resource.RLIMIT_AS,(256*1024**2,256*1024**2))
   os.execvpe(str(cmd[0]),list(map(str,cmd)),os.environ|(env or {}))
 _,status,ru=os.wait4(pid,0);r={'stage':label,'argv':list(map(str,cmd)),'exit':os.waitstatus_to_exitcode(status),'user':ru.ru_utime,'sys':ru.ru_stime,'wall':time.monotonic()-start,'rss':ru.ru_maxrss,'stdout':h(o),'stderr':h(e),'core':cpu_core};receipt.append(r);(out/'checked.json').write_text(json.dumps(receipt,indent=2)+'\n');print(label,r['exit'],round(r['wall'],4),flush=True);assert r['exit']==0,(r,e.read_text()[-3200:]);return o,e,r
G=repo/'lead/fixed-gale-width-gate/owned-inputs/01-chain-braid.in';T=repo/'engine_storage/singleton/ordinary01-clock.raw';E=repo/'engine_storage/singleton/record.out';R=engine/'fee-det/out/replay-0-old.states';S=engine/'score-reuse/state.o';assert [h(x)for x in (G,T,E,R)]==['dae122be38535ce5a38d085c01e5b078f748394d889912394a2430c93e2cefba','056833e5b7ab3ad1979b1f4fb3c873802b7610fc7acf13243e3247c36d983f1b','85a3d7fee5585ca699a3c2445e6bd955cc560540feac363cf09b7acd544ae7ed','1fd41dda95e1646b278717b2ebd0b5e76e3ab125741f42b69ed0903021540f20']
# Same compiler/runtime as prior 49,436-call complete reference. Compile fresh production, separate checked observer.
base=src.read_text();seek='if(!memo.empty()&&v==memo){int k=1<<v.size();';assert base.count(seek)==1;obs=base.replace('qd Folio{qD J stage,hit,names,stopped,made;','qd Folio{static long long rh,rc,rr; qD J stage,hit,names,stopped,made;');assert obs!=base;obs=obs.replace(seek,seek+'++rh;');seek2='for(int s=0;s<k;s+=8)if(cpu()+.0005>stop){stopped++;return;}';obs=obs.replace(seek2,seek2.replace('stopped++;','++rc;stopped++;'));obs=obs.replace('names++;joins+=k*m;return;','names++;joins+=k*m;rr+=k*m;return;');key='zv res=ak?bq::dz(ah):am;';assert obs.count(key)==1;obs=obs.replace(key,key+'fprintf(stderr,"memo_hits=%lld memo_clips=%lld memo_states=%lld\\n",Folio::rh,Folio::rc,Folio::rr);');obsf=temp/'observed.cpp';obsf.write_text(obs)
for tag,s in [('release',src),('observer',obsf)]:
 ob=temp/(tag+'.o');run('compile-'+tag,['g++','-std=gnu++23','-O2','-pipe','-c',s,'-o',ob]);run('link-'+tag,['g++',ob,S,'-Wl,--wrap=clock','-o',temp/(tag+'-tape')]);
 if tag=='release':run('link-native-release',['g++',ob,'-o',temp/'release']);
 state=temp/(tag+'.states');o,e,r=run('fixed-ordinary01-'+tag,[temp/(tag+'-tape')],G,{'FIXED_TAPE':str(T),'SCORE_LEDGER':str(state)},45);assert o.read_bytes()==E.read_bytes() and state.read_bytes()==R.read_bytes();r['state_sha']=h(state);r['state_fields']=len(state.read_bytes())//8;r['fixed_receipt']=e.read_text().splitlines();assert 'calls=49436 final_rng=17436218385131850393 packets=29232 eval=47425377'in r['fixed_receipt'];r['cpp_sha']=h(s);r['object_sha']=h(ob);r['elf_sha']=h(temp/(tag+'-tape'));(out/'checked.json').write_text(json.dumps(receipt,indent=2)+'\n')
print('ok',flush=True)
