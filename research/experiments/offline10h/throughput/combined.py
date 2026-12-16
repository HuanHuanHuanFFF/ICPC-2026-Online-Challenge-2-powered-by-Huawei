"""P9 compatibility with the exact Hall projection and V206 rescue. No registry writes."""
from labfast import *
from emit import compiler
from narrow import integrate
from duel import validate,scorer,hashbytes
import importlib.util
PUB=HERE.parent
def owner():
    sys.path.insert(0,str(PUB))
    import lab
    spec=importlib.util.spec_from_file_location('current_offline_hall',PUB/'publish.py')
    pub=importlib.util.module_from_spec(spec);spec.loader.exec_module(pub)
    return pub
def source():
    p=owner()
    a=p.hall(p.parent()).encode()
    b=integrate(a.decode()).encode()
    full=p.pack(a);packed=p.pack(b)
    assert full==p.file('V207').read_bytes()
    print('parent',len(a),len(full),p.size(full),hashbytes(full),flush=True)
    print('variant',len(b),len(packed),p.size(packed),hashbytes(packed),flush=True)
    assert p.size(packed)<=65535 and all(x not in packed for x in [b'fopen(',b'getenv(',b'system(',b'cuda'])
    return p,a,b,full,packed
def check(p,a,b,full,packed):
    e0,e1=(compiler(s,['-E','-P','-DNDEBUG']) for s in (b,packed))
    assert p.hash_tokens(e0)==p.hash_tokens(e1)
    x,y=(compiler(s,['-S','-DNDEBUG','-o','-']) for s in (b,packed));assert x==y
    f=WORK/'combo-single.cpp'
    f.write_bytes(packed)
    binary=WORK/'combo-single.exe'
    run(['g++','-O2','-std=gnu++23',str(f),'-o',str(binary)],subprocess.DEVNULL,{},'cc',60)
    info=dict(parent=hashbytes(full),raw=hashbytes(b),sha=hashbytes(packed),nraw=len(b),lf=len(packed),crlf=p.size(packed),
              preproc=p.hash_tokens(e0),assembly=hashbytes(x),binary=sha(binary))
    report([info],HERE/'combo-source.csv')
    print('verified',info,flush=True)
def actors(s,record):
    s=playback(s.decode())
    s=one(s,'void fluxCredit(){','int activeHall;void fluxCredit(){')
    s=one(s,'int r=lround(.775*edgeScale);', '++activeHall;int r=lround(.775*edgeScale);')
    s=one(s,'auto& res=feasible?best:cheap;',r'''auto& res=feasible?best:cheap;fprintf(stderr,"%d\n",activeHall);''')
    if record:
        s=one(s,'Replay::start();','Replay::clocks.reserve(1<<18);')
        s=one(s,'''if(Replay::i>=Replay::clocks.size())abort();
    return Replay::clocks[Replay::i++];''','''double t=clock()*(1./CLOCKS_PER_SEC);
    Replay::clocks.push_back(t);++Replay::i;return t;''')
        s=one(s,'auto& res=feasible?best:cheap;',r'''auto& res=feasible?best:cheap;
auto f=fopen(getenv("TAPE"),"wb");if(!f)abort();
if(fwrite(Replay::clocks.data(),8,Replay::i,f)!=Replay::i||fclose(f))abort();''')
    return s.encode()
def executable(s,name):
    f=WORK/(name+'.cpp');exe=f.with_suffix('.exe');check=f.with_suffix('.lock')
    if check.is_file():assert check.read_text()==sha(exe) and f.read_bytes()==s
    else:
        f.write_bytes(s)
        run(['g++','-O2','-std=gnu++23',str(f),'-o',str(exe)],subprocess.DEVNULL,{},'cc',60)
        check.write_text(sha(exe))
    return exe
def confirm(a,b):
    rec=executable(actors(a,True),'hall-record');play=executable(actors(b,False),'hall-play')
    folder=WORK/'p9';folder.mkdir(exist_ok=True)
    cases=sorted((OLD/'cases').glob('dev0-*.in'))+[OLD/'cases'/f'dev{i}-blocky480.in' for i in range(1,4)]
    assert len(cases)==19
    judge=scorer()
    for p in cases:
        case=p.stem
        f=folder/(case+'.json');t=f.with_suffix('.tape');u=f.with_suffix('.txt')
        marks=dict(case=case,input_sha=sha(p),rec=sha(rec),play=sha(play))
        assert marks['input_sha']==json.loads(p.with_suffix('.json').read_text())['sha256']
        if f.exists():
            old=json.loads(f.read_text());assert all(old[x]==y for x,y in marks.items()) and sha(t)==old['tape'] and sha(u)==old['order'];continue
        env=dict(KEY='293130457',LIMIT='4.52',TAPE=str(t))
        with p.open('rb') as file:sta,aa,ar=run([str(rec)],file,env,'p9rec')
        with p.open('rb') as file:stb,bb,br=run([str(play)],file,env,'p9play')
        assert aa==bb and ar==br,(case,ar[:200],br[:200])
        stat=list(map(int,ar.split()));assert len(stat)==10 and stat[1]*8==t.stat().st_size
        u.write_bytes(aa);stg,gr,_=run([str(judge),str(p),str(u)],subprocess.DEVNULL,{},'p9judge',5)
        assert b'valid: yes' in gr
        score,fee,g,e=validate(p,u.read_bytes())
        assert fee==stat[-3] and e==stat[-1] and abs(score-float(gr.split(b'points:')[1]))<1e-9
        t.write_bytes(zlib.compress(t.read_bytes(),1))
        data=dict(**marks,order=sha(u),tape=sha(t),pay=stat[0],ntimes=stat[1],digest=stat[2],rng=stat[3],chains=stat[4],
                  steps=stat[5],moves=stat[6],fee=fee,g=g,e=e,score=score,judge=sha(judge))
        for name,tag in [(sta,'rec'),(stb,'play'),(stg,'judge')]:
            for field in ['cpu','wall','rss','when','pid']:data[tag+'_'+field]=name[field]
        f.write_text(json.dumps(data))
        print(case,stat[0],round(score,5),round(sta['cpu'],3),round(stb['cpu'],3),round(cost(),2),flush=True)
    rows=[json.loads(f.read_text()) for f in sorted(folder.glob('*.json'))]
    assert len(rows)==19
    report(rows,HERE/'p9.csv')
    print('total',len(rows),'Hall on',sum(r['pay'] for r in rows))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--check',action='store_true');p.add_argument('--confirm',action='store_true')
    opt=p.parse_args()
    parts=source()
    if opt.check:check(*parts)
    if opt.confirm:confirm(parts[1],parts[2])
