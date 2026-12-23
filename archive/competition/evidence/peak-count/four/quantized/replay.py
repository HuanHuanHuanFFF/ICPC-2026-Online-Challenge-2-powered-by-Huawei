"""Read-only replay of the two finite certificates."""

from hashlib import sha256
from json import loads,dumps
from pathlib import Path

import energy
import finite


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Enable assertions')
    base=Path(__file__).resolve().parent
    for line in (base/'SHA256SUMS').read_text(encoding='utf-8-sig').splitlines():
        sha,name=line.split('  ',1)
        assert sha256((base/name).read_bytes()).hexdigest()==sha,name
    for module in (energy,finite):
        expected=loads((base/(module.__name__+'.json')).read_bytes())
        assert loads(dumps(module.run()))==expected
        print(module.__name__,'verified',flush=True)
