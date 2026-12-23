from pathlib import Path
import json,gzip,hashlib,os
here=Path(__file__).resolve().parent;arch=here.parents[1]/'validation/paired-continuations';sha=lambda b:hashlib.sha256(b).hexdigest()
def starts(cohort):
 cases={x['id'] for x in json.loads((arch/'dev-manifest.json').read_text())['cases']}
 if cohort=='mid':
  past=here.parents[2]/'solvers/search-dynamics/protected-continuation/data/frozen-past.jsonl.gz';frozen={}
  for row in map(json.loads,gzip.open(past,'rt')):
   assert sha(row['past'].encode())==row['past_sha256'];head=row['past'].splitlines()[0].split();assert head[0]=='root';frozen[row['case']]=(' '.join(head[1:])+'\n').encode()
 elif cohort=='blind':
  di=Path(os.getenv('CF_BLIND_DIR','/tmp/cf-dec19-native/frozen-blind'));ref=json.loads((here.parent/'input-native-calendar/frozen-blind-dev.json').read_text());frozen={}
  for r in ref:
   c=Path(r['input']).stem;b=(di/(c+'.out')).read_bytes();assert sha(b)==r['order_sha256'];frozen[c]=b
 else:
  data=arch/'runs/native-gale-dev';rec={(r['case'],r['arm']):r for r in (json.loads(l)for l in (data/'records.jsonl').read_text().splitlines())};frozen={}
  for c in sorted(cases):
   p=(data/c/('b0-'+cohort+'.out')).read_bytes();assert sha(p)==rec[c,cohort]['output_sha256'];frozen[c]=p
 assert set(frozen)==cases;return frozen
