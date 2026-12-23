"""Read-only replay of exact masks and two off-support families."""

from json import loads
from pathlib import Path
import capacity
import detour
import color_exact

HERE=Path(__file__).resolve().parent


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Checks require assertions')
    for name,module in (('capacity',capacity),('detour',detour)):
        actual=module.check() if name=='capacity' else module.report()
        assert loads((HERE/(name+'.json')).read_bytes())==actual
        final=actual.pop('rows')[-1]
        print(name,actual)
        print('m=125',{k:v for k,v in final.items() if k not in ('by_s','paths')})
    data=color_exact.report()
    assert loads((HERE/'color_exact.json').read_bytes())==data
    print('color exact',data['tests'],data['first_short'])
