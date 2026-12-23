from pathlib import Path
import argparse,hashlib,json,tempfile,zipfile
from audit import pressure,write,apply
ap=argparse.ArgumentParser();ap.add_argument('output');a=ap.parse_args()
h=lambda s:hashlib.sha256(s).hexdigest();source=json.loads((Path(__file__).parent/'independent-audit.json').read_text())['pressure']
with zipfile.ZipFile(a.output,'w')as z,tempfile.TemporaryDirectory()as d:
 for row in source:
  if row['n']!=500:continue
  kind=row['kind'];data,idx=pressure(row['n'],row['seed'],kind);p,J,L,B,S,R,E,W=data;A,C,RB,D=idx;src=Path(d)/'x.in';write(src,J,L,B,S,R,E,W)
  words={'00':p,'10':apply(p,[(A,RB)]),'01':apply(p,[(C,D)]),'11':apply(p,[(A,RB),(C,D)])}
  files={kind+'/instance.in':src.read_bytes(),**{kind+'/'+s+'.out':(' '.join(str(i+1)for i in q)+'\n').encode()for s,q in words.items()}}
  assert h(files[kind+'/instance.in'])==row['input_sha256'] and h(files[kind+'/00.out'])==row['order_sha256']
  for name,b in files.items():
   i=zipfile.ZipInfo(name,(2020,1,1,0,0,0));i.compress_type=zipfile.ZIP_DEFLATED;i.external_attr=0o100644<<16;z.writestr(i,b)
