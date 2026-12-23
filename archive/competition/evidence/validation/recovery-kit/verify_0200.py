from pathlib import Path
import gzip,hashlib,tempfile,tarfile,json,sys,io,collections
K=Path(__file__).resolve().parent;R=K.parents[2];P=R/'evidence/validation/paired-continuations';sys.path.insert(0,str(P));import generator
from checker import Instance
h=lambda b:hashlib.sha256(b).hexdigest();fn=K/'CASEFILES-0200.sha256';idx={l[66:]:l[:64]for l in fn.read_text().splitlines()}if fn.exists()else{}
if (K/'combined-source-and-evidence-0200.tar.gz').is_file():
 with tarfile.open(K/'combined-source-and-evidence-0200.tar.gz')as tf:assert {a.name:h(tf.extractfile(a).read())for a in tf}==idx
 print('entire light archive/member bytes verified',len(idx))
def orig(p):return str(p.relative_to(R))
def selected(p):return not idx or orig(p)in idx
def judge(g,word):return g.judge(word.encode()if isinstance(word,str)else word,True)
with tempfile.TemporaryDirectory()as td:
 t=Path(td);ins={};bases={};dev=json.load(open(P/'dev-manifest.json'))['cases'];mt=json.load(open(P/'matched-budget-pressure/manifest.json'))['cases'];sources=collections.Counter();skipped=collections.Counter()
 for q in dev:
  f=t/(q['id']+'.in');generator.gen(q['family'],int(q['seed']),q['n'],f,None);b=f.read_bytes();assert h(b)==q['sha256'];bases[q['id']]=b;ins[h(b)]=b
 for q in mt:
  base=bases[q['parent_case']];hd,bd=base.split(b'\n',1);n,L,_=hd.split();assert h(bd)==q['body_sha256']
  for it in q['variants']:
   if it['name']!='cheap-plus-one':continue
   b=b' '.join([n,L,str(it['B']).encode()])+b'\n'+bd;assert h(b)==it['input_sha256'];g=Instance.read(io.BytesIO(b));ch=P/'matched-budget-pressure/cheap-certificates'/(q['parent_case']+'.out');j=judge(g,ch);assert j['legal']and j['C']==q['C_cheap']==j['B']-1 and h(ch.read_bytes())==q['cheap_order_sha256'];ins[h(b)]=b
 for f in sorted((K/'pressure-births').glob('*.in.gz')):
  b=gzip.decompress(f.read_bytes());ins[h(b)]=b
 gs={};gg=lambda z:gs.setdefault(z,Instance.read(io.BytesIO(ins[z])))if z not in gs else gs[z]
 ss=R/'solvers/search-dynamics';solres={}
 for d in ['ledger-ferry','quorum-head','caravan-quay','color-ferry','guild-rolling','return-receipt','registrar-ferry','strata-wake','crew-charter','price-parity','assignment-escrow','pinned-atlas','twin-shore','rivet-tape','ledger-loom']:
  ps=sorted((ss/d/'complete-ship').glob('*.json'))
  if not ps:continue
  for p in ps:
   q=json.load(open(p));assert h(ins[q['input']])==q['input'];actual=judge(gg(q['input']),q['word']);assert actual['legal']and actual==q['judge'];sources[d]+=1
  assert len(ps)==12,d
 for f in sorted((R/'evidence/validation/closed-loop-panel').rglob('raw.jsonl')):
  if not selected(f):continue
  for line in f.read_text().splitlines():
   q=json.loads(line)
   if not isinstance(q,dict)or not all(u in q for u in('input_sha256','case','block','arm','output_sha256','scored','checked')):skipped['different raw schema']+=1;continue
   sha=q['input_sha256'];out=f.parent/(q['case']+'.b'+str(q['block'])+'.'+q['arm']+'.out')
   if sha not in ins or not out.is_file():skipped[f.parent.name]+=1;continue
   j=judge(gg(sha),out);assert h(out.read_bytes())==q['output_sha256']and j['legal']and j['C']==q['checked']['C']and j['score']==q['scored'];sources['formal:'+f.parent.name]+=1
 a=R/'evidence/controlled-reconnection/passport-head-market/returned-subsidy';b=gzip.decompress((a/'rooms.in.gz').read_bytes());g=Instance.read(io.BytesIO(b));q=json.load(open(a/'birth.json'));assert q['input_sha']==h(b);prs=(a/'parents.out').read_text().splitlines();assert all(judge(g,w)==q['bills'][s]for s,w in zip('PD',prs));j=judge(g,a/'target.out');assert j==q['bills']['T']and j['C']==g.B
 for nm in ('manual-quorum','cold-quorum','cold-gale'):
  u=json.load(open(a/(nm+'.json')));assert j==u['bill']==judge(g,u['word'])
 a=R/'evidence/controlled-reconnection/floating-word-caravan/calendar-escrow/designed';b=gzip.decompress((a/'three-chambers.in.gz').read_bytes());g=Instance.read(io.BytesIO(b));q=json.load(open(a/'audit.json'));assert judge(g,a/'target.out')==q['target_bill']and judge(g,a/'root.out')==q['root_bill']
 u=R/'evidence/controlled-reconnection/rolling-license-book/charter-book/unanimous-charters';d=u/'floating-registrars/treasury-rooms';g=Instance.read(io.BytesIO(gzip.decompress((d/'rooms.in.gz').read_bytes())));rec=json.loads((d/'complete-receipts.json').read_bytes());qa=json.loads((d/'audit.json').read_bytes());j=judge(g,d/'target.out');assert judge(g,d/'root.out')==qa['P']and j==qa['T']and j['C']==g.B;assert all(j==q['bill']==judge(g,q['word'])for k,q in rec.items()if not isinstance(q,list))
 d=u/'visa-frontier/one-day-duals/alternating-tariffs';b=gzip.decompress((d/'alternating.in.gz').read_bytes());g=Instance.read(io.BytesIO(b));q=json.load(gzip.open(d/'certificates.json.gz'));assert h(b)==q['input_sha']and judge(g,d/'target.out')==q['unique'];raw=(d/'three-papers/known.words').read_text().splitlines()[1:];assert [judge(g,w)for w in raw]==json.load(open(d/'three-papers/verified.json'))['known_complete_bills'];assert [a-b for a,b in zip(q['certified_funding_before'],q['certified_funding_after'])]==[int(i%2==0)for i in range(30)];print('two additional original n=500 pressure examples checked; three accepted historic bills, 15 separated price bands')
 f=R/'evidence/validation/source-paired-calibration/official-chain/four-1531Z.json'
 if f.exists():
  for nr,q in json.load(open(f))['receipt'].items():assert h((R/q['source']).read_bytes())==q['sha']
 # New four cold n500 pressure births are reproducible code + exact input digest, not 13 MB of redundant bytes.
 pc=R/'evidence/controlled-reconnection/endpoint-escrow-lattices/price-parity'
 if (pc/'births.json').is_file():
  sys.path.insert(0,str(pc));from data import build
  rec=json.load(open(pc/'births.json'))
  for seed,q in rec.items():
   b,*_=build(250,int(seed),1);assert h(b)==q['sha'];g=Instance.read(io.BytesIO(b))
   for nm in ('gale','ship','primitive'):
    sk=json.load(open(pc/nm/(seed+'.json')));assert sk['input']==q['sha']and judge(g,sk['stdout'])==sk['bill']
   assert not json.load(open(pc/'gale'/(seed+'.json')))['bill']['legal']and json.load(open(pc/'ship'/(seed+'.json')))['bill']['legal']
  print('Rebuilt four independent n500 affine-window/R-varying births; verified all twelve distinct original outputs and budget outcomes.')
 guard=R/'evidence/controlled-reconnection/endpoint-escrow-lattices/guarded-closure'
 if (guard/'guarded500.in.gz').is_file():
  b=gzip.decompress((guard/'guarded500.in.gz').read_bytes());g=Instance.read(io.BytesIO(b));s=json.load(open(guard/'bills.json'));assert h(b)==s['input'];z=s['primal_dual'];assert judge(g,z['word'])==z['actual'];assert all(judge(g,json.load(open(f))['stdout'])==z['actual']for f in guard.glob('cold-*.json'))
  print('Original guarded closure: contrast, historical cold Gale and two newer versions also reach certified optimum.')
 mf=R/'evidence/controlled-reconnection/guarded-matching-face'
 if (mf/'births.json').is_file():
  import importlib.util as iu
  mod=iu.spec_from_file_location('own_0200_room',mf/'rooms.py');mm=iu.module_from_spec(mod);mod.loader.exec_module(mm)
  for sd,d in json.load(open(mf/'births.json')).items():
   raw,*_=mm.create(166,int(sd));assert h(raw)==d['sha'];g=Instance.read(io.BytesIO(raw))
   for nm in ('gale','ship','exact-kernel'):
    u=json.load(open(mf/nm/(sd+'.json')));assert u['bill']==judge(g,u['stdout'])
  ld=mf/'three-ledgers';raw=gzip.decompress((ld/'case165.in.gz').read_bytes());d=json.load(open(ld/'case165-bills.json'));g=Instance.read(io.BytesIO(raw));assert d['sha']==h(raw)
  for u in d['receipts']:assert judge(g,u['word'])==u['bill']
  for nm in ('gale','ship','kernel'):
   u=json.load(open(ld/nm/'165.json'));assert judge(g,u['word'])==u['bill']
  print('Four new heterogeneous 3-cycles x166 and one 3-ledger 2^165 original birth: original full entry rescored.')
 cq=R/'evidence/controlled-reconnection/debt-free-exchange/credit-queue'
 if (cq/'cash.json').is_file():
  d=json.load(open(cq/'cash.json'));raw=gzip.decompress((cq/'rooms500.in.gz').read_bytes());g=Instance.read(io.BytesIO(raw));assert h(raw)==d['input'];w=list(map(int,d['A'].split()));money=g.B
  for a,b,c,cc,score in json.load(gzip.open(cq/'events.json.gz')):
   i=4*a+b;w[i],w[i+1]=w[i+1],w[i];money+=c;u=judge(g,' '.join(map(str,w)));assert u['legal']and money==cc==u['C']and u['score']==score
  assert w==list(map(int,d['T'].split()));assert judge(g,d['best_word'])==d['best'];print('372 genuine interleaved swap cash statements rescored from original matrices.')
 for f in (R/'evidence/validation/source-paired-calibration/official-chain').glob('*.json'):
  for q in json.load(open(f)).get('receipt',{}).values():assert h((R/q['source']).read_bytes())==q['sha']
 print('from frozen input bytes: 6 exact-budget+1 witnesses, paid-caravan/quorum originals, separately reproduced no-argument and formal stdout',dict(sources),'extras needing own generator/file or differing raw schema',dict(skipped))
