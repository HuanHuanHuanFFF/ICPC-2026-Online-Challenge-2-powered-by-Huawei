"""Standalone frozen-byte trials for the multiple-exception branch."""
from release import *
from lattice_verify import BOOK
from grid_verify import TARGET
import hashlib
def prepare():
    result=[]
    for line in (BOOK/'proofs.jsonl').read_text().splitlines():
        a=json.loads(line);name=a['case'];assert a['complete']
        assert casefile(name).exists(),name
        result.append(name)
    assert len(result)==24
    extra=[]
    for p in ['witnesses.jsonl','additional.jsonl']:
        for line in (TARGET/p).read_text().splitlines():
            a=json.loads(line);name=a['case']
            assert casefile(name).exists() and sha(casefile(name))==a['input_sha']
            extra.append(name)
    assert len(extra)==24
    return result,extra
def run(labels,slots,cutoff):
    first,extra=prepare()
    actions=[]
    rng=random.Random(7351678)
    for name in first:
        row=[(v+'-raw',name,4.52,0)for v in ['V205','V206']]
        rng.shuffle(row);actions+=row
    actions+=[('V206-raw',c,4.52,0)for c in extra+[a[0]for a in list(spec('dev'))[48:64]]]
    execute(labels,actions,slots,cutoff,False,timeout=5.)
    for prefix in ['lat','duo','vary','dev']:
        for v in ('V205-raw','V206-raw'):
            t=[r for r in load(labels)if r['version']==v and r['case'].startswith(prefix)]
            if not t:continue
            print(prefix,v,len(t),collections.Counter(r['status']for r in t),max(r['wall']for r in t),max(r['peak_ws']for r in t)/2**20)
def recheck(label,targets,until):
    # Repeat all affected program/case pairs, in a single worker and without changing their original verdicts.
    events=[]
    for src in targets:
        for r in load(src):
            if r['wall']>=5 or r['status'] in ['timeout','exit']:
                key=(r['version'],r['case'],4.52,0)
                if key not in events:events.append(key)
    print('selected',events,flush=True)
    if events:
        execute(label,events,1,until,False,timeout=5.)
        report(label)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--run');p.add_argument('--again');p.add_argument('--labels')
    p.add_argument('--slots',type=int,default=1);p.add_argument('--until')
    o=p.parse_args();end=dt.datetime.fromisoformat(o.until).timestamp() if o.until else None
    if o.run:run(o.run,o.slots,end)
    if o.again:recheck(o.again,o.labels.split(','),end)
