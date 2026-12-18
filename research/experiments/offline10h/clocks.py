"""Pack exact integer clock deltas with the checks for the unmodified RNG path."""
from lab import *
import argparse,base64
PACKAGE=HERE/'evidence'/'tapes.jsonl'
def unpack(raw):
    a=np.frombuffer(zlib.decompress(base64.b64decode(raw)),dtype='<u2')
    return (a.astype(np.int64).cumsum()*.001).astype('<f8').tobytes()
def verify_record(d):
    x=unpack(d['delta'])
    assert hashlib.sha256(x).hexdigest()==d['raw_sha']
    assert len(x)==8*d['run']['stat'][0]
    assert d['run']['input_sha']==sha(CACHE/'cases'/(d['run']['case']+'.in'))
    return x
def pack():
    rows=[]
    for folder in (CACHE/'reach',WORK/'clock'):
        for f in sorted(folder.glob('*.tape')):
            j=json.loads(f.with_suffix('.json').read_text())
            assert sha(f)==j['tape_sha'] and j['status']=='ok'
            b=zlib.decompress(f.read_bytes())
            t=np.frombuffer(b,dtype='<f8')
            d=np.diff(np.rint(t*1000).astype('i8'),prepend=0)
            assert 0<=d.min() and d.max()<65536
            x=base64.b64encode(zlib.compress(d.astype('<u2').tobytes(),9)).decode('ascii')
            v=dict(run=j,name=f.name,raw_sha=hashlib.sha256(b).hexdigest(),delta=x)
            assert verify_record(v)==b
            rows.append(v)
    assert len(rows)==32
    PACKAGE.write_text(''.join(json.dumps(r,separators=(',',':'))+'\n' for r in rows),encoding='ascii',newline='\n')
def readall():
    data=[json.loads(x) for x in PACKAGE.read_text().splitlines()]
    assert len(data)==32 and len(set(d['name'] for d in data))==len(data)
    return data
def verify():
    rows=readall()
    for d in rows:
        b=verify_record(d)
        tags=sorted((WORK/'t01').glob(Path(d['name']).stem+'.json'))
        if tags:
            z=json.loads(tags[0].read_text())
            assert z['count']==d['run']['stat'][3] and z['data']==sha(tags[0].with_suffix('.logz'))
    print('checked',len(rows),'tapes',sum(x['run']['stat'][3] for x in rows),'chains',PACKAGE.stat().st_size,'bytes')
def restore():
    folder=WORK/'recovered';folder.mkdir(exist_ok=True)
    for d in readall():
        p=folder/d['name'];assert p.parent==folder
        b=verify_record(d);meta=p.with_suffix('.json')
        if p.exists():
            assert zlib.decompress(p.read_bytes())==b
        else:p.write_bytes(zlib.compress(b,1))
        j=dict(d['run'],tape_sha=sha(p))
        if meta.exists():assert json.loads(meta.read_text())==j
        else:dump(meta,j)
    print(folder)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--pack',action='store_true');p.add_argument('--restore',action='store_true')
    opt=p.parse_args()
    if opt.pack:pack()
    verify()
    if opt.restore:restore()
