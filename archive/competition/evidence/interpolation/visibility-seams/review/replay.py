"""Check the stored review, including every count layer."""
from hashlib import sha256
import json
from pathlib import Path

import angles
import layers
import matching


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Enable assertions')
    base=Path(__file__).resolve().parent
    for line in (base/'SHA256SUMS').read_text(encoding='utf-8-sig').splitlines():
        checksum,name=line.split('  ',1)
        assert sha256((base.parents[3]/name).read_bytes()).hexdigest()==checksum,name
    for module in (matching,angles,layers):
        test=module.run()
        assert test==json.loads((base/(module.__name__+'.json')).read_bytes())
        print(module.__name__,'verified',flush=True)
