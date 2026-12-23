"""Read-only replay of the two inputs, exact bills and arithmetic tables."""
from hashlib import sha256
import gzip
from pathlib import Path
import subprocess
import sys


def run():
    here=Path(__file__).resolve().parent
    files={p.name for p in here.iterdir() if p.is_file() and p.name!='SHA256SUMS'}
    for line in (here/'SHA256SUMS').read_text(encoding='ascii').splitlines():
        digest,name=line.split('  ',1)
        assert name in files and sha256((here/name).read_bytes()).hexdigest()==digest,name
        files.remove(name)
    assert not files,sorted(files)
    dependencies={
        'bounds.py':'070caca9f241e9376aa237a9a967e104b64c0d6db2e1dd8f965a45daef5b5d87',
        'instances.py':'237ad1c241af628abc3cd33a85f6609c158de11e99d25474957d1a3a1c37fa0a',
    }
    for name,digest in dependencies.items():
        assert sha256((here.parent/name).read_bytes()).hexdigest()==digest,name
    from frame import graph
    from menu import input_data
    for name,source in [('frame',graph),('menu',input_data)]:
        data=gzip.decompress((here/(name+'.in.gz')).read_bytes())
        assert data==source()
        print(name,sha256(data).hexdigest(),flush=True)
    for name in ['scores','menu','frontier','ratio']:
        data=subprocess.check_output([sys.executable,'-B',name+'.py'],cwd=here)
        assert data.replace(b'\r\n',b'\n')==(here/(name+'.json')).read_bytes(),name
        print(name,'verified',flush=True)


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Run without -O')
    run()
