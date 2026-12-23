"""Read-only checks of the archived calculations, all based on the given 130 menus."""

from hashlib import sha256
from json import loads,dumps
import gzip
import sys

from menu import HERE
import basis,shape,ranks,profiles,pivots,alternates,controls,verify,consecutive,matched
import representatives,weights,mixture,check_mixture


def check_json(name,data):
    path=HERE/name
    raw=path.read_bytes()
    if path.suffix=='.gz':
        raw=gzip.decompress(raw)
    assert loads(dumps(data))==loads(raw),name
    print('verified',name,flush=True)


def check_file(manifest):
    root=HERE.parents[2]
    names=[]
    for line in (HERE/manifest).read_text(encoding='utf-8-sig').splitlines():
        digest,name=line.split('  ',1)
        assert sha256((root/name).read_bytes()).hexdigest()==digest,name
        names.append(name)
    print('verified',manifest,len(names),flush=True)


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Require assertions')
    check_file('INPUTS.sha256')
    check_file('SHA256SUMS')
    check_json('verify.json',verify.run())
    if '--deep' in sys.argv:
        check_json('basis.json',basis.run())
        check_json('shape.json',shape.run())
        check_json('ranks.json',ranks.run())
        check_json('weights.json',weights.run())
        check_json('mixture.json',mixture.run())
        check_json('check-mixture.json',check_mixture.run())
        for f,short,name in [(profiles.report,'profile-summary','profiles'),
                             (pivots.run,'pivot-summary','pivots'),
                             (alternates.run,'alternates','alternates'),
                             (consecutive.run,'consecutive','consecutive'),
                             (matched.run,'matched','matched'),
                             (controls.report,'control-summary','controls'),
                             (representatives.run,'representatives','representatives')]:
            summary,raw=f()
            check_json(short+'.json',summary)
            check_json(name+'.json.gz',raw)
