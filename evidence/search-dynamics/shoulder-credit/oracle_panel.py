"""Original-input retally for all-third-site census or bounded endpoint polish. No online data or hidden inputs."""
from pathlib import Path
import argparse,sys,json,subprocess,gzip,tempfile,random,os,collections,statistics
from fixed_panel import sha,words,Instance,repo,v,here
def main():
 ap=argparse.ArgumentParser();ap.add_argument('mode',choices=['atlas','polish']);ap.add_argument('binary',type=Path);ap.add_argument('out',type=Path);ap.add_argument('--stages',default='mid,seedA');ap.add_argument('--dev',type=Path,default=Path('/tmp/cf2291a-validation-1219/dev'));ap.add_argument('--sweep',type=int,default=5);ap.add_argument('--cases',type=int,default=12);args=ap.parse_args();mid=words();cases=list(sorted(mid));random.Random(176611).shuffle(cases);cases=cases[:args.cases];manifest={x['id']:x for x in json.loads((v/'dev-manifest.json').read_text())['cases']};binary=args.binary.resolve();bh=sha(binary.read_bytes());stages=args.stages.split(',');summary=[]
 with gzip.open(args.out,'wt',compresslevel=7)as out,tempfile.TemporaryDirectory()as tmp:
  td=Path(tmp)
  for case in cases:
   ip=args.dev/(case+'.in');data=ip.read_bytes();assert sha(data)==manifest[case]['sha256'];inst=Instance.read(ip)
   for stage in stages:
    src='earlier-root'if stage=='mid'else str((v/'runs/native-gale-dev'/case/('b0-'+stage+'.out')).relative_to(repo));root=mid[case]if stage=='mid'else(repo/src).read_bytes();start=inst.judge(root,True);assert start['legal'];(td/'root').write_bytes(root);cmd=[str(binary),str(td/'root')];
    if args.mode=='polish':cmd.append(str(args.sweep))
    p=subprocess.run(cmd,input=data,capture_output=True,timeout=180);assert p.returncode==0,(case,stage,p.returncode,p.stdout[-500:],p.stderr);rows=[];wo={};prefix={'atlas':('W','P'),'polish':('WORD',)}[args.mode]
    for l in p.stdout.splitlines():
     u=l.decode().split();
     if u[0]in prefix:
      if args.mode=='atlas':k=(u[0],int(u[1]));words0=u[2:]
      else:k=(int(u[1]),int(u[2]));words0=u[3:]
      w=(' '.join(words0)+'\n').encode();qq=inst.judge(w,True);assert qq['legal'];wo[k]=dict(check=qq,word=w.decode().strip())
     elif u[0]=='ARC':rows.append({k:(float(x)if k in('all','paid','start')else int(x))for k,x in zip('id i j sites real included positive paid_positive best_site paid_site who all paid start'.split(),u[1:])})
     elif u[0]=='ROUND':rows.append({k:(float(x)if k in('near','alone','complex','start','control','overall')else int(x))for k,x in zip('id novel branches replays tested geometry near alone complex start control overall'.split(),u[1:])})
    if args.mode=='atlas':
     gp=lambda typ:[w['check']for (a,k),w in wo.items()if a==typ];bestall=max([float(start['score'])]+[float(w['score'])for w in gp('W')]);bestpaid=max([float(start['score'])]+[float(w['score'])for w in gp('P')]);extra=bestall-bestpaid;full=bestall-float(start['score']);nsource=sum(r['positive']>0 for r in rows)
    else:
     final=str(wo[max(k for k in wo if k[1]==3)]['check']['score']);full=float(final)-float(start['score']);extra=float(wo[0,3]['check']['score'])-float(wo[0,2]['check']['score']);nsource=len(rows)
    print(args.mode,case,stage,len(rows),nsource,round(full,8),round(extra,8),flush=True);r=dict(mode=args.mode,case=case,stage=stage,root_source=src,input_sha256=sha(data),binary_sha256=bh,root_check=start,root=root.decode().strip(),num=nsource,headroom=full,extra=extra,rows=rows,certificates=[dict(key=list(k),**w)for k,w in wo.items()]);out.write(json.dumps(r,separators=(',',':'))+'\n');out.flush();summary.append(dict(case=case,stage=stage,num=nsource,headroom=full,extra=extra))
 q={}
 for stage in stages:
  z=[r for r in summary if r['stage']==stage];q[stage]=dict(cases=len(z),positive_full=sum(x['headroom']>1e-10 for x in z),mean_full=statistics.mean(x['headroom']for x in z),max_full=max(x['headroom']for x in z),strict_extra=sum(x['extra']>1e-10 for x in z),mean_extra=statistics.mean(x['extra']for x in z),max_extra=max(x['extra']for x in z),cases_table=z)
 args.out.with_suffix('').with_suffix('.summary.json').write_text(json.dumps(q,indent=2)+'\n')
if __name__=='__main__':main()
