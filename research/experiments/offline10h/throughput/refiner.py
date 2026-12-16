"""Post-V208 additions use a new transformation, not a modification of frozen PortCurrent."""
from labfast import *
from combined import owner,actors,executable
from emit import compiler
from duel import hashbytes
from extension import transform
def package(profile,verify=False):
    p=owner()
    source=p.hall(p.parent())
    upstream=p.full('V208')
    assert p.pack(upstream)==p.file('V208').read_bytes()
    raw=transform(source,profile).encode();st=p.pack(raw)
    info=dict(profile=profile,upstream=sha(p.file('V208')),nraw=len(raw),raw=hashbytes(raw),
               lf=len(st),crlf=p.size(st),dest=hashbytes(st))
    print(info,flush=True)
    if verify:
        assert p.size(st)<=65535 and all(x not in st for x in [b'fopen(',b'getenv(',b'system(',b'cuda'])
        e0,e1=(compiler(s,['-E','-P','-DNDEBUG']) for s in (raw,st))
        tok=p.hash_tokens(e0);assert tok==p.hash_tokens(e1)
        a,b=(compiler(s,['-S','-DNDEBUG','-o','-']) for s in (raw,st));assert a==b
        exe=executable(st,'candidate'+profile)
        info.update(tokens=tok,assembly=hashbytes(a),binary=sha(exe))
        report([info],HERE/('candidate'+profile+'.csv'))
        print('verified',info,flush=True)
    return upstream,raw
def check_pair(profile,upstream,raw,old25=False):
    base=executable(actors(upstream,False),'hall-play')
    test=executable(actors(raw,False),'hall-test'+profile)
    folder=WORK/('late'+profile if old25 else 'p14-'+profile)
    folder.mkdir(exist_ok=True)
    work=[]
    if old25:
        rawclk=WORK.parent/'clock'
        for c in ['chains8480','mixedScale440','dense480']:
            work.append(next(rawclk.glob('dev1-'+c+'_25_*.json')))
    else:work=sorted((WORK/'p9').glob('*.json'))
    assert len(work)==(3 if old25 else 19)
    rng=random.Random(2185207)
    records=[]
    for p in work:
        info=json.loads(p.read_text());case=info['case']
        dst=folder/(case+'.json')
        sample=OLD/'cases'/(case+'.in')
        if old25:
            control=[0]+info['stat'];seed=info['seed'];secs=info['seconds'];order=info['order'];tsha=info['tape_sha']
        else:
            control=[info[k] for k in ['pay','ntimes','digest','rng','chains','steps','moves','fee']]+[None,info['e']]
            seed=293130457;secs=4.52;order=list(map(int,p.with_suffix('.txt').read_bytes().split()));tsha=info['tape']
        tape=WORK/'test.clock'
        assert sha(p.with_suffix('.tape'))==tsha and sha(sample)==info['input_sha']
        tape.write_bytes(zlib.decompress(p.with_suffix('.tape').read_bytes()))
        meta=dict(case=case,profile=profile,parent=sha(base),test=sha(test),original=sha(p),seed=seed,seconds=secs,input_sha=info['input_sha'])
        variants=[('old',base),('new',test)];rng.shuffle(variants)
        if dst.exists():
            r=json.loads(dst.read_text());assert all(r[k]==v for k,v in meta.items())
        else:
            r=dict(meta)
            control0=[]
            for idx,(key,exe) in enumerate(variants):
                with sample.open('rb') as f:
                    fields,out,err=run([str(exe)],f,dict(TAPE=str(tape),KEY=str(seed),LIMIT=str(secs)),folder.name,timeout=55 if old25 else 25)
                line=list(map(int,err.split()));assert len(line)==len(control)
                assert all(x is None or x==y for x,y in zip(control,line)) and list(map(int,out.split()))==order,(case,key,line,control)
                control0.append((line,out))
                for a in ['pid','when','cpu','wall','rss']:r[key+'_'+a]=fields[a]
                r[key+'_position']=idx
            assert control0[0]==control0[1]
            r.update(zip(['pay','ntimes','digest','rng','chains','steps','moves','fee','qg','e'],control0[0][0]))
            r.update(cpu_ratio=r['old_cpu']/r['new_cpu'],wall_ratio=r['old_wall']/r['new_wall'])
            dst.write_text(json.dumps(r))
            print(case,round(r['cpu_ratio'],4),round(r['wall_ratio'],4),round(cost(),1),flush=True)
        records.append(r)
    report(records,HERE/(folder.name+'.csv'))
    for key in ['cpu_ratio','wall_ratio']:
        print(key,len(records),round(statistics.geometric_mean(r[key] for r in records),6),sum(r[key]>1 for r in records))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('name');p.add_argument('--verify',action='store_true')
    p.add_argument('--check',action='store_true');p.add_argument('--long',action='store_true')
    a=p.parse_args()
    parts=package(a.name,a.verify)
    if a.check:check_pair(a.name,*parts)
    if a.long:check_pair(a.name,*parts,old25=True)
