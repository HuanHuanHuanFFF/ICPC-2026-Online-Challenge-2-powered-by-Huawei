"""Check exact single-file bytes, preprocessing and O2 assembly, plus archived stress cases."""
from formal import *
from atlas import atlas
IDENT={'V211':'5ddb45d8d1ac6c90ba8addcb79dd54fe3b3c38d0b8823b32166146365f49157f',
       'V213':'951fc1aea9ad4b0d2e36b42437fbd3684032459875f4d32faa5b15d9aac0d548'}
def guards(v):
    extra=[x['case'] for f in ['factored','fact-160'] for x in read(E/(f+'-locks.csv')) if x['complete']=='1']
    parts={'smoke':suite('smoke'),'pressure':suite('pressure'),'boundary':suite('boundary'),'extra':extra}
    labels=['pressure'+v[1:]]+(['smoke211','edge211','t42guard'] if v=='V211' else ['g'+v[1:]])
    a=[x for k in labels for x in read(E/(k+'-judged.csv')) if x['version']==v+'-raw']
    assert len(a)==sum(map(len,parts.values()))==197 and len({x['input_sha'] for x in a})==191
    assert collections.Counter(x['case'] for x in a)==collections.Counter(y for t in parts.values() for y in t)
    for x in a:
        assert sha(loc(x['case']))==x['input_sha'] and x['source_sha']==IDENT[v]
        assert x['scorer'] and float(x['os_lifetime'])<=5 and int(x['peak_ws'])<=256*2**20
        assert (x['status']=='ok' and x['verdict']=='valid') or (x['status']=='budget' and x['verdict']=='invalid')
    assert {x['case'] for x in a if x['verdict']!='valid'}==({'new42x8-pins'} if v=='V211' else set())
    return dict(records=len(a),distinct=len({x['input_sha'] for x in a}),valid=sum(x['verdict']=='valid' for x in a),
                lifetime=max(float(x['os_lifetime']) for x in a),wall=max(float(x['wall']) for x in a),peak_ws=max(int(x['peak_ws']) for x in a),
                cpu=sum(float(x['cpu']) for x in a),judge_cpu=sum(float(x['judge_cpu']) for x in a))
def check(v):
    p=publish.file(v);assert sha(p)==IDENT[v]
    raw=publish.full(v);data=p.read_bytes()
    assert atlas(raw)==data
    a,b=[publish.hash_tokens(publish.release.expanded(x)) for x in (raw,data)]
    assert a==b and publish.size(data)<=65535
    x,y=[publish.release.pack.assembly(z,'-O2') for z in (raw,data)]
    assert x==y
    return dict(v=v,sha=sha(p),raw=build.sha(raw),tokens=a,asm=build.sha(x),lf=len(data),crlf=publish.size(data))
if __name__=='__main__':
    rec=[]
    for v in IDENT:
        row=check(v);print(row,flush=True);rec.append(row)
    for row in rec:
        row.update(guards(row['v']));print(row['v'],row['valid'],row['lifetime'],row['peak_ws'])
    write(E/'guard-frozen.csv',rec)
