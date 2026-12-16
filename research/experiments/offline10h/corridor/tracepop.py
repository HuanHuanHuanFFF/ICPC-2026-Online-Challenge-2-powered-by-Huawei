from scan import *
from drive import run
import json,struct
def record(case,meta,outdir,exe='tracepop.exe',source=None):
    tape=[]
    inst=(old/'cases'/(case+'.in')).read_bytes()
    sig=sha(inst)
    n=int(inst[:10].split()[0])
    for r in meta:
        name=dict(master='focus' if r['seconds']=='300' else 'ref',repeat='repeat100',far900='far900',retry='farRetry')[r['batch']]
        file=old/'runs'/name/('__'.join(r[k] for k in ('case','version','seconds','seed'))+'.trz')
        index=json.loads(file.with_suffix('.json').read_text())
        data=file.read_bytes()
        assert sha(data)==index['trace_sha'] and sig==index['input_sha']
        arr=np.frombuffer(zlib.decompress(data),dtype=np.dtype([('t','<f8'),('loops','<i8'),('work','<i8'),('phase','<u2'),('a','<u2',n)]))
        assert len(arr)==index['events'] and list(arr['a'][-1])==index['order']
        tape.append(arr)
    m=sum(map(len,tape))
    tmp=out/'one-trace.bin'
    with tmp.open('wb') as f:
        f.write(struct.pack('<ii',len(tape),m))
        for arr in tape:
            f.write(struct.pack('<i',len(arr)))
            f.write(arr['a'][-1].tobytes())
        for mode in [1,8,64,1000,2000]:
            parts=[]
            for a in tape:
                if mode==1:continue
                if mode==8:sub=a[max(0,len(a)-8):-1]
                if mode==64:sub=a[max(0,len(a)-64):max(0,len(a)-8)]
                if mode>=1000:
                    z=a[:max(0,len(a)-64)]
                    sub=z[(z['phase']>=2) if mode==1000 else (z['phase']<2)]
                parts.append(sub['a'])
            f.write(struct.pack('<ii',mode,sum(map(len,parts))))
            for v in parts:f.write(v.tobytes())
    assert tmp.stat().st_size<90e6
    src=out/'AL262-roots'/(case+'.bin');p=out/'oldpairs'/(case+'.bin')
    dst=outdir/case
    cmd=[str(out/exe),str(src),str(p),str(tmp),str(dst)]
    if source:cmd.append(str(out/source))
    assert not run(cmd,45 if exe.startswith('triple') else 90)
    if exe!='tracepop.exe':return
    lines=read(dst.with_suffix('.csv'));assert len(lines)==5 and int(lines[-1]['parents'])==m
    print(case,m,lines[-1]['sets'],lines[-1]['labels'],lines[-1]['delta'],flush=True)
def report(label):
    loc=out/label
    refs={r['case']:r for r in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    by=collections.defaultdict(list)
    for oldtag in ['portfolio','c37','c38']:
        for r in read(out/(oldtag+'-verified.csv')):by[r['case']].append(float(r['score']))
    allrows=[];winners=[]
    for p in sorted(loc.glob('dev*.csv')):
        rows=read(p);assert len(rows)==5
        c=p.stem;allrows.extend(dict(case=c,**r) for r in rows)
        best=max(rows,key=lambda r:float(r['score']))
        if float(best['delta'])<1.e-9:continue
        vs=max([refs[c]['score']]+by[c])
        line=next(v for v in p.with_suffix('.orders').read_text().splitlines() if v.startswith(best['mode']+' '))
        winners.append(dict(case=c,**best,original=float(best['origin']),input_sha=refs[c]['input_sha'],prior=vs,extra=float(best['score'])-vs,order=line.split(' ',1)[1]))
    summary=[]
    for mode in [1,8,64,1000,2000]:
        rows=[r for r in allrows if int(r['mode'])==mode]
        val=lambda k:np.array([float(x[k]) for x in rows])
        info=dict(mode=mode,n=len(rows),records=val('parents').sum(),complete=int(val('complete').sum()),valid=int(val('valid').sum()),improved=int((val('delta')>1.e-8).sum()),total=val('delta').sum(),novel=val('novel').sum(),outside=val('added').sum(),ms=val('ns').mean()/1e6,labels=val('labels').sum(),sets=val('sets').sum())
        summary.append(info);print(info)
    if winners:
        save(out/(label+'-wins.csv'),winners)
        print('front',len(winners),sum(float(w['delta']) for w in winners),'new',sum(w['extra']>1e-8 for w in winners),sum(max(0,w['extra']) for w in winners))
    save(out/(label+'-summary.csv'),summary);save(out/(label+'.csv'),allrows)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--label',default='c39')
    p.add_argument('--limit',nargs='+')
    p.add_argument('--report',action='store_true')
    a=p.parse_args()
    rows=read(out/'oldpairs.csv')
    cases=sorted(set(r['case'] for r in rows))
    folder=out/a.label;folder.mkdir(exist_ok=True)
    if not a.report:
        for c in cases:
            if a.limit and c not in a.limit:continue
            f=folder/(c+'.csv')
            if f.exists() and len(read(f))==5:continue
            record(c,[x for x in rows if x['case']==c],folder)
    report(a.label)
