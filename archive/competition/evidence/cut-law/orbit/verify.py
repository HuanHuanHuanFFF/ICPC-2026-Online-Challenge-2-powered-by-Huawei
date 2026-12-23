"""Read-only SHA and frozen output replay."""
import hashlib
from pathlib import Path
import subprocess
import sys

from examples import fixtures


def check():
    here = Path(__file__).resolve().parent
    owned = {f for f in here.iterdir() if f.suffix in {'.in', '.md', '.py', '.json'}}
    owned.add(here.parents[2] / 'knowledge/cut-law.md')
    for line in (here/'SHA256SUMS').read_text(encoding='ascii').splitlines():
        digest, raw = line.split('  ', 1)
        f = (here/raw).resolve()
        assert f in owned and hashlib.sha256(f.read_bytes()).hexdigest() == digest, raw
        owned.remove(f)
    assert not owned, owned
    for name, expected in fixtures():
        assert (here/name).read_bytes() == expected, name
    print('SHA and fixtures match', flush=True)
    for name in ['single','binary','family','stabilizer','direct']:
        raw = subprocess.check_output([sys.executable,'-B',name+'.py'],cwd=here)
        assert raw.replace(b'\r\n',b'\n') == (here/(name+'.json')).read_bytes(), name
        print(name, 'matches', flush=True)


if __name__ == '__main__':
    assert __debug__
    check()
