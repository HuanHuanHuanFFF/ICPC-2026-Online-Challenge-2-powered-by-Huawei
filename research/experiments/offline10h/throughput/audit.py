"""Verify replay identities, measured block alignment, raw candidate and paid outputs."""
from labfast import *
from emit import candidate
from duel import validate,ORIGINAL,ALT,buildone
import collections
SIZES={'counts':16,'p1':48,'p2':30,'p3':12,'p3b':30,'p3c':24,'p4':36,'p5':36,'p6':60,'p7':32}
for stage,count in [('p10',48),('p11',42),('p12',48)]:
    if (HERE/(stage+'.csv')).exists():SIZES[stage]=count
def check_replay(label):
    records=read(HERE/(label+'.csv'))
    assert len(records)==SIZES[label]
    seen=set();allbins=set()
    for r in records:
        case=r['case'];version=r['name'];tag=(case,version,r['rep'])
        assert tag not in seen;seen.add(tag)
        exe=WORK/(version+'.exe')
        if version not in allbins:
            allbins.add(version)
            assert exe.with_suffix('.cpp').read_bytes()==playback(patch(al(),version)).encode()
        assert r['bin']==sha(exe)
        ref=next((OLD/'reach').glob(case+'_*.json'));assert r['run']==sha(ref)
        p=WORK/label/(ref.stem+'_'+version+'_'+r['rep']+'.json')
        d=json.loads(p.read_text())
        assert all(str(x)==r[k] for k,x in d.items())
        if 'trace' in d:assert sha(p.with_suffix('.txt'))==r['trace']
    return records
def check_paid(label):
    rows=read(HERE/(label+'.csv'))
    q=(HERE/(label+'-orders.txt')).read_text().splitlines()
    assert len(rows)==len(q) and len(set((x['case'],x['name'],x['seed']) for x in rows))==len(rows)
    n=0
    for r,line in zip(rows,q):
        c,k,v,*order=line.split()
        assert (c,k,v)==(r['case'],r['seed'],r['name'])
        inp=OLD/'cases'/(c+'.in');f=WORK/label/(c+'_'+k+'_'+v+'.txt')
        assert sha(inp)==r['input_sha'] and sha(f)==r['order'] and order==f.read_text().split()
        binary=WORK/(v+('-single' if int(k)==ORIGINAL else '-alt')+'.exe')
        assert sha(binary)==r['solver'] and sha(binary.with_suffix('.cpp'))==r['source']
        assert sha(WORK/'judge.exe')==r['judge']
        if r['status']=='ok':
            value,fee,g,e=validate(inp,f.read_bytes())
            assert abs(float(r['score'])-value)<1.e-9 and (fee,g,e)==tuple(map(int,(r['fee'],r['g'],r['e'])))
            n+=1
        else:assert float(r['score'])==0.
    print('paid',len(rows),n)
def check_combo():
    rows=read(HERE/'p9.csv')
    assert len(rows)==19 and sum(int(r['pay']) for r in rows)==4
    f=read(HERE/'combo-source.csv')[0]
    assert f['binary']==sha(WORK/'combo-single.exe') and f['sha']==sha(WORK/'combo-single.cpp')
    assert f['sha']==sha(next((ROOT/'research'/'solvers').glob('*-V208.cpp')))
    for r in rows:
        case=r['case'];p=WORK/'p9'/(case+'.json')
        assert all(str(v)==r[k] for k,v in json.loads(p.read_text()).items())
        assert r['rec']==sha(WORK/'hall-record.exe') and r['play']==sha(WORK/'hall-play.exe')
        assert r['tape']==sha(p.with_suffix('.tape')) and r['order']==sha(p.with_suffix('.txt'))
        inp=OLD/'cases'/(case+'.in')
        assert r['input_sha']==sha(inp)
        assert len(zlib.decompress(p.with_suffix('.tape').read_bytes()))==8*int(r['ntimes'])
        val,fee,g,e=validate(inp,p.with_suffix('.txt').read_bytes())
        assert abs(val-float(r['score']))<1e-9 and (fee,g,e)==tuple(map(int,(r['fee'],r['g'],r['e'])))
    print('combo',len(rows),f['sha'])
def check_refined():
    f=read(HERE/'candidate2.csv')[0]
    assert f['binary']==sha(WORK/'candidate2.exe') and f['dest']==sha(WORK/'candidate2.cpp')
    assert f['upstream']==sha(WORK/'combo-single.cpp')
    for label in ['p14-2','late2']:
        if not (HERE/(label+'.csv')).exists():continue
        rows=read(HERE/(label+'.csv'))
        for r in rows:
            c=r['case']
            p=WORK/label/(c+'.json')
            assert all(str(v)==r[k] for k,v in json.loads(p.read_text()).items())
            assert r['parent']==sha(WORK/'hall-play.exe') and r['test']==sha(WORK/'hall-test2.exe')
            src=WORK/'p9'/(c+'.json') if label=='p14-2' else next((WORK.parent/'clock').glob(c+'_25_*.json'))
            assert sha(src)==r['original']
        print(label,len(rows),f['dest'])
    if (HERE/'p16.csv').exists():
        for r in read(HERE/'p16.csv'):
            path=WORK/'widths'/('k'+r['k']+('-group' if r['grouped']=='True' else ''))
            for key,tag in [('test.in','sha'),('clock.bin','clock'),('target.out','target'),('actual.out','result')]:
                assert sha(path/key)==r[tag]
            for key in ['actual','target']:
                v=validate(path/'test.in',(path/(key+'.out')).read_bytes())[0]
                assert abs(v-float(r[key+'_score']))<1.e-9
        print('width',len(read(HERE/'p16.csv')))
def check_screen(labels):
    from verify_positive import info
    from duel import thousand
    cache=collections.defaultdict(list)
    for label,expected,binary in labels:
        data=HERE/(label+'.csv')
        if not data.exists():continue
        rows=read(data)
        out=(HERE/(label+'-orders.txt')).read_text().splitlines()
        assert len(rows)==len(out)==expected
        assert len(set((r['case'],r['seed'],r['arm']) for r in rows))==expected
        exe=sha(WORK/(binary+'.exe'))
        for row,record in zip(rows,out):
            c,k,seed,*a=record.split()
            assert exe==row['binary'] and (c,k,seed)==(row['case'],row['arm'],row['seed'])
            f=WORK/label/(c+'_'+k+'_'+seed+'.txt')
            assert sha(f)==row['order'] and a==f.read_text().split()
            assert all(str(v)==row[key] for key,v in json.loads(f.with_suffix('.json').read_text()).items())
            cache[c].append((row,list(map(int,a))))
        print(label,expected,exe)
    for c,items in cache.items():
        path=OLD/'cases'/(c+'.in')
        limit,exact=info(path);h=sha(path)
        n=len(items[0][1])
        source=path.read_bytes().split(None,3+4*n)
        den=sum(thousand(source[j]) for j in range(3,3+4*n,4))+100000*(n-1)
        for row,arr in items:
            assert row['input_sha']==h
            if row['status']!='ok':
                assert float(row['score'])==0
                continue
            g,e,k=exact(arr)
            s=100*g/den*math.exp(-k/limit-2.e-6*e)
            assert abs(s-float(row['score']))<1e-9 and s>0 and int(row['fee'])==k
            assert int(row['e'])==e and int(row['rss'])<=256*2**20 and float(row['os_lifetime'])<=5
def usage(tags):
    costs=read(WORK/'cost.csv')
    grouped=collections.defaultdict(list);pending=[]
    for r in costs:
        if r['kind']=='cc':
            pending.append(r);continue
        label=tags.get((r['pid'],r['when']),'counts' if r['kind']=='P' else 'p9' if r['kind'].startswith('p9') else 'p8')
        if r['kind'].startswith(('p14-','late')):label=r['kind']
        if r['kind'].startswith('p16'):label='p16'
        if r['kind'] in ['p26a','p26b'] or r['kind'] in {f'p{i}' for i in range(17,41)}:label=r['kind']
        grouped[label].extend(pending+[r]);pending=[]
    if pending:grouped['open'].extend(pending)
    out=[]
    for name,data in grouped.items():
        compute=[a for a in data if a['kind']!='cc']
        out.append(dict(group=name,processes=len(data),solver=sum(not x['kind'].endswith('judge') for x in compute),judge=sum(x['kind'].endswith('judge') for x in compute),
            compiler=len(data)-len(compute),cpu_no_cc=round(sum(float(r['cpu']) for r in compute),5),
            wall_cc=round(sum(float(x['wall']) for x in data if x['kind']=='cc'),5),
            whole_wall=round(sum(float(x['wall']) for x in data),5),max_ws=max((int(x['rss']) for x in compute),default=0),
            finish_first=data[0]['when'],finish_last=data[-1]['when']))
    report(out,HERE/'resources.csv')
    print('charged',cost(),len(costs),'external CPU excl cc',sum(r['cpu_no_cc'] for r in out))
if __name__=='__main__':
    signal=argparse.ArgumentParser();signal.add_argument('--paid');signal.add_argument('--resources',action='store_true')
    opt=signal.parse_args()
    tags={}
    for name in SIZES:
        rows=check_replay(name)
        print(name,len(rows))
        for r in rows:tags[r['pid'],r['when']]=name
    assert (WORK/'C-single.cpp').read_bytes()==candidate('C')
    print('source',sha(WORK/'C-single.cpp'))
    if opt.paid:check_paid(opt.paid)
    if (HERE/'p9.csv').exists():check_combo()
    if (HERE/'candidate2.csv').exists():check_refined()
    if opt.paid:check_screen([('p22',96,'p22'),('p25',224,'p25'),('p26a',96,'p25'),('p26b',32,'p25')])
    if opt.resources:usage(tags)
