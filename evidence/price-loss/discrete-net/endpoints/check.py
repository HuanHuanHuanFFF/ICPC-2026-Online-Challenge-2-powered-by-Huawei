"""Pure replay. Use python -B check.py in this directory."""
from hashlib import sha256
from math import gcd
from pathlib import Path
from fractions import Fraction as F
import json


ROOT=Path(__file__).resolve().parent
DEPS={
    '../outer.py':'c24c7bcb88b567f564cbe5a85835fcd5e7820f827dbccdaa97462a68a6d59a5d',
    '../region.py':'4b9fb1f08434675404eeb2d71d79a4f102e1efda92b7f5b0400bb15b326c48aa',
    '../net.py':'9adda7b05c2e7fe3442f8bf86cb159fb4796431e85fd65af3cbb8ad7e36726a2',
    '../grid.py':'1955c033bc40d991a9ca77c31afe28fdd27fd4d40d196326fd14e4e27ce3a920',
    '../../bounds.py':'56e6f21202b25887b1486bbe949a90904150c6e60eabb28a3e1de302f22c4b6b',
}


def imports_checked():
    for path,digest in DEPS.items():
        assert sha256((ROOT/path).read_bytes()).hexdigest()==digest,path


def delete_one(data):
    # Compare the three specified rows with exact integer linear objectives.
    from prices import PIN,RA,RB,NATIVE
    vectors=[tuple(map(int,line.split())) for line in data.splitlines()]
    assert len(set(vectors))==113
    assert all(min(v)>0 and gcd(*v)==1 for v in vectors)
    result=[]
    for i,(m,l,W,N,A) in enumerate([RA,RB]):
        L,H,M,B=NATIVE[i]
        gaps=[]
        for h,c,r in vectors:
            left=c*(M-L)*N*500000+r*m*N*B-h*A*B*500000
            right=h*(W-A)*B*500000-c*(H-M)*N*500000-r*(499000-m)*N*B
            if (h,c,r)==PIN[i]:
                assert left==right==0
            else:
                assert max(left,right)>0
                gaps.append(F(max(left,right),h*N*B*500000))
        assert len(gaps)==112
        result.append(dict(removed=PIN[i],least_remaining_gap=str(min(gaps))))
    return result


def compute():
    imports_checked()
    import prices,angles,ranks
    pins=prices.shared()
    tables,sizes=zip(*(angles.budget_rows(i) for i in range(2)),strict=True)
    report=dict(forced=pins,fees=sizes)
    files={}
    residual=None
    for tag,small in [('three',False),('height',True)]:
        ordinary,pairs=prices.rays(small)
        data=prices.listing(ordinary,pairs)
        files[tag+'.txt']=data
        facts=prices.basic(ordinary,pairs,small)
        facts['sha256']=sha256(data).hexdigest()
        facts['deletions']=delete_one(data)
        facts['pressure']=angles.angular(pairs)
        current=[angles.scan(pairs,i,tables[i]) for i in range(2)]
        if residual is None:
            residual=current
        assert current==residual
        report[tag]=facts
    report['budget_clipping']=residual
    source=ranks.verify(residual[1]['remaining'])
    profiles=source.pop('cases')
    report['prefix_hull']=source
    for name,values in [('proof',report),('profiles',profiles)]:
        files[name+'.json']=(json.dumps(values,indent=2)+'\n').encode('ascii')
    return files


def main():
    if not __debug__:
        raise RuntimeError('Enable assertions')
    files={x.name for x in ROOT.iterdir() if x.is_file() and x.name!='SHA256SUMS'}
    for row in (ROOT/'SHA256SUMS').read_text(encoding='ascii').splitlines():
        digest,name=row.split('  ',1)
        assert name in files and sha256((ROOT/name).read_bytes()).hexdigest()==digest,name
        files.remove(name)
    assert not files
    for name,data in compute().items():
        assert data==(ROOT/name).read_bytes(),name
        print(name,sha256(data).hexdigest())


if __name__=='__main__':
    main()
