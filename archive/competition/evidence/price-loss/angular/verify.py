"""Read-only replay. All jobs and graph parameters are fixed; no solver."""
from hashlib import sha256
import gzip
import json
from pathlib import Path
import subprocess
import sys

from instances import one_trigger,two_chains
from joint import canned, graph


def run():
    base=Path(__file__).resolve().parent
    files={p.name for p in base.iterdir() if p.is_file() and p.name!='SHA256SUMS'}
    for line in (base/'SHA256SUMS').read_text().splitlines():
        digest,name=line.split('  ',1)
        assert name in files and sha256((base/name).read_bytes()).hexdigest()==digest,name
        files.remove(name)
    assert not files
    assert one_trigger()==gzip.decompress((base/'trigger.in.gz').read_bytes())
    assert two_chains()==gzip.decompress((base/'chain.in.gz').read_bytes())
    prior=json.loads((base/'nonuniform.json').read_bytes())
    hashes={x['file']:x for x in prior['files']}
    for name,m,j in canned()+[('dense',50000,15693),('eight',53124,18000)]:
        f='fifty' if m==50000 else name
        full=graph(name,m,j)
        assert full==gzip.decompress((base/(f+'.in.gz')).read_bytes())
        assert sha256(full).hexdigest()==hashes[f]['after_sha']
        lines=full.splitlines()
        old=500*j
        for k in range(1,501):
            amount,tail=lines[k].split(b' ',1)
            assert amount==f'{j//1000}.{j%1000:03d}'.rstrip('0').rstrip('.').encode()
            x=min(old,100000)
            old-=x
            lines[k]=f'{x//1000}.{x%1000:03d}'.rstrip('0').rstrip('.').encode()+b' '+tail
        assert not old and sha256(b'\n'.join(lines)+b'\n').hexdigest()==hashes[f]['before_sha']
    print('Source and data hashes, fixed inputs and per-task quality fields match.',flush=True)
    for name in ['direct','eight','contacts']:
        raw=subprocess.check_output([sys.executable,'-B',name+'.py'],cwd=base).replace(b'\r\n',b'\n')
        assert raw==(base/(name+'.json')).read_bytes(),name
        if name=='contacts':
            current=json.loads(raw)
            previous=prior['first_read']
            for new,old in zip(current['physical'],previous['physical'],strict=True):
                assert new.pop('source_sha256')!=old.pop('source_sha256')
            assert current==previous
        print(name,'matches',flush=True)


if __name__=='__main__':
    assert __debug__
    run()
