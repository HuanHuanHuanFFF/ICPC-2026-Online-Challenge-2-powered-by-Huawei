"""By default only read frozen local inputs and rerun the finite checks."""

from argparse import ArgumentParser
from json import loads
from math import isclose
from pathlib import Path
from subprocess import run as subprocess_run
from tempfile import TemporaryDirectory

import audit
import colors
import flows
import local
import unit
import verify

HERE = Path(__file__).resolve().parent


def compare(a, b):
    if isinstance(a, dict):
        a = {str(k):v for k,v in a.items()}
        b = {str(k):v for k,v in b.items()}
        assert a.keys()==b.keys()
        for k in a:
            compare(a[k], b[k])
    elif isinstance(a, (tuple,list)):
        for x,y in zip(a,b,strict=True):
            compare(x,y)
    elif isinstance(a, float):
        assert isclose(a,b,rel_tol=2e-11,abs_tol=1e-10), (a,b)
    else:
        assert a==b, (a,b)


def data(name):
    return loads((HERE/name).read_bytes())


def main(raw, rerun):
    if not __debug__:
        raise RuntimeError('Checks require Python assertions')
    orders = data('orders.json')['pairs']
    if raw:
        from extract import extract
        compare(data('orders.json'), extract(raw))
        print('source orders', len(orders))
    for name, function in [('flows',flows.run), ('unit',unit.report), ('local',local.report),
                           ('audit',audit.run), ('verify',verify.run)]:
        compare(data(name+'.json'), function())
        print(name, 'matched')
    saved = data('colors.json')
    if rerun:
        with TemporaryDirectory(dir=HERE, prefix='recount-') as folder:
            exe = Path(folder)/'colors.exe'
            subprocess_run(['g++','-O2','-std=c++17',str(HERE/'colors.cpp'),'-o',str(exe)],check=True)
            compare(saved, colors.run(exe,'all'))
            print('color conditional streams matched')
    group = {}
    for j,(r,result) in enumerate(zip(orders,saved['runs'],strict=True)):
        _,size,draws,k = colors.design(j,r)
        assert result['row']==j and result['components']==k
        assert (result['accepted']==draws and result['seed']==colors.SEED+j if draws else
                result['trials']==size and result['seed'] is None)
        exp = local.local(colors.word(r))['odd_one']
        assert abs(result['moments'][11][0]/result['accepted']-float(exp))<1e-10
        tag='REC' if r['panel']=='REC' else r['member']
        for label in (tag,tag+'_'+r['case']):
            group.setdefault(label,[]).append(result)
    compare({k:colors.summarize(v) for k,v in group.items()}, saved['summary'])
    print('color summaries matched',len(orders))
    for tag in ('REC','H','P'):
        stats=saved['summary'][tag]
        print(tag, 'exact',stats['exact'], 'short',stats['stats']['short'])


if __name__=='__main__':
    parser = ArgumentParser()
    parser.add_argument('--archive',type=Path)
    parser.add_argument('--recount',action='store_true')
    args = parser.parse_args()
    main(args.archive,args.recount)
