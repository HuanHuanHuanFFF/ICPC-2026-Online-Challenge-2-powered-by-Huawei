"""Runs sequentially. Reads only frozen input/parent; no future file read. External CPU pin required."""
from pathlib import Path
import subprocess,json,os,argparse,time,csv,hashlib
b=Path(__file__).resolve().parents[1]
def main(a):
 idx=json.loads((b/'frozen/dev_index.json').read_text());wd=b/'runs'/a.tag;wd.mkdir(parents=True,exist_ok=True)
 for row in idx:
  i=row['i']
  if i not in a.ids:continue
  f=b.parent/'inputs/h10-independent'/row['graph'];rt=b/'frozen'/f'{i}.root';supply=b/'frozen'/f'{i}.supply'
  assert hashlib.sha256(rt.read_bytes()).hexdigest()==row['root_sha256'];assert hashlib.sha256(supply.read_bytes()).hexdigest()==row['bank_sha256']
  for v in a.arms:
   cm,prior=map(int,v.split(':'));stem=f'{i}-m{cm}-p{prior}';end=wd/(stem+'.end');allroutes=wd/(stem+'.routes');log=wd/(stem+'.tsv')
   if end.exists()and 'END' in log.read_text():continue
   args=[a.exe,'search',f,rt,str(20261218+i),str(a.cnt),str(a.width),str(cm),str(prior),str(a.pad),str(a.band),allroutes,str(a.limit),supply]
   with log.open('w')as e,end.open('w')as o:subprocess.run(args,stdout=o,stderr=e,check=True,timeout=15)
   print('done',stem,flush=True)
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('--exe',default=str(b/'runs/cutprice'));ap.add_argument('--tag',default='frozen-a');ap.add_argument('--ids',nargs='+',type=int,default=list(range(10)));ap.add_argument('--cnt',type=int,default=28);ap.add_argument('--width',type=int,default=18);ap.add_argument('--pad',type=int,default=5);ap.add_argument('--band',type=int,default=140);ap.add_argument('--limit',type=float,default=4.6)
 ap.add_argument('--arms',nargs='+',default=['0:2','1:2','2:2','3:2','4:2','3:0','3:1','3:3','3:4','3:5']);main(ap.parse_args())
