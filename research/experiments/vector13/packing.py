"""Optional assembly and size check; the compressed file stays under build."""
import hashlib
import sys
import subprocess as sp
from run import variant, src, flags, lab
sys.path.insert(0,str(src.parent/'core13'))
from pack import packed, shorten

name='phased' if '--phased' in sys.argv else 'candidate'
source=variant(name)
data=shorten(packed(source,'vector13' if name=='candidate' else name))
print('bytes with CRLF',len(data)+data.count(b'\n'))
assert len(data)+data.count(b'\n')<=65535
if '--asm' in sys.argv:
    def compile(data):
        return sp.check_output(['g++','-x','c++','-std=c++23','-DNDEBUG','-O2','-S','-o','-','-'],
                               input=data,**flags)
    a=compile(source.encode('utf8'))
    b=compile(data)
    assert a==b
    print('identical GCC assembly',hashlib.sha256(a).hexdigest())
    (lab/('short.cpp' if name=='candidate' else name+'_short.cpp')).write_bytes(data)
