"""Verify replay identities, measured block alignment, raw candidate and paid outputs."""
from labfast import *
from emit import candidate
from duel import validate,ORIGINAL,ALT,buildone
import collections
SIZES={'counts':16,'p1':48,'p2':30,'p3':12,'p3b':30,'p3c':24,'p4':36,'p5':36,'p6':60,'p7':32}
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
def usage(tags):
    costs=read(WORK/'cost.csv')
    grouped=collections.defaultdict(list);pending=[]
    for r in costs:
        if r['kind']=='cc':
            pending.append(r);continue
        label=tags.get((r['pid'],r['when']),'counts' if r['kind']=='P' else 'p8')
        grouped[label].extend(pending+[r]);pending=[]
    if pending:grouped['open'].extend(pending)
    out=[]
    for name,data in grouped.items():
        compute=[a for a in data if a['kind']!='cc']
        out.append(dict(group=name,processes=len(data),solver=sum(x['kind']!='judge' for x in compute),judge=sum(x['kind']=='judge' for x in compute),
            compiler=len(data)-len(compute),cpu_no_cc=round(sum(float(r['cpu']) for r in compute),5),
            wall_cc=round(sum(float(x['wall']) for x in data if x['kind']=='cc'),5),
            whole_wall=round(sum(float(x['wall']) for x in data),5),max_ws=max((int(x['rss']) for x in compute),default=0),
            start_end_first=data[0]['when'],end_last=data[-1]['when']))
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
    if opt.resources:usage(tags)
