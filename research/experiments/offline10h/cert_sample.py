"""Validate two representative CPU-checkable signed integer tables. No device required."""
from port_check import *
from pathlib import Path
import shutil,argparse
DIR=HERE/'evidence/price-examples'
def samples(ship):
    table=read(HERE/'evidence/priced64-best.csv')
    for name in ['dev0-dense480','dev0-tight465']:
        r=next(x for x in table if x['case']==name)
        src=DATA/('priced64_'+name+'.npz')
        target=DIR/src.name
        if ship and not target.exists():
            DIR.mkdir(exist_ok=True)
            assert sha(src)==r['sha']
            shutil.copyfile(src,target)
        assert sha(target)==r['sha']
        with np.load(target,allow_pickle=False) as q:
            p=example(name)
            validated=independent(p,**q)
        assert int(r['integer'])==validated['integer']
        print(validated)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--ship',action='store_true')
    samples(a.parse_args().ship)
