"""Recreate candidate.cpp in the lab. --export initializes the source copy once."""
import hashlib
import sys
from run import variant, lab, src, text

mode='phased' if '--phased' in sys.argv else 'compat' if '--compat' in sys.argv else 'release'
assert '--export' not in sys.argv or mode=='release'
cpp=variant(mode)
where=src/'candidate.cpp' if '--export' in sys.argv else lab/('rebuilt.cpp' if mode=='release' else mode+'.cpp')
if where.exists() and '--export' in sys.argv:
    assert text(where)==cpp
else:
    where.write_bytes(cpp.encode('utf8'))
if '--export' not in sys.argv and mode=='release':
    assert text(src/'candidate.cpp')==cpp
print(where.name,len(cpp.encode('utf8')),hashlib.sha256(cpp.encode('utf8')).hexdigest())
