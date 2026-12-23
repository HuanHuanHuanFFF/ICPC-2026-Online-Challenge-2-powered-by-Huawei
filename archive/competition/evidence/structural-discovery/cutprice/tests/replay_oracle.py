"""ANSWER-CONDITIONED decodability & first width prune; never used by blind binary search mode."""
from pathlib import Path
import json,csv,subprocess,argparse
from oracleGates import cover
b=Path(__file__).resolve().parents[1];art=b.parent/'artifact';m=json.loads((b/'frozen/dev_index.json').read_text())
def main(width,tag):
 dest=b/'runs'/tag;dest.mkdir(parents=True,exist_ok=True);f=dest/'oracle.csv';out=f.open('w');fields='case t width n desc gates ans_slot_nodes feasible_run band nodes terminals feasibles firstdrop lower_rank tie_rank levels generated_score parent_score target_score improved'.split();w=csv.DictWriter(out,fieldnames=fields);w.writeheader()
 for row in m:
  i=row['i'];paths=[tuple(map(int,l.split()[2:]))for l in (art/'recdata'/f'{i}.log').read_text().splitlines()if l.startswith('REC ')];end=tuple(map(int,(art/'recdata'/f'{i}.out').read_text().split()))
  if end!=paths[-1]:paths.append(end)
  graph=b.parent/'inputs/h10-independent'/row['graph']
  for t,(p,q)in enumerate(zip(paths,paths[1:])):
   v,d,gg=cover(p,q,True,True)
   if v>2:continue
   pr=dest/'known_before.order';tr=dest/'known_after.order';pr.write_text(' '.join(map(str,p)));tr.write_text(' '.join(map(str,q)))
   gs=[str(a)+':'+','.join(map(str,q[a:a+h]))for a,h in gg]
   rr=subprocess.run([b/'runs/cutprice','oracle',graph,pr,str(width),'500','500',tr,*gs],check=True,capture_output=True,text=True,timeout=12);vv=rr.stdout.strip().split()
   assert vv[0]=='ORACLE' and len(vv)==13
   keys=fields[7:-1];rec=dict(zip(keys,vv[1:]));rec.update(case=i,t=t,width=width,n=len(p),desc=d,gates=v,ans_slot_nodes=';'.join(gs),improved=float(vv[10])>float(vv[11])+1e-10)
   w.writerow(rec);out.flush()
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('width',type=int);ap.add_argument('tag');a=ap.parse_args();main(a.width,a.tag)
