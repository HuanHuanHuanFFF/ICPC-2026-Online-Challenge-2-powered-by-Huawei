"""Read-only replication. All arithmetic for the interval endpoints is rational."""

from argparse import ArgumentParser
from hashlib import sha256
from json import loads,dumps
from fractions import Fraction as F
from pathlib import Path
from math import isclose

import atlas,audit_table,bounds,evaluate,extended,host,joint,ledger,parity,pieces,scope,shadow,verify

HERE=Path(__file__).resolve().parent


def compare(old,new):
    if isinstance(old,dict):
        assert old.keys()==new.keys()
        for k in old:
            compare(old[k],new[k])
    elif isinstance(old,list):
        for x,y in zip(old,new,strict=True):
            compare(x,y)
    elif isinstance(old,float):
        assert isclose(old,new,rel_tol=1e-12,abs_tol=1e-12)
    else:
        assert old==new


def check(name,value):
    compare(loads((HERE/(name+'.json')).read_bytes()),loads(dumps(value)))
    print(name,'matched',flush=True)


def run(deep,coefficients):
    if not __debug__:
        raise RuntimeError('Checks require assertions')
    check('pieces',pieces.report())
    check('verify',verify.run())
    check('parity',parity.run())
    if deep:
        check('evaluate',evaluate.run())
        check('atlas',atlas.calculate())
        check('extended',extended.run())
        check('bounds',bounds.run())
        check('host',bounds.run(host.improve))
        check('enlarged',bounds.run(host.improve,extended.profiles()))
        check('joint',joint.calculate())
        check('shadow',shadow.run())
    if coefficients:
        check('audit_table',audit_table.run())
    final=scope.run()
    check('scope',final)
    intervals=loads((HERE/'joint.json').read_bytes())['rows']
    for j,(p,record) in enumerate(zip(extended.profiles(),intervals,strict=True)):
        lo,hi=map(F,record[:2])
        assert 0<=lo<=hi
        if not p['unresolved']:
            assert lo==hi==sum(map(F,p['certain']))
    for k,row in final['panels'].items():
        lo,hi=map(F,row['interval'])
        assert hi<row['actual']
        print(k,row['fully_exact'],row['rows'],float(lo),float(hi))
    assert list(ledger.tsv())==(HERE/'rows.tsv').read_text(encoding='utf-8').splitlines()
    print('rows.tsv matched',len(intervals))
    for name in ('SHA256SUMS','INPUTS.sha256'):
        file=HERE/name
        if file.is_file():
            items=file.read_text(encoding='utf-8').splitlines()
            for line in items:
                digest,path=line.split('  ',1)
                assert sha256((HERE.parents[2]/path).read_bytes()).hexdigest()==digest,path
            print(name,len(items))


if __name__=='__main__':
    parser=ArgumentParser()
    parser.add_argument('--deep',action='store_true')
    parser.add_argument('--coefficients',action='store_true')
    args=parser.parse_args()
    run(args.deep,args.coefficients)
