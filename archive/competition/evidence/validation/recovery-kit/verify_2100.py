"""Re-score new decisive original schedules; optional --full-dev replays self-generated ordinary input owners."""
from pathlib import Path
import hashlib,sys,gzip,json,tempfile,subprocess
R=Path(__file__).resolve().parents[3];K=R/'evidence/validation/recovery-kit';B=R/'evidence/validation/closed-loop-panel';V=R/'evidence/validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def check(f,case):
 o=json.loads(f.read_text())if f.suffix=='.json' else None
 I=Instance.read(case);n=0
 for ln in f.read_text().splitlines():
  z=json.loads(ln);d=f.parent;out=next(p for p in d.glob('*.out')if p.name.startswith(z['case']+'.')and p.name.endswith('.'+z['arm']+'.out'));assert sha(out)==z['output_sha256']and sha(case)==z['input_sha256'];j=I.judge(out,True);assert j['legal']and abs(float(j['score'])-float(z['scored']))<1e-12;n+=1
 return n
with tempfile.TemporaryDirectory() as td:
 t=Path(td);z=B/'pearl-native-baseline/pearl-pressure-500.in.gz';f=t/'pearl-pressure.in';f.write_bytes(gzip.decompress(z.read_bytes()));v=check(B/'pearl-reef-designed/raw.jsonl',f);n=check(B/'pearl-native-baseline/raw.jsonl',f);j=Instance.read(f).judge(B/'pearl-native-baseline/independent-global-optimal.out',True);assert j['legal']and j['order_sha256']==json.loads(next(l for l in (B/'pearl-reef-designed/raw.jsonl').read_text().splitlines() if json.loads(l)['arm']=='active'))['output_sha256'];print('Pearl: real four-armed original source schedules, two original native references, independent optimum word:',v,n,j['score'])
if '--full-dev' in sys.argv:
 d=json.loads((V/'dev-manifest.json').read_text())['cases']
 with tempfile.TemporaryDirectory()as td:
  ports=0;portwords=0;credit=0;newform=0;t=Path(td);req={z['id']:z for z in d};n=0
  for z in d:
   inp=t/(z['id']+'.in');subprocess.run([sys.executable,V/'generator.py','one','--family',z['family'],'--n',str(z['n']),'--seed',str(z['seed']),'--out',inp],check=True,stdout=subprocess.DEVNULL);assert sha(inp)==z['sha256'];g=Instance.read(inp)
   for p in B.glob('*/*.out'):
    if p.name.startswith(z['id']+'.') and p.parent.name.startswith(('quoin-main-r','coda-main','pearl-reef-main','drift-main','hollow-main')):
     rows=[json.loads(l)for l in(p.parent/'raw.jsonl').read_text().splitlines()];u=next(u for u in rows if u['case']==z['id']and u['arm']==p.name.split('.')[-2]);q=g.judge(p,True);assert q['legal']and sha(p)==u['output_sha256']and abs(float(q['score'])-float(u['scored']))<1e-12;n+=1
   for form in ('scrap-main','spar-main'):
    dd=B/form
    for line in(dd/'raw.jsonl').read_text().splitlines():
     rec=json.loads(line)
     if rec['case']!=z['id']:continue
     assert sha(inp)==rec['input_sha256'];fo=dd/(z['id']+'.b'+str(rec['block'])+'.'+rec['arm']+'.out');assert sha(fo)==rec['output_sha256'];j=g.judge(fo,True);assert j['legal']and j['C']==rec['checked']['C']and abs(float(j['score'])-float(rec['scored']))<1e-13;newform+=1
   for v in sorted((R/'evidence/controlled-reconnection/separator-splice/port-loan-engine/dev').glob(z['id']+'-*.json.gz')):
    row=json.load(gzip.open(v));assert row['input_sha']==sha(inp) and row['case']==z['id'] and row['words'].keys()==row['checks'].keys();ports+=1
    for key,word in row['words'].items():
     chk=g.judge(word.encode(),True);assert chk==row['checks'][key],(v,key);portwords+=1
   for d0 in (B/'credit-ordinary-r0',B/'credit-ordinary-r1'):
    for l in (d0/'raw.jsonl').read_text().splitlines():
     rec=json.loads(l)
     if rec['case']!=z['id']:continue
     out=d0/(z['id']+'.b'+str(rec['block'])+'.'+rec['arm']+'.out');assert sha(out)==rec['output_sha256']and rec['input_sha256']==sha(inp);j=g.judge(out,True);assert j['legal']and j['C']==rec['checked']['C']and abs(float(j['score'])-float(rec['scored']))<1e-13;credit+=1
  assert ports==72 and credit==48;print('PortLoan original formal calls',ports,'full original words',portwords,'Credit normal formal calls',credit)
  assert newform==66;print('regenerated 12 ordinary inputs; checked',n,'other +',newform,'Spar/Scrap real outputs')

with tempfile.TemporaryDirectory() as td:
 t=Path(td);pr=0
 for nm in ('port-loan-pressure','credit-old500','spar-pressure','scrap-pressure'):
  dd=B/nm
  for l in(dd/'raw.jsonl').read_text().splitlines():
   rec=json.loads(l);case=rec['case'];f=t/(case+'.in');f.write_bytes(gzip.decompress((K/'pressure-births'/(case+'.in.gz')).read_bytes()));assert sha(f)==rec['input_sha256']
   q=dd/(case+'.b'+str(rec['block'])+'.'+rec['arm']+'.out');assert sha(q)==rec['output_sha256'];j=Instance.read(f).judge(q,True);assert j['legal']and j['C']==rec['checked']['C']and abs(float(j['score'])-float(rec['scored']))<1e-13;pr+=1
 assert pr==20;print('real matched exact 500-job pressure calls, 4 sources x 5 =',pr)

for suf in ('','real-fee','greedy-lock'):
 from io import BytesIO
 pp=R/'evidence/search-dynamics/long-locked-runner-up'/suf/'pressure-500'
 ar=gzip.decompress((pp/'graph.in.gz').read_bytes());ins=Instance.read(BytesIO(ar));a=ins.judge(pp/'old.out',True);t=ins.judge(pp/'teacher.out',True);assert a['legal']and t['legal']and a['C']==a['B']==t['C']and float(t['score'])>float(a['score']);print('locked native certificate endpoints',suf or 'constant',a['score'],t['score'])

with tempfile.TemporaryDirectory()as td:
 t=Path(td);qty=0
 for nm in ('long-locked-runner-up-original-pressure','greedy-lock-real-fee-original-pressure'):
  dd=B/nm
  for line in(dd/'raw.jsonl').read_text().splitlines():
   d=json.loads(line);nmseed=d['case'].split('-')[-1];f=t/'g.in';pr,=dd.rglob('names'+nmseed+'.in.gz');f.write_bytes(gzip.decompress(pr.read_bytes()));assert sha(f)==d['input_sha256'];w=dd/(d['case']+'.b'+str(d['block'])+'.'+d['arm']+'.out');assert sha(w)==d['output_sha256'];score=Instance.read(f).judge(w,True);assert score['legal']and score['C']==score['B']and score['score']==str(d['scored']);qty+=1
 assert qty==16;print('two original ship solvers, two trap geometries, four relabelings:',qty)
