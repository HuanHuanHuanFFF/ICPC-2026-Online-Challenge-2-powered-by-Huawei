#!/usr/bin/env python3
"""Same-actual-seed, same-work bought contact lock experiment. No future permutation enters generation."""
from pathlib import Path
from fixed_panel import sha,words,repo,v,here,Instance,summary
import sys,os,tempfile,gzip,subprocess,json,random,statistics,collections,itertools,argparse
def main():
 ap=argparse.ArgumentParser();ap.add_argument('bin',type=Path);ap.add_argument('out',type=Path);ap.add_argument('--stage',default='mid');ap.add_argument('--depth',type=int,default=3);ap.add_argument('--cap',type=int,default=15000000);ap.add_argument('--permille',type=int,default=180);ap.add_argument('--seed',default='71837799,2678325991');ap.add_argument('--modes',default='0,1,2,3,4,5');ap.add_argument('--cases',type=int,default=12);ap.add_argument('--dev',type=Path,default=Path('/tmp/cf2291a-validation-1219/dev'));ap.add_argument('--fresh',type=Path,default=Path('/tmp/cf-shoulder-1219'));a=ap.parse_args();mid=words();stage=a.stage;binary=a.bin.resolve();h=sha(binary.read_bytes());rows=[];seeds=list(map(int,a.seed.split(',')));modes=list(map(int,a.modes.split(',')))
 if stage.startswith('warm'):
  bn=stage[4:];jobs=[(p.stem,p,a.fresh/'roots'/(p.stem+'.nativewarm'))for p in sorted((a.fresh/'gen').glob(f'shoulder-*-{bn}-0.in'))]
 else:jobs=[(c,a.dev/(c+'.in'),mid[c]if stage=='mid'else v/'runs/native-gale-dev'/c/('b0-'+stage+'.out'))for c in sorted(mid)]
 random.Random(617734).shuffle(jobs)
 with gzip.open(a.out,'wt',compresslevel=8)as out,tempfile.TemporaryDirectory()as dd:
  td=Path(dd);rootf=td/'root';capf=td/'capture'
  for case,inp,rf in jobs[:a.cases]:
   root=rf if isinstance(rf,bytes)else rf.read_bytes();rootf.write_bytes(root);data=inp.read_bytes();ins=Instance.read(inp);ch=ins.judge(root,True);assert ch['legal'];jobs2=list(itertools.product(seeds,modes));random.Random(717).shuffle(jobs2);by={};cons={}
   for seed,mode in jobs2:
    capf.write_text('');p=subprocess.run([str(binary),str(rootf),str(mode),str(a.cap),str(seed)],input=data,capture_output=True,env=dict(os.environ,SHOULDER_CAPTURE=str(capf),RIVET_STEPS=str(a.depth),RIVET_PERMILLE=str(a.permille)),timeout=180);assert p.returncode==0,(case,seed,mode,p.returncode,p.stdout[-200:],p.stderr[-500:]);lines=p.stderr.decode().splitlines();me=summary(next(x for x in lines if x.startswith('RIVET ')));assert me['work']==a.cap and me['mode']==mode;wds={k.decode():w+b'\n'for s in capf.read_bytes().splitlines()for k,_,w in[s.partition(b' ')]};assert wds['root']==root and p.stdout==wds['final'];checks={k:ins.judge(w,True)for k,w in wds.items()};assert all(x['legal']for x in checks.values());ta=[tuple(map(int,l.split()[1:]))for l in lines if l.startswith('TARGET ')];pr=[tuple(map(int,l.split()[1:]))for l in lines if l.startswith('PROTECTED ')];arcs=lambda w:set(zip(map(int,w.split()),map(int,w.split()[1:])));E0=arcs(root);E1=arcs(wds['child']);ef=arcs(wds['final']);el=arcs(wds['lane']);aa0,bb0=set(ta),set(pr);assert (len(aa0),len(bb0),len(ef&aa0),len(el&aa0),len(el&bb0),len(ef&bb0))==tuple(me[k]for k in ('targets','protected','targetFinal','targetLane','protectedLane','protectedFinal'));assert aa0<=E1 and bb0<=E1 and not aa0&E0;assert (mode!=3 or aa0==bb0)and(mode!=4 or bb0<=E0)and(mode!=5 or not bb0&E0)
    if mode:cons[seed,mode]=(wds['child'],ta)
    if mode>=2:assert wds['start']==wds['child']
    if mode<=1:assert wds['start']==root
    by[seed,mode]=checks['final']['order_sha256'];raw=dict(case=case,stage=stage,input_sha256=sha(data),binary_sha256=h,depth=a.depth,work=a.cap,permille=a.permille,seed=seed,mode=mode,metrics=me,target=ta,protected=pr,new_arcs=len(E1-E0),new_arcs_final=len((E1-E0)&ef),words={k:w.decode().strip()for k,w in wds.items()},checks=checks);out.write(json.dumps(raw,separators=(',',':'))+'\n');out.flush();rows.append(raw)
   assert all(next(iter(cons.values()))==v for v in cons.values());assert all(by[s,0]==by[s,1]for s in seeds if 0 in modes and 1 in modes);print(stage,case,rows[-1]['new_arcs'],rows[-1]['metrics']['steps'],flush=True)
 def ls(k):
  return [r for r in rows if r['mode']==k]
 def num(r,t):
  return float(r['checks'][t]['score'])
 def by_graph(vals):
  g=collections.defaultdict(list)
  for c,v in vals:g[c].append(v)
  v=[statistics.mean(x)for x in g.values()];return dict(mean=statistics.mean(v),median=statistics.median(v),WTL=[sum(z>1e-12 for z in v),sum(abs(z)<=1e-12 for z in v),sum(z< -1e-12 for z in v)],per_graph={c:statistics.mean(z)for c,z in g.items()})
 ss={};idx={(k['case'],k['seed'],k['mode']):k for k in rows};desc={}
 for l,b in [(2,1),(3,1),(3,2),(4,2),(3,4),(5,2),(3,5)]:
  if l not in modes or b not in modes:continue
  for t in ('final','lane'):
   ss[f'{l}-{b}:{t}']=by_graph([(r['case'],num(r,t)-num(idx[r['case'],r['seed'],b],t))for r in ls(l)])
 for m in modes:
  z=ls(m);desc[m]=dict(runs=len(z),graphs=len(set(r['case']for r in z)),steps=sum(r['metrics']['steps']for r in z),targets=sum(r['metrics']['targets']for r in z),protected=sum(r['metrics']['protected']for r in z),lockProbes=sum(r['metrics']['lockChecks']for r in z),lockMisses=sum(r['metrics']['misses']for r in z),rejections=sum(r['metrics']['reject']for r in z),matchingShortages=sum(r['metrics']['missing']for r in z),targetsLane=sum(r['metrics']['targetLane']for r in z),targetsFinal=sum(r['metrics']['targetFinal']for r in z),fallback=sum(r['metrics']['oldfallback']for r in z),enter_vs_parent=statistics.mean(num(r,'start')-num(r,'root')for r in z),lane_vs_parent=statistics.mean(num(r,'lane')-num(r,'root')for r in z))
 a.out.with_suffix('').with_suffix('.summary.json').write_text(json.dumps(dict(contrast=ss,actual=desc),indent=2)+'\n')
if __name__=='__main__':main()
