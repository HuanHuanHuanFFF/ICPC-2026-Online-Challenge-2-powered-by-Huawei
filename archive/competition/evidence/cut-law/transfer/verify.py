"""Read-only fingerprints, fixture reconstruction and byte-exact replay."""
import gzip
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys

import build
import partition


def replay():
    here = Path(__file__).resolve().parent
    remaining = {p.name for p in here.iterdir() if p.is_file() and p.name!='SHA256SUMS'}
    for line in (here/'SHA256SUMS').read_text(encoding='ascii').splitlines():
        expected,name = line.split('  ',1)
        assert name in remaining and sha256((here/name).read_bytes()).hexdigest()==expected,name
        remaining.remove(name)
    assert not remaining,remaining
    for bits,graph,table in [(17,'star','star'),(19,'fan','orbit')]:
        raw,desc = build.fixture(version=bits)
        assert gzip.decompress((here/(graph+'.in.gz')).read_bytes())==raw
        assert (json.dumps(desc,separators=(',',':'))+'\n').encode()==(here/(table+'.json')).read_bytes()
    assert gzip.decompress((here/'fifteen.in.gz').read_bytes())==partition.fixture()
    print('Checksums and three input fixtures match',flush=True)
    for name in ['sealed','atlas','check','partition']:
        raw = subprocess.check_output([sys.executable,'-B',name+'.py'],cwd=here)
        assert raw.replace(b'\r\n',b'\n')==(here/(name+'.json')).read_bytes(),name
        print(name,'matches',flush=True)


if __name__=='__main__':
    assert __debug__
    replay()
