"""T07. Replay an exact clock and fork after a change, holding the future chain schedule fixed."""
from lab import *
import trace,argparse
DIR=WORK/'interventions'
DIR.mkdir(exist_ok=True)
fields='id at stop rep accept base used temp peak target start alternative deltaT cut dist0 dist1 span foot distEnd best cur norm hit steps scanned'.split()
def code():
    s=tape_source()
    body=s[s.index('Repair r{};r.pivot=pick(n+1);'):s.index('Learn::sync();')+len('Learn::sync();')]
    body=one(body,'if((steps&63)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;if(now>=end)break;}','')
    s=one(s,'Reach::open();','Reach::open();Surgery::init();')
    s=one(s,'Reach::close();','Surgery::close();Reach::close();')
    s=one(s,'Learn::sync();','Learn::sync();Surgery::probe(origin,keep,changed,T,kbest,record);')
    return one(s,'void chained(double end){','\n'+one((HERE/'surgery.hpp').read_text(),' BODY',body)+'\nvoid chained(double end){')
def select(meta):
    pk=json.loads(meta.read_text());j=meta.name
    parent=trace.clock_path(j)
    clock=json.loads(parent.read_text());assert sha(parent)==pk['base']
    raw=meta.with_suffix('.logz');assert sha(raw)==pk['data']
    tape=parent.with_suffix('.tape');assert sha(tape)==clock['tape_sha']
    tbuf=zlib.decompress(tape.read_bytes())
    a=np.frombuffer(zlib.decompress(raw.read_bytes()),dtype=trace.dtype)
    assert np.all(a['chain']==np.arange(len(a)))
    times=np.frombuffer(tbuf,dtype='<f8')[a['time']-1]
    prog=a['progress']
    used=(a['chosen']!=a['current'])
    rec=a['offered']>a['best']
    useful=(a['offered']> -1.e10)&(a['offered']!=a['current'])&~rec
    h=np.flatnonzero(prog<.845)
    if not len(h):raise ValueError('No history')
    # Last incomplete chain and late dedicated optimizers never entered.
    end=min(h[-1],len(a)-2)
    candidates=np.flatnonzero(used&useful)
    records=np.flatnonzero(rec&(a['chain']<=end))
    rows=[]
    def request(i,j,k,lag,gap):
        rows.append(dict(id=len(rows),at=int(i),stop=int(j),kind=k,lag=lag,recordGap=round(gap,6),duration=round(times[j]-times[i],6),progress=float(prog[i])))
    last=0;ids=0;burst=0
    for j in records:
        gap=times[j]-times[last]
        if prog[j]>.06:
            typ='wait' if gap>=.1 else 'burst' if burst>0 and gap<=.015 else None
            if gap>=.1:burst=5
            else:burst=max(0,burst-1)
            if typ:
                idx=np.searchsorted(candidates,j)
                for lag in [1,5,16,64]:
                    if lag>idx:break
                    i=candidates[idx-lag]
                    if i<=last or j-i>512:break
                    request(i,j,typ,lag,gap)
        last=j
    rand=random.Random(37719235)
    ok=(a['chain']<=end-36)&(prog>.08)&useful
    # Control eligibility uses no later success, original TTL limited by time schedule.
    for yes in (True,False):
        if yes:active=used
        else:active=(~used)&(a['offered']>a['current']-.00018)
        cand=np.flatnonzero(active&ok)
        for i in sorted(rand.sample(cand.tolist(),min(len(cand),36))):
            request(i,i+32,'controlA' if yes else 'controlR',0,0)
    n=len(rows)
    if n==0:return clock,tbuf,a,[]
    idx=sorted(rows,key=lambda x:(x['at'],x['stop']))
    return clock,tbuf,a,idx
def runone(p,reps,folder=DIR):
    d=folder/p.name
    ex=exe_info('surgery')['exe_sha']
    if d.exists():
        data=json.loads(d.read_text());assert data['exe']==ex and data['meta']==sha(p) and data['reps']==reps
        assert data['result']==sha(d.with_suffix('.csv'));return
    j,tbuf,a,pairs=select(p)
    if not pairs:return
    case=j['case'];n=len(pairs)
    z,h=run.readcase(case);assert h==j['input_sha']
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        dest=Path(tmp)/'go';tape=Path(tmp)/'tape';outpath=Path(tmp)/'data'
        tape.write_bytes(tbuf)
        with dest.open('wb') as file:
            np.array([len(a),n,reps],dtype='<i4').tofile(file)
            np.array([[q['at'],q['stop'],q['id']] for q in pairs],dtype='<i4').tofile(file)
            a.tofile(file)
        st,out,err=invoke([BIN/'surgery.exe'],run.inputfile(case),dict(OFF_SEED=str(j['seed']),OFF_SECONDS=str(j['seconds']),OFF_TAPE=str(tape),ASK=str(dest),RESULT=str(outpath)),timeout=180)
        if st['exit'] or list(map(int,out.split()))!=j['order'] or list(map(int,err.split()))!=j['stat']:raise ValueError((case,st,err[:400]))
        with outpath.open() as f:obs=list(csv.DictReader(f,fieldnames=fields))
        assert len(obs)==n*2*(reps+1)
        lookup={x['id']:x for x in pairs}
        for row in obs:
            q=lookup[int(row['id'])];assert int(row['at'])==q['at'] and int(row['stop'])==q['stop']
            row.update(q)
        path=d.with_suffix('.csv');write(path,obs)
        dump(d,dict(case=case,meta=sha(p),result=sha(path),exe=ex,reps=reps,queries=n,pairedSteps=sum(q['stop']-q['at'] for q in pairs)*2*(reps+1),clock=sha(tape),**st))
        print(case,n,round(st['wall'],2),flush=True)
if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('--make',action='store_true')
    ap.add_argument('--split',default='0');ap.add_argument('--reps',type=int,default=4);ap.add_argument('--limit',type=int,default=16);ap.add_argument('--dry',action='store_true')
    a=ap.parse_args()
    if a.make:compile_cpp('surgery',code(),flags=trace.FLAGS+['-DMEASURE'])
    for split in a.split.split(','):
        for p in sorted(trace.OBS.glob('dev'+split+'*.json'))[:a.limit]:
            if a.dry:
                j,tbl,x,rows=select(p);print(j['case'],len(x),len(rows),sum(q['stop']-q['at'] for q in rows));continue
            if not freed():break
            runone(p,a.reps)
