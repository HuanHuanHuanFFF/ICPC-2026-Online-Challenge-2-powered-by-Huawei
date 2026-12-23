#!/usr/bin/env python3
"""Fixed-work diagnostics. Defaults to the 12 explicitly declared dev cases; never opens holdout."""
from pathlib import Path
import argparse,gzip,hashlib,json,subprocess,sys,statistics
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
sha=lambda b:hashlib.sha256(b).hexdigest()
p=argparse.ArgumentParser();p.add_argument('--binary',required=True,type=Path);p.add_argument('--dev',required=True,type=Path);p.add_argument('--out',required=True,type=Path);p.add_argument('--mode',choices=['strong','blind'],required=True);p.add_argument('--dense',action='store_true');p.add_argument('--pairs',action='store_true');p.add_argument('--width',type=int,default=32);p.add_argument('--cap',type=int,default=9);p.add_argument('--passes',type=int,default=1);p.add_argument('--filter',default='dev-');args=p.parse_args();args.out.mkdir(exist_ok=True,parents=True);cases=json.loads((V/'dev-manifest.json').read_text())['cases']
def run(bin,opts,inputb):return subprocess.run([bin,*opts],input=inputb,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True)
allr=[];binary=args.binary.resolve();finger=sha(binary.read_bytes())
for info in cases:
    name=info['id']
    if args.filter not in name:continue
    assert name.startswith('dev-')and '/' not in name
    inp=args.dev/(name+'.in');raw=inp.read_bytes();assert sha(raw)==info['sha256'];checker=Instance.read(inp)
    if args.mode=='strong':
        root=V/'runs/native-gale-dev'/name/'b0-native.out';rb=root.read_bytes();opts=['--root',str(root)]
    else:
        rb=run(binary,['--seed-only'],raw).stdout;opts=[]
    baseline=checker.judge(rb,True)
    opts2=['--width',str(args.width),'--cap',str(args.cap),'--passes',str(args.passes)]+(['--pairs']if args.pairs else [])+(['--dense']if args.dense else[])
    result=run(binary,opts+opts2,raw);judge=checker.judge(result.stdout,True);logs=[json.loads(line) for line in result.stderr.splitlines()]
    assert judge.get('reason') in ('ok','budget') and baseline.get('reason') in ('ok','budget')
    assert abs(float(judge['score'])-logs[-1]['best']['score'])<1e-10 and abs(float(baseline['score'])-logs[0]['base'])<1e-10
    order=lambda b:[int(x)for x in b.split()];baseord=order(rb);endord=order(result.stdout);adj=lambda o:set(zip(o,o[1:]))
    if baseline['legal']:assert judge['legal'] and float(judge['score'])>=float(baseline['score'])-1e-12
    row={'id':name,'input_sha':info['sha256'],'binary_sha':finger,'source_sha':sha((H/'duplex.cpp').read_bytes()),'settings':opts2,'root':baseline,'final':judge,'delta':float(judge['score'])-float(baseline['score']),'novel_arcs_vs_root':len(adj(endord)-adj(baseord)),'rounds':logs,'order':endord,'root_provenance':'archived native Gale first 4.52s solution; not free in a same-budget competition' if args.mode=='strong' else 'four input-only list schedules compared by true score; no witness or historical order'}
    allr.append(row);print(name,f"{row['delta']:+.9f}",'flips',len(logs[0]['best']['flipped_left_dates']),'new',row['novel_arcs_vs_root'],'evaluations',sum(s['examined']for s in logs),flush=True)
    with (args.out/'raw.jsonl.gz').open('wb') as f:f.write(gzip.compress((''.join(json.dumps(x,sort_keys=True)+'\n'for x in allr)).encode(),mtime=0))
scores=[r['delta']for r in allr];summary={'mode':args.mode,'same_total_time_measured':False,'scope':'selected own development generators, not official tests','cases':len(allr),'w_t_l':[sum(x>1e-12 for x in scores),sum(abs(x)<=1e-12 for x in scores),sum(x< -1e-12 for x in scores)],'mean_raw_gain':statistics.mean(scores),'median_raw_gain':statistics.median(scores),'true_budget_illegal_roots':sum(not x['root']['legal'] for x in allr),'true_budget_illegal_final':sum(not x['final']['legal'] for x in allr),'source_sha':allr[0]['source_sha'],'binary_sha':finger,'raw_sha':sha((args.out/'raw.jsonl.gz').read_bytes()),'settings':allr[0]['settings']}
(args.out/'summary.json').write_text(json.dumps(summary,sort_keys=True,indent=1)+'\n');print(summary,flush=True)
