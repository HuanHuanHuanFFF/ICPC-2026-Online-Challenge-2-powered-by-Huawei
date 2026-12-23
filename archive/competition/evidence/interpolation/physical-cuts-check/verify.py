"""Check frozen bytes, rerun both independent geometric counts and fee checks."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys


if __name__=='__main__':
    assert __debug__
    here = Path(__file__).resolve().parent
    pending = {f.name for f in here.iterdir() if f.is_file() and f.name!='SHA256SUMS'}
    for line in (here/'SHA256SUMS').read_text(encoding='ascii').splitlines():
        digest,filename = line.split('  ',1)
        assert filename in pending and sha256((here/filename).read_bytes()).hexdigest()==digest,filename
        pending.remove(filename)
    assert not pending
    subprocess.run([sys.executable,'-B','audit.py'],cwd=here,check=True)
    raw = subprocess.check_output([sys.executable,'-B','second.py'],cwd=here)
    assert raw.replace(b'\r\n',b'\n')==(here/'second.json').read_bytes()
    print('Reverse sweep, independent pair and seam accounts, hull and common order all match.')
