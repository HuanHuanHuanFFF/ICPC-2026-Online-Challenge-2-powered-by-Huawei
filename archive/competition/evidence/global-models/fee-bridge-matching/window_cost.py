from pathlib import Path
import gzip,json,os,statistics,subprocess as sp,sys,tempfile
from triple_starts import starts,arch,sha
sys.path.insert(0,str(arch));from checker import Instance
nexe,cexe,indir,bank,dest=sys.argv[1:];bank=Path(bank);frozen=list(map(json.loads,gzip.open(bank,'rt')));assert len(frozen)==24
hist=Path(__file__).resolve().parents[2]/'search-dynamics/independent-calendar-continuation/development.jsonl.gz';pastref={(r['case'],r['seed']):r for r in map(json.loads,gzip.open(hist,'rt')) if r['arm']=='blind' and r['budget']==3000000}
al=starts('blind');rows=[];dest=Path(dest)
def ticks(stderr):return {k:int(v)for k,v in (q.split('=')for l in stderr.decode().splitlines()if l.startswith('MICROCOST ')for q in l.split()[1:])}
with tempfile.TemporaryDirectory(prefix='cf-window-component-')as tmp:
 d=Path(tmp);past=d/'past';root=d/'root'
 for rec in frozen:
  case=rec['case'];f=Path(indir)/(case+'.in');ib=f.read_bytes();assert sha(ib)==rec['input_sha256'];orig=al[case];past.write_bytes(b'root '+orig+b'donor '+orig);ref=pastref[case,rec['seed']];I=Instance.read(f)
  root.write_text(rec['lanes']['P']['word']+'\n');extra=rec['native_extra_ticket_overtake_bracket'][1];decision=rec['lanes']['C']['adopted'];nt=[];ct=[];envs={**os.environ,'CF_COST_EXTRA':str(extra)}
  for rep in range(3):
   for task in (('C','P') if rep%2==0 else ('P','C')):
    if task=='P':
     if not decision:continue
     a=sp.run(['nice','-n','16','taskset','-c','5',nexe,str(past),'0','3000000',str(rec['seed'])],input=ib,capture_output=True,env=envs,timeout=160);assert a.returncode==0,(case,a.stderr[-500:])
     m={k:v for k,v in(q.split('=')for l in a.stderr.decode().splitlines()if l.startswith('FIXED ')for q in l.split()[1:])};assert all(m[k]==str(ref['work'][k])for k in ('actual','nativePackets','nativeApplied'))and I.judge(a.stdout,True)['order_sha256']==ref['end']['order_sha256']
     x=ticks(a.stderr);assert x['cps']==1000000 and x['ticks']>0;nt.append(x['ticks'])
    else:
     a=sp.run(['nice','-n','16','taskset','-c','5',cexe,str(f),str(root),'4'],capture_output=True,timeout=160);assert a.returncode==0,(case,a.stderr[-500:]);y=json.loads(a.stdout)['all'];assert all(y[k]==v for k,v in rec['cycle_counts'].items());assert not decision or y['cycle']==rec['lanes']['C']['ops'][0]
     x=ticks(a.stderr);assert x['cps']==1000000 and x['ticks']>0;ct.append(x['ticks'])
  n=statistics.median(nt)if nt else None;c=statistics.median(ct);rows.append(dict(case=case,seed=rec['seed'],cycle_adopted=decision,observed_native_extra=extra if decision else None,native_median_us=n,cycle_median_us=c,ratio=c/n if n else None,native_raw_us=nt,cycle_raw_us=ct));r=[v['ratio']for v in rows if v['ratio'] is not None];out=dict(description='Single-core development components only; not a formal deadline or an official time.',applicable=len(r),cycle_cost_exceeds_native_to_sampled_threshold=sum(y>1 for y in r),ratio_min_median_max=[min(r),statistics.median(r),max(r)]if r else [],raw=rows,broots_sha256=sha(bank.read_bytes()),instrumented_binaries=[sha(Path(x).read_bytes())for x in (nexe,cexe)]);temp=dest.with_name(dest.name+'.tmp');temp.write_text(json.dumps(out,indent=2,sort_keys=True)+'\n');temp.replace(dest);print(case,rec['seed'],extra,c,n,flush=True)
