"""AL262 vs one frozen throughput-only profile. Development clock, no official submission."""
from emit import *
ORIGINAL=14536031621304249141
ALT=137204168822449
OFFICIAL=ROOT/'build/cf2291/files/local_scorer.cpp'
def hashbytes(b):return hashlib.sha256(b).hexdigest()
def buildone(x,seed):
    if x=='B':src=al().encode()
    else:src=candidate(x)
    if seed!=ORIGINAL:src=one(src.decode(),'seed='+str(ORIGINAL)+'ULL','seed='+str(seed)+'ULL').encode()
    target=WORK/(x+('-single' if seed==ORIGINAL else '-alt')+'.cpp')
    binary=target.with_suffix('.exe');meta=target.with_suffix('.lock')
    if x!='B' and seed==ORIGINAL:
        m=read(HERE/('source-'+x+'.csv'))[0]
        assert target.read_bytes()==src and sha(binary)==m['binary']
    elif meta.exists():
        assert target.read_bytes()==src and sha(binary)==meta.read_text()
    else:
        target.write_bytes(src)
        run(['g++','-O2','-std=gnu++23',str(target),'-o',str(binary)],subprocess.DEVNULL,{},'cc',55)
        meta.write_text(sha(binary))
    return binary
def scorer():
    assert sha(OFFICIAL)=='b667d71cbbe894311f16f688139922a632a0dd3aace1f9dc83758a8df46cd22e'
    exe=WORK/'judge.exe';lock=WORK/'judge.lock'
    if lock.exists():assert sha(exe)==lock.read_text()
    else:
        run(['g++','-O2','-std=c++17',str(OFFICIAL),'-o',str(exe)],subprocess.DEVNULL,{},'cc',30)
        lock.write_text(sha(exe))
    return exe
def thousand(x):
    a,_,b=x.partition(b'.');return 1000*int(a)+int(b.ljust(3,b'0'))
def validate(path,out):
    words=path.read_bytes().split()
    n,L,B=map(int,words[:3])
    raw=out.split();assert all(w.isdigit() and len(w)<=10 for w in raw)
    order=[int(w)-1 for w in raw];assert sorted(order)==list(range(n))
    pos=[0]*n
    fee=q=g=e=0
    for j,x in enumerate(order):
        pos[x]=j
        k=3+4*x
        q+=thousand(words[k]);length,p,r=map(int,words[k+1:k+4])
        fee+=L*p+r*length;L+=length
        if j:
            t=3+4*n+order[j-1]*n+x
            g+=thousand(words[t]);e+=thousand(words[t+n*n])
    t=3+4*n+2*n*n;m=int(words[t]);t+=1
    for _ in range(m):
        i,j=map(int,words[t:t+2]);t+=2
        assert pos[i-1]<pos[j-1]
    for x in range(n):
        i,j=map(int,words[t:t+2]);t+=2
        assert i<=pos[x]+1<=j
    assert t==len(words) and fee<=B
    den=q+100000*(n-1)
    value=100*((q+g)/den if den else 1.)*math.exp(-fee/B-.000002*e)
    return value,fee,g,e
def single(folder,case,idx,seed,x,solver,judge):
    k=case+'_'+str(seed)+'_'+x
    p=folder/(k+'.json');f=folder/(k+'.txt');inp=OLD/'cases'/(case+'.in')
    need=dict(case=case,seed=seed,name=x,position=idx,input_sha=sha(inp),solver=sha(solver),source=sha(solver.with_suffix('.cpp')),judge=sha(judge))
    assert need['input_sha']==json.loads(inp.with_suffix('.json').read_text())['sha256']
    if p.exists():
        v=json.loads(p.read_text());assert all(v[a]==b for a,b in need.items()) and sha(f)==v['order']
        return
    with inp.open('rb') as src:
        fields,out,err=run([str(solver)],src,{},'wall-'+x,5.,True)
    f.write_bytes(out)
    result=dict(**need,**fields,order=sha(f),error=err[:300].decode(errors='replace'),status='ok',score=0.)
    if fields['timeout'] or fields['os_lifetime']>5.:result['status']='timeout'
    elif fields['exit']:result['status']='exit'
    elif fields['rss']>256*1024**2:result['status']='memory'
    else:
        stats,body,_=run([str(judge),str(inp),str(f)],subprocess.DEVNULL,{},'judge',5,True)
        result.update(judge_cpu=stats['cpu'],judge_wall=stats['wall'])
        if stats['exit'] or b'valid: yes' not in body:result['status']='invalid'
        else:
            value,fee,g,e=validate(inp,out)
            scored=float(re.search(rb'points:\s*([0-9.]+)',body).group(1))
            assert abs(value-scored)<1e-9 and b'cost: '+str(fee).encode()+b' /' in body
            result.update(score=scored,recomputed=value,fee=fee,g=g,e=e)
    p.write_text(json.dumps(result))
    print(case,seed,x,result['status'],round(result['score'],6),round(fields['wall'],3),round(fields['cpu'],3),round(cost(),2),flush=True)
def analyze(label,arm,save=False):
    rows=[json.loads(p.read_text()) for p in sorted((WORK/label).glob('*.json'))]
    if not rows:return
    print('rows',len(rows),'bad',sum(x['status']!='ok' for x in rows),'wall max',max(x['wall'] for x in rows),'os max',max(x['os_lifetime'] for x in rows))
    if save:
        report(rows,HERE/(label+'.csv'))
        with (HERE/(label+'-orders.txt')).open('w',encoding='ascii',newline='\n') as f:
            for r in rows:
                p=WORK/label/(r['case']+'_'+str(r['seed'])+'_'+r['name']+'.txt')
                assert sha(p)==r['order']
                print(r['case'],r['seed'],r['name'],*p.read_text().split(),file=f)
    q={(x['case'],x['seed'],x['name']):x for x in rows}
    for ok in [False,True]:
        per={}
        for seed in (ORIGINAL,ALT):
            vec=[]
            for (c,k,x),v in q.items():
                if x!=arm or k!=seed or (c,k,'B') not in q:continue
                b=q[c,k,'B']
                if ok and (b['status']!='ok' or v['status']!='ok'):continue
                val=v['score']-b['score'];vec.append(val)
                per.setdefault(c,[]).append(val)
            if vec:print('valid_only' if ok else 'all',seed,len(vec),round(statistics.mean(vec),6),round(statistics.median(vec),6),sum(v>0 for v in vec),sum(v<0 for v in vec))
        if per:
            z=[statistics.mean(a) for a in per.values()]
            rng=random.Random(711238598)
            m=sorted(sum(rng.choices(z,k=len(z)))/len(z) for _ in range(4000))
            print('graph',len(z),*(round(v,6) for v in [statistics.mean(z),statistics.median(z),m[100],m[3899]]))
        if all(x['status']=='ok' for x in rows):break
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('label');p.add_argument('arm');p.add_argument('--run',action='store_true');p.add_argument('--save',action='store_true')
    p.add_argument('--groups',default='1,3');p.add_argument('--one',action='store_true');o=p.parse_args()
    if o.run:
        folder=WORK/o.label;folder.mkdir(exist_ok=True)
        seeds=[ORIGINAL] if o.one else [ORIGINAL,ALT]
        binary={(x,j):buildone(x,j) for j in seeds for x in ('B',o.arm)};judge=scorer()
        names=[p.stem for i in o.groups.split(',') for p in sorted((OLD/'cases').glob('dev'+i+'-*.in'))]
        assert len(names)==16*len(o.groups.split(','))
        rng=random.Random(15231870);rng.shuffle(names);flip={c:rng.randrange(2) for c in names}
        for j,seed in enumerate(seeds):
            for c in (names if j==0 else names[::-1]):
                v=['B',o.arm] if flip[c]==j else [o.arm,'B']
                for i,x in enumerate(v):single(folder,c,i,seed,x,binary[x,seed],judge)
    analyze(o.label,o.arm,o.save)
