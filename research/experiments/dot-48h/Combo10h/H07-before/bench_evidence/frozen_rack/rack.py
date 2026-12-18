import hashlib,json,os,re,subprocess,sys
from pathlib import Path
p=Path(__file__).resolve().parent;root=p.parents[1]
sys.path.insert(0,str(p.parent))
from judge import Instance
original=root/'src/QuotientSolo-live.cpp'
if 'build' in sys.argv:
 s=original.read_text(); k='auto& res=feasible?best:cheap;'; assert s.count(k)==1
 s=s.replace(k,k+r'''
for(int i=0;i<QuotientRack::slots;++i){
 fprintf(stderr,"ROOT %d",i);
 for(int j=1;j<=n;++j)fprintf(stderr," %d",QuotientRack::arc[i].p.a[j]);
 fprintf(stderr,"\n");
}
''')
 (p/'Rack.cpp').write_text(s);sys.exit(0)
def sha(x):return hashlib.sha256(x).hexdigest()
C=json.loads((p/'manifest.json').read_text())
programs={'front':('cyclefrontier-v2-replay','0'),'cut':('cyclecut-replay','3'),'gauge':('cyclegauge-replay','3 8'),'quotient':('cyclequotient-replay','850')}
fp={'rack_source':sha(original.read_bytes()),'instrumented_source':sha((p/'Rack.cpp').read_bytes()),'rack_binary':sha((p/'rack').read_bytes()),'manifest':sha((p/'manifest.json').read_bytes()),'decoder':{k:dict(binary=name,sha256=sha((root/'bin'/name).read_bytes()),args=mode)for k,(name,mode) in programs.items()}}
(p/'fingerprints.json').write_text(json.dumps(fp,indent=2)+'\n')
with (p/'archives.jsonl').open('x')as arc,(p/'replays.jsonl').open('x')as out:
 for c in C:
  f=p/'inputs'/c['file'];raw=f.read_bytes();assert sha(raw)==c['sha256']; J=Instance(f)
  r=subprocess.run([p/'rack'],input=raw,capture_output=True,timeout=20);assert r.returncode==0
  tail=J.judge(r.stdout);assert tail['valid']
  orders=[]
  for l in r.stderr.splitlines():
   if l.startswith(b'ROOT '):
    word=b' '.join(l.split()[2:]);z=J.judge(word)
    assert z['valid'];assert word not in [x[0]for x in orders];orders.append((word,z))
  print(json.dumps(dict(case=c,late=tail,orders=[(w.decode(),j)for w,j in orders],late_order=r.stdout.decode())),file=arc,flush=True)
  if len(orders)<2:continue
  order=sorted(range(len(orders)),key=lambda w:(-orders[w][1]['score'],w));b=order[0]
  for o in order[1:]:
   A,ja=orders[b];B,jb=orders[o]
   for k,(name,mode) in programs.items():
    payload=b'\n'.join([raw,A,B,mode.encode(),b''])
    try: rr=subprocess.run([root/'bin'/name],input=payload,capture_output=True,timeout=5)
    except subprocess.TimeoutExpired:
     print(json.dumps(dict(case=c['file'],pair=[b,o],decoder=k,valid=False,reason='wall_cutoff')),file=out,flush=True);continue
    z=J.judge(rr.stdout) if rr.returncode==0 else dict(valid=False,reason='process_failure')
    print(json.dumps(dict(case=c['file'],pair=[b,o],decoder=k,parent=ja['score'],late=tail['score'],win=z['valid'] and z['score']>ja['score']+1e-9,trace=rr.stderr.decode(),order=rr.stdout.decode(),**z)),file=out,flush=True)
