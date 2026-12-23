"""Read-only replay and local source hashes."""
import hashlib
from pathlib import Path
import subprocess
import sys

if __name__=='__main__':
    assert __debug__
    root=Path(__file__).resolve().parent
    files={p.name for p in root.iterdir() if p.is_file() and p.name!='SHA256SUMS'}
    for line in (root/'SHA256SUMS').read_text().splitlines():
        digest,name=line.split('  ',1)
        assert name in files and hashlib.sha256((root/name).read_bytes()).hexdigest()==digest
        files.remove(name)
    assert not files
    out=subprocess.check_output([sys.executable,'-B','grid.py'],cwd=root)
    assert out.replace(b'\r\n',b'\n')==(root/'result.json').read_bytes()
    print('Marker data, local inequalities, equality sets, all quality winners and minimum gap match.')
