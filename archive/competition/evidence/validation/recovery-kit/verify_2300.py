from pathlib import Path
import gzip,hashlib,tempfile,tarfile,json,sys,io,collections
K=Path(__file__).resolve().parent;R=K.parents[2];P=R/'evidence/validation/paired-continuations';sys.path.insert(0,str(P));import generator
from checker import Instance
h=lambda b:hashlib.sha256(b).hexdigest()
if (K/'combined-source-and-evidence-2300.tar.gz').exists():
 with tarfile.open(K/'combined-source-and-evidence-2300.tar.gz')as tf:ff={a.name:h(tf.extractfile(a).read())for a in tf}
 idx={l[66:]:l[:64]for l in(K/'CASEFILES-2300.sha256').read_text().splitlines()};assert ff==idx;print('archive exact',len(idx))
B=R/'evidence/validation/closed-loop-panel';M=R/'evidence/global-models/witnessed-strip-calendar/designed'
for f in sorted(M.glob('*.in.gz')):
 e=f.name.split('.')[0];g=Instance.read(io.BytesIO(gzip.decompress(f.read_bytes())));r=g.judge(M/(e+'-blind.out'),True);pb=g.judge(M/(e+'-over-budget.out'),True);z=json.load(open(M/(e+'-evidence.json')));assert r['legal'] and r['score']==z['unique_global_score'] and r['C']==r['B'] and not pb['legal'];print('true unique witness',e,r['score'])
with tempfile.TemporaryDirectory()as td:
 t=Path(td);inputs={};sel=json.load(open(P/'dev-manifest.json'))['cases'];raws=[]
 for folder in ('basin-stamp-new-dev','basin-stamp-ordinary','basin-stamp-old-pressure','rail-ordinary','rail-old-pressure','grove-ordinary','grove-ordinary-02','grove-old-pressure','sill-old-pressure','coupon-ordinary','endcap-gale-known-01','endcap-gale-old-pressure','wire-known-01','wire-new-open-six','wire-old-pressure','record-tide-known-01','record-tide-source-observers','larch-gale-known-01'):
  raw=B/folder/'raw.jsonl'
  if raw.is_file():raws.extend((raw.parent,line)for line in raw.read_text().splitlines())
 hashes={json.loads(l)['input_sha256']for _,l in raws};n=0
 for q in sel:
  if q['sha256'] not in hashes and q['id'] not in ('dev-window-pins-01','dev-risk-coupled-01'):continue
  f=t/(q['id']+'.in');generator.gen(q['family'],int(q['seed']),q['n'],f,None);assert h(f.read_bytes())==q['sha256'];inputs[q['sha256']]=f
 newdoc=B/'basin-stamp-independent'/'new-seeds-before-generation.json'
 if newdoc.exists():
  dd=json.load(open(newdoc));rr=dd if isinstance(dd,list)else dd.get('seed_and_family_constraints',dd.get('cases',dd.get('inputs',[])))
  for q in rr:
   if not isinstance(q,dict)or not all(a in q for a in ('family','seed','n')):continue
   f=t/(q.get('id',q['family'])+'.new.in');generator.gen(q['family'],int(q['seed']),q['n'],f,None);inputs[h(f.read_bytes())]=f
 for folder in (K/'pressure-births',B/'basin-stamp-independent'):
  for p in sorted(folder.glob('*.in.gz')):
   raw=gzip.decompress(p.read_bytes());f=t/p.name[:-3];f.write_bytes(raw);inputs[h(raw)]=f
 gs={};covered=collections.Counter();missing=collections.Counter()
 for folder,l in raws:
  rec=json.loads(l);sha=rec['input_sha256'];f=folder/(rec['case']+'.b'+str(rec['block'])+'.'+rec['arm']+'.out')
  if sha not in inputs or not f.exists():missing[folder.name]+=1;continue
  if sha not in gs:gs[sha]=Instance.read(inputs[sha])
  j=gs[sha].judge(f,True);assert j['legal']and h(f.read_bytes())==rec['output_sha256']and j['score']==rec['scored']and j['C']==rec['checked']['C'];covered[folder.name]+=1;n+=1
 assert n>=100;print('complete-pressure and ordinary original bills',n,dict(covered),'other raw requiring full input',dict(missing))
 S=R/'evidence/search-dynamics/native-basin-flood/escape-stamps/first-fixed'
 from fractions import Fraction
 for f in sorted(S.glob('*.json.gz')):
  d=json.load(gzip.open(f));I=gs.get(d['real_input'])or Instance.read(inputs[d['real_input']]);x=I.judge(d['actual_word'].encode(),True);u=I.judge(d['exiting_bound_word'].encode(),True);q=I.judge(d['root'].encode(),True);assert x['legal']and x==d['original_fee_and_score']and len(d['whole_cut'])==d['cut_size'] and d['actual_word']not in set(d['whole_cut'])and all(I.judge(s.encode(),True)['legal']for s in d['whole_cut']);v=Fraction(u['C']-x['C'],u['B'])+Fraction(u['R_milli']-x['R_milli'],500000);j=(x['G_milli']+x['Q_milli'])*(1+v)-u['G_milli']-u['Q_milli'];assert j==Fraction(d['integer_certificate_numerator'],d['integer_certificate_denominator'])and j>0;print('strict true original score over named exit bill:',d['birth'],d['above_all_native_exits'],'K',d['cut_size'])

 X=R/'evidence/search-dynamics/native-cycle-clock'
 proof=X/'five-port-shores/strict-proof.json.gz'
 if proof.exists():
  z=json.load(gzip.open(proof));g=gs.get(z['input_hash'])or Instance.read(inputs[z['input_hash']]);p=g.judge(z['root'].encode(),True);a=z['full_blind_winner'];b=g.judge(a['word'].encode(),True);assert b==a['bill']and b['legal']and b['score']!=p['score']and float(b['score'])>float(p['score'])and b['order_sha256']not in {g.judge(w.encode(),True)['order_sha256']for w in z['all_native_bound_words']};print('five-port original receipts and exit namespace',z['cut_size'],z['certified_physical_bills'][0],b['score'])
 for kind in ('last-chord','second-crossing','three-piece-clearing'):
  dd=X/'chord-invoices'/kind/'designed'
  if not(dd/'graph.in.gz').exists():continue
  raw=gzip.decompress((dd/'graph.in.gz').read_bytes());g=Instance.read(io.BytesIO(raw));z=json.load(open(dd/'receipt.json'));assert h(raw)==z['input']and g.judge(dd/'root.out',True)==z['root']and g.judge(dd/'known-only-to-checker.out',True)==z['target']and g.judge(dd/'unmodified-Gale.out',True)==json.load(open(dd/'unmodified-Gale.json'))['bill'];print('exact four-deal pressure',kind,z['target']['score'])
 dd=R/'evidence/controlled-reconnection/dated-parent-projections/designed'
 for tag in ('hard-loan','opposite-quality'):
  p=dd/(tag+'.in.gz')
  if p.exists():
   z=json.load(open(dd/(tag+'-receipt.json')));raw=gzip.decompress(p.read_bytes());g=Instance.read(io.BytesIO(raw));assert h(raw)==z['graph_sha256']and g.judge(dd/'target.out',True)==z['all8']['101']and g.judge(dd/'donor.out',True)==z['all8']['111']and g.judge(dd/'root.out',True)==z['all8']['000'];print('dated two-deal',tag,z['all8']['101']['score'])
