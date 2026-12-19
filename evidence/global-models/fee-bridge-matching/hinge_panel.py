from pathlib import Path
import gzip,hashlib,json,subprocess as sp,sys,tempfile
here=Path(__file__).resolve().parent;arch=here.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(arch));from checker import Instance
sha=lambda b:hashlib.sha256(b).hexdigest()
def main():
 h3,control,rawdir,dst,cohort=sys.argv[1:];rawdir=Path(rawdir);dst=Path(dst);caseInfo={x['id']:x for x in json.loads((arch/'dev-manifest.json').read_text())['cases']}
 from triple_starts import starts
 frozen=starts(cohort)
 rows=[]
 with tempfile.TemporaryDirectory(prefix='cf-hinge-panel-')as td:
  root=Path(td)/'root.out'
  for case,buf in sorted(frozen.items()):
   root.write_bytes(buf);file=rawdir/(case+'.in');ih=sha(file.read_bytes());assert ih==caseInfo[case]['sha256'];instance=Instance.read(file);baseline=instance.judge(buf,True);assert baseline['legal'];pi=list(map(int,buf.split()))
   r=json.loads(sp.check_output(['nice','-n','16','taskset','-c','5',h3,file,root]));cmp=json.loads(sp.check_output(['nice','-n','16','taskset','-c','5',control,file,root,'1']))
   r.update(case=case,cohort=cohort,input_sha256=ih,root_sha256=sha(buf),pair_control=dict(single_gain=cmp['single_gain'],pair_gain=cmp['gain'],pair_positive=cmp['positive'],pair_moves=cmp.get('moves'),pair_true_rank_tangents=cmp['positive_tangent']))
   checks=[]
   for ep in ([r['winner']]if r.get('winner')else [])+r['rebate_examples']:
    arr=pi[:]
    for a,b,w in ep['moves']:assert w==1;arr[a],arr[b]=arr[b],arr[a]
    q=instance.judge((' '.join(map(str,arr))+'\n').encode(),True);st=ep['states'][7];assert (q['C']-baseline['C'],q['G_milli']-baseline['G_milli'],q['R_milli']-baseline['R_milli'])==tuple(st[:3]);assert int(q['legal'])==st[3];checks.append({'legal':q['legal'],'score':q['score'],'order_sha256':q['order_sha256']})
   r['independent_displayed_final_states']=checks;rows.append(r)
   dat=(''.join(json.dumps(x,sort_keys=True,separators=(',',':'))+'\n' for x in rows)).encode();tmp=dst.with_name(dst.name+'.temp');tmp.write_bytes(gzip.compress(dat,compresslevel=9,mtime=0));tmp.replace(dst)
   print(case,cohort,r['pivots_with_compatible_double_rebate'],r['pivots_with_positive_top_sum'],r['true_positive'],r['gain'],cmp['gain'],flush=True)
if __name__=='__main__':main()
