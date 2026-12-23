from pathlib import Path
import gzip,hashlib,json,os,subprocess as sp,sys,tempfile
from decimal import Decimal as D
from triple_starts import starts,arch,here,sha
from cycle_audit import patch as cycle
from bands_audit import patch as swaps
sys.path.insert(0,str(arch));from checker import Instance
F=[594116193,851675505918163];W=3000000;off=[100000,101000,105000,125000,150000,200000,500000]
ex,cbin,pbin,idir,dest=sys.argv[1:];dest=Path(dest);se=starts('blind');historic=here.parents[1]/'search-dynamics/independent-calendar-continuation/development.jsonl.gz';old={(x['case'],x['seed']):x for x in map(json.loads,gzip.open(historic,'rt'))if x['arm']=='blind' and x['seed']in F and x['budget']==W};assert len(old)==24
rows=[]
with tempfile.TemporaryDirectory(prefix='cf-window-trial-')as td:
 d=Path(td);past=d/'past';cap=d/'cap';root=d/'P.out'
 for case,origin in sorted(se.items()):
  raw=Path(idir)/(case+'.in');inp=raw.read_bytes();ins=Instance.read(raw);safe=ins.judge(origin,True);assert safe['legal'];past.write_bytes(b'root '+origin+b'donor '+origin);rows0=[]
  for seed in F:
   ref=old[case,seed];assert ref['input_sha256']==sha(inp) and ref['start']['order_sha256']==sha(origin)
   cap.write_bytes(b'');p=sp.run(['nice','-n','16','taskset','-c','5',ex,str(past),'0',str(W),str(seed)],input=inp,capture_output=True,env={**os.environ,'CONTACT_CAPTURE':str(cap)},timeout=120);assert p.returncode==0,(case,p.stderr[-250:])
   work=dict(x.split('=')for l in p.stderr.decode().splitlines() if l.startswith('FIXED ')for x in l.split()[1:]);assert all(work[k]==str(ref['work'][k])for k in ['actual','nativePackets','nativeApplied'])
   z=ins.judge(p.stdout,True);assert z['legal']and z['order_sha256']==ref['end']['order_sha256']
   snaps={r.split(' ',1)[0]:r.split(' ',1)[1]+'\n'for r in cap.read_text().splitlines()};chron=[];early=None
   for at in off:
    # No use of later observations in choosing the 100k candidate.
    opts=[(D(safe['score']),origin,safe)]
    for tag in ['a','s']:
     b=snaps['k'+str(at)+tag].encode();oo=ins.judge(b,True)
     if oo['legal']:opts.append((D(oo['score']),b,oo))
    best=max(opts,key=lambda e:e[0]);chron.append(dict(t=at,score=best[2]['score'],sha=best[2]['order_sha256']))
    if at==100000:early=best
   orig=early[1];oj=early[2];root.write_bytes(orig);q=list(map(int,orig.split()))
   exrun=lambda bin,w:json.loads(sp.check_output(['nice','-n','16','taskset','-c','5',bin,raw,root,str(w)]))
   cyc=exrun(cbin,4);pr=exrun(pbin,1);assert cyc['C']==pr['C']==oj['C'];c=cyc['all'];sv=pr['single_gain'];dv=pr['gain']
   cycleop=c.get('cycle');C=cycle(q,cycleop)if cycleop else q;Sop=[pr['single_move']]if sv>0 and sv>=dv else(pr['moves'] if dv>0 else []);S=swaps(q,Sop);lanes={}
   oldE=set(zip([-1]+q,q+[0]))
   for name,pi,ops in [('P',q,[]),('C',C,[cycleop] if cycleop else []),('S',S,Sop)]:
    word=(' '.join(map(str,pi))+'\n').encode();j=ins.judge(word,True);assert j['legal'];g=D(j['score'])-D(oj['score'])
    expect={'P':0,'C':c['gain'],'S':max(sv,dv)}[name];assert abs(float(g)-expect)<1e-10
    lanes[name]=dict(word=word.decode().strip(),judge=j,ops=ops,immediate_gain=str(g),adopted=j['order_sha256']!=oj['order_sha256'],new_arcs=sorted(set(zip([-1]+pi,pi+[0]))-oldE))
   target=D(lanes['C']['judge']['score']);above=[k for k,i in enumerate(chron[1:],1)if D(i['score'])>=target]
   bracket=([chron[above[0]-1]['t']-100000,chron[above[0]]['t']-100000] if lanes['C']['adopted']and above else ([400000,None]if lanes['C']['adopted']else[0,0]))
   rows0.append(dict(case=case,seed=seed,resume_seed=seed^11400714819323198485,input_sha256=sha(inp),source_root_sha256=sha(origin),past_verified=True,checkpoint=100000,lanes=lanes,uninterrupted_3m=ref['end'],
      native_extra_ticket_overtake_bracket=bracket,chronology=chron,cycle_counts={k:c[k] for k in ('geometry','paid','geometry_positive_tangent','paid_positive_tangent','positive')},swap_single_gain=sv,swap_pair_gain=dv))
  rows+=rows0;dat=(''.join(json.dumps(r,sort_keys=True,separators=(',',':'))+'\n'for r in rows)).encode();tmp=dest.with_name(dest.name+'.temp');tmp.write_bytes(gzip.compress(dat,compresslevel=9,mtime=0));tmp.replace(dest);print(case,len(rows),flush=True)
