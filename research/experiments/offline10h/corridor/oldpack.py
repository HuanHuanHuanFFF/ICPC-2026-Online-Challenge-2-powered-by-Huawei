from scan import *
import json,struct
def packed():
    folder=out/'oldpairs';folder.mkdir(exist_ok=True)
    terminal={r['case']:r for r in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    srv=read(field/'runs.csv')+read(field/'long300.csv')
    existing={tuple(v[k] for k in ['case','version','seconds','seed']):v for v in srv}
    groups=collections.defaultdict(list)
    for line in (field/'orders.txt').read_text().splitlines():
        name,*order=line.split();key=tuple(name.split('__'))
        r=existing[key]
        groups[r['case']].append(dict(**r,order=list(map(int,order)),batch='master'))
    for line in (field/'long-orders.jsonl').read_text().splitlines():
        v=json.loads(line);v['batch']='repeat'
        groups[v['case']].append(v)
    for label in ['far900','retry']:
        tbl={(r['case'],r['version']):r for r in read(field/(label+'.csv'))}
        for line in (field/(label+'.txt')).read_text().splitlines():
            c,v,*a=line.split()
            groups[c].append(dict(**tbl[c,v],order=list(map(int,a)),batch=label))
    meta=[]
    assert set(groups)==set(terminal) and len(groups)==64
    for c,p in sorted(terminal.items()):
        assert p['input_sha']==sha((old/'cases'/(c+'.in')).read_bytes())
        g=groups[c]
        assert abs(max(float(v['score']) for v in g)-p['score'])<1.e-8
        assert any(v['order']==p['order'] for v in g)
        with (folder/(c+'.bin')).open('wb') as f:
            f.write(struct.pack('<i',len(g)+1))
            for j,r in enumerate([p]+g):
                assert sorted(r['order'])==list(range(1,len(p['order'])+1))
                f.write(struct.pack('<d',float(r['score'])))
                np.asarray(r['order'],'<u2').tofile(f)
                if j:meta.append(dict(case=c,j=j,batch=r['batch'],version=r['version'],seconds=int(r['seconds']),seed=int(r['seed']),score=float(r['score'])))
    assert len(meta)==1672
    save(out/'oldpairs.csv',meta)
    print('packed',len(terminal),'plus',len(meta))
if __name__=='__main__':packed()
