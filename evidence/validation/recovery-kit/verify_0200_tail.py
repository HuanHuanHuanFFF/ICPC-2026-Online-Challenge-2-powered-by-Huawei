"""Check the immutable 02:00 tail and available recovered original-word results. Run this after extracting the previous kits and this tail at repository root."""
from pathlib import Path
import tarfile,json,hashlib,gzip,tempfile,sys,io,collections
K=Path(__file__).resolve().parent;R=K.parents[2];h=lambda b:hashlib.sha256(b).hexdigest();f=K/'CASEFILES-0200-TAIL.sha256';ix={l[66:]:l[:64]for l in f.read_text().splitlines()};assert len(ix)>0
with tarfile.open(K/'combined-source-and-evidence-0200-TAIL.tar.gz')as t:assert {a.name:h(t.extractfile(a).read())for a in t}==ix
print('tail archive',len(ix),'verified members')
V=R/'evidence/validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
import generator
stats=collections.Counter();d=R/'evidence/controlled-reconnection/debt-free-exchange';key='/debt-free-exchange/';cases=json.loads((V/'dev-manifest.json').read_bytes())['cases'];budget=json.loads((V/'matched-budget-pressure/manifest.json').read_bytes())['cases']
with tempfile.TemporaryDirectory()as td:
 gs={};bysha={}
 for v in cases:
  p=Path(td)/v['id'];generator.gen(v['family'],int(v['seed']),v['n'],p,None);raw=p.read_bytes();assert h(raw)==v['sha256'];g=Instance.read(p);gs[v['id']]=g;bysha[h(raw)]=g
  for base in budget:
   if base['parent_case']!=v['id']:continue
   for z in base['variants']:
    if z['name']!='cheap-plus-one':continue
    hd,b=raw.split(b'\n',1);n,L,_=hd.split();m=b' '.join((n,L,str(z['B']).encode()))+b'\n'+b;assert h(m)==z['input_sha256'];bysha[h(m)]=Instance.read(io.BytesIO(m))
 for k,y in ix.items():
  p=R/k
  if not p.is_file():stats['not unpacked']+=1;continue
  assert h(p.read_bytes())==y
  if p.suffix=='.gz'and 'dev-'in p.name and key in k:
   dct=json.load(gzip.open(p))
   if not isinstance(dct,dict)or 'offers'not in dct or dct.get('case') not in gs:continue
   for q in dct['offers']:
    if not isinstance(q,dict)or not {'bill','word'}<=set(q):continue
    j=gs[dct['case']].judge(q['word'].encode(),True);assert j==q['bill']and j['legal'];stats['conditional true words']+=1
  if 'complete-ship/'in k and p.suffix=='.json':
   z=json.loads(p.read_bytes())
   if isinstance(z,dict)and isinstance(z.get('input'),str)and z.get('input')in bysha and 'judge'in z and 'word'in z:
    assert bysha[z['input']].judge(z['word'].encode(),True)==z['judge']and z['judge']['legal'];stats['true cold entries']+=1
print(dict(stats))
