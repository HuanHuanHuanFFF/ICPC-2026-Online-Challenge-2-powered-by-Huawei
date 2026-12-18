import hashlib,json,sys
from pathlib import Path
sys.path.insert(0,'..')
from judge import Instance
cases=json.loads(Path('manifest.json').read_text())
panel=Path('../cross_family')
ledger=[json.loads(l) for l in (panel/'panel/runs.jsonl').read_text().splitlines()]
for name in ('signedprice-2.in','riskdisagreement-2.in','alternatingfork-2.in'):
 row=next(x for x in ledger if x['frozen']['file']==name and x['program'].endswith('/AL262-Quay.reference'))
 layout=panel/'inputs'/name
 raw=layout.read_bytes(); assert hashlib.sha256(raw).hexdigest()==row['frozen']['sha256']
 word=(panel/row['output']).read_bytes(); x=Instance(layout).judge(word)
 assert x['valid'] and x['cost']==row['cost']
 h,_,tail=raw.partition(b'\n')
 a,b,_=h.split()
 wire=b' '.join([a,b,str(x['cost']).encode()])+b'\n'+tail
 f=Path('inputs')/('retight-'+name)
 f.write_bytes(wire)
 y=Instance(f).judge(word)
 assert y['valid'] and y['cost']==y['budget']==x['cost']
 cases.append(dict(file=f.name,sha256=hashlib.sha256(wire).hexdigest(),group='retight-order-stress',family=name.split('-')[0],n=int(a),budget=y['budget'],previous_input_sha256=row['frozen']['sha256'],previous_order_sha256=hashlib.sha256(word).hexdigest()))
Path('manifest.json').write_text(json.dumps(cases,indent=2)+'\n')
