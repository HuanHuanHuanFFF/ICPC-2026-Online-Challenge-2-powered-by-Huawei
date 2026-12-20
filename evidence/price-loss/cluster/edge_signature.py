"""Optional local replay of frozen physical order signatures. Read only existing orders."""

from collections import defaultdict
from contextlib import redirect_stdout
from hashlib import sha256
from io import StringIO
from itertools import pairwise
from pathlib import Path
import gzip
import json
import sys

from signatures import distances,encode

HERE=Path(__file__).resolve().parent
SOURCE=HERE.parent/'records'
sys.path.insert(0,str(SOURCE))
import sample


def fingerprint(data):
    return sha256(data).hexdigest()


def replay(path,write):
    bills=(SOURCE/'bills.json.gz').read_bytes()
    assert fingerprint(bills)=='c84753e2b726233caff9c34f307e5af3ce3a13be066efd17712557f3ce6e2d8f'
    raw=(SOURCE/'patches.json.gz').read_bytes()
    assert fingerprint(raw)=='3fed36c03822551c4d58200c17f63a795cc67a34c816e2d7c2b7089c507ef49f'
    links=json.loads(gzip.decompress(raw))
    payload={}

    def inspect(name,raw,unique,g):
        owners=defaultdict(int)
        for i,key in enumerate(sorted(unique)):
            for x,y in pairwise(unique[key]):
                owners[(x-1)*g.n+y-1]|=1<<i
        cells=defaultdict(list)
        for pos,mask in owners.items():
            cells[mask].append(pos)
        full=[]
        for mask,positions in sorted(cells.items()):
            low=min(positions,key=lambda j:(g.G[j],j))
            high=min(positions,key=lambda j:(-g.G[j],j))
            full.append([format(mask,'x'),len(positions),low,g.G[low],high,g.G[high]])
        assert len(full)==links[name]['signatures']
        assert fingerprint(sample.encoded(full))==links[name]['edge_sha']
        payload[name]=full

    sample.ON_GRAPH=inspect
    with redirect_stdout(StringIO()):
        rebuilt=sample.capture(path)
    assert sample.encoded(rebuilt)==gzip.decompress(bills)
    assert links.keys()==payload.keys()
    old=fingerprint(gzip.compress(sample.encoded(payload),mtime=0))
    assert old=='64077f3d9270c7178117c3c7402b9d7c8b704cfe5e70cf696c834a04633e54b8'
    print('full signatures',len(payload),sum(map(len,payload.values())),old,flush=True)
    graphs=rebuilt['graphs']
    masks=encode({n:distances(graphs[n],rows) for n,rows in payload.items()})
    packed=gzip.compress(masks,mtime=0)
    print('compact',len(packed),fingerprint(packed))
    dst=HERE/'nearby.json.gz'
    if write:
        with dst.open('xb') as f:
            f.write(packed)
    assert gzip.decompress(dst.read_bytes())==masks


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Require assertions')
    replay(Path(sys.argv[1]),'--write' in sys.argv)
