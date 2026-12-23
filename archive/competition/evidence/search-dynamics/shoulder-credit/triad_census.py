#!/usr/bin/env python3
from pathlib import Path
import argparse,subprocess,tempfile,json,gzip,collections,math,random,statistics
from fixed_panel import sha,words,Instance,repo,v,here,summary

def main():
 a=argparse.ArgumentParser();a.add_argument('binary',type=Path);a.add_argument('out',type=Path);a.add_argument('--stages',default='mid,seedA,warm1');a.add_argument('--gate',type=int,nargs='+',default=[0,2]);a.add_argument('--cases',type=int,default=12);a.add_argument('--dev',type=Path,default=Path('/tmp/cf2291a-validation-1219/dev'));a.add_argument('--fresh',type=Path,default=Path('/tmp/cf-shoulder-1219'));args=a.parse_args();mid=words();cases=list(sorted(mid));random.Random(22870).shuffle(cases);cases=cases[:args.cases];stages=args.stages.split(',');binary=args.binary.resolve();bh=sha(binary.read_bytes());reports=[]
 with tempfile.TemporaryDirectory()as tmp,gzip.open(args.out,'wt',compresslevel=7)as out:
  td=Path(tmp)
  for stage in stages:
   if stage=='warm1':jobs=[(c.stem,c, args.fresh/'roots'/(c.stem+'.nativewarm'))for c in sorted((args.fresh/'gen').glob('shoulder-*-01-0.in'))]
   else:jobs=[(c,args.dev/(c+'.in'),mid[c]if stage=='mid'else v/'runs/native-gale-dev'/c/('b0-'+stage+'.out'))for c in cases]
   for case,inp,ref in jobs:
    root=ref if isinstance(ref,bytes)else ref.read_bytes();data=inp.read_bytes();ins=Instance.read(inp);r=ins.judge(root,True);assert r['legal'];(td/'root').write_bytes(root);rawlogs={};gR=int(r['Q_milli'])+int(r['G_milli']);obj=math.log(max(gR,1))-int(r['C'])/int(r['B'])-.000002*int(r['R_milli'])
    for branch in args.gate:
     p=subprocess.run([str(binary),str(td/'root'),str(branch)],input=data,capture_output=True,timeout=300);assert p.returncode==0,(case,stage,branch,p.returncode,p.stderr[-400:]);line=next(s for s in p.stderr.decode().splitlines()if s.startswith('SHOULDER '));kv=summary(line);assert not kv['guard'];picked={}
     for s in p.stdout.decode().splitlines():
      z=s.split();assert z[0]=='PICK';arm=int(z[1]);
      if len(z)==2:continue
      actual=ins.judge((' '.join(z[9:])+'\n').encode(),True);x,y,w,pin,C,G,R=map(int,z[2:9]);assert actual['legal']and actual['C']==C and actual['Q_milli']+actual['G_milli']==G and actual['R_milli']==R and pin>=2 and(arm!=2 or pin==3);picked[arm]=dict(port=[x,y],span=w,pins=pin,checked=actual,word=' '.join(z[9:]))
     val=lambda arm:max(0.,float(picked[arm]['checked']['score'])-float(r['score']))if arm in picked else 0.;noun=(0 if kv['unseenAll']< -1e60 else float(r['score'])*max(0.,math.expm1(kv['unseenAll']-obj)));noun2=(0 if kv['unseenTwo']< -1e60 else float(r['score'])*max(0.,math.expm1(kv['unseenTwo']-obj)));row=dict(stage=stage,case=case,gate=branch,input_sha256=sha(data),binary_sha256=bh,root=r,root_word=root.decode().strip(),telemetry={k:kv[k]for k in ('rings','fullTried','partialTried','fullFeasible','partialFeasible','unmarkedFull','unmarkedPartial','plusFull','plusPartial','unseenAll','unseenTwo','legal4','legal6')},gain3=val(2),gain2=val(3),gain_no_prior3=noun,gain_no_prior2=noun2,picked=picked);rawlogs[branch]=row;out.write(json.dumps(row,separators=(',',':'))+'\n');out.flush();reports.append(row);print(stage,case,branch,kv['rings'],kv['fullFeasible'],kv['partialFeasible'],round(row['gain3'],6),round(row['gain2'],6),flush=True)
    if 0 in rawlogs and 2 in rawlogs:assert rawlogs[2]['gain2']+1e-11>=rawlogs[0]['gain2'] and rawlogs[2]['gain3']+1e-11>=rawlogs[0]['gain3'];
 res={}
 for stage in stages:
  for gate in args.gate:
   r=[x for x in reports if x['stage']==stage and x['gate']==gate];res[f'{stage}:{gate}']=dict(cases=len(r),sum_counts={k:sum(x['telemetry'][k]for x in r)for k in ('rings','fullTried','partialTried','fullFeasible','partialFeasible','unmarkedFull','unmarkedPartial','plusFull','plusPartial','legal4','legal6')},outcomes={k:dict(positive=sum(x[k]>1e-10 for x in r),mean=statistics.mean(x[k]for x in r),maximum=max(x[k]for x in r))for k in ('gain3','gain2','gain_no_prior3','gain_no_prior2')})
 args.out.with_suffix('').with_suffix('.summary.json').write_text(json.dumps(res,indent=2)+'\n')
if __name__=='__main__':main()
