from itertools import product, combinations
from pathlib import Path
from hashlib import sha256
import argparse
import json


def test():
    retained=(7,8,10,11)
    omitted=(2,3)
    assert min(retained)>=sum(omitted)
    assert retained[1]-retained[0]==retained[3]-retained[2]==1<sum(omitted)
    simultaneous=(8,-7,11,-10,-2)
    assert sum(simultaneous)==0
    assert all(sum(row)!=0 for k in range(1,5) for row in combinations(simultaneous,k))
    count=0
    for pairing in [()]+list(combinations(range(4),2)):
        groups=[(i,) for i in range(4) if i not in pairing]+([pairing] if pairing else [])
        for state in product((-1,0,1),repeat=4):
            values=[sum(state[i]*retained[i] for i in g) for g in groups]
            if min(values)<0<max(values):
                continue
            for a,b in product((-1,0,1),repeat=2):
                delta=a*omitted[0]+b*omitted[1]
                reassigned=[[v+delta if i==j else v for i,v in enumerate(values)] for j in range(len(groups))]
                assert any(min(row)>=0 or max(row)<=0 for row in reassigned)
                count+=1
    return dict(retained=retained,removed=omitted,checked=count)


if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("--create",action="store_true")
    args=parser.parse_args()
    data=(json.dumps(test(),indent=2)+"\n").encode()
    file=Path(__file__).with_name("check.json")
    if args.create and not file.exists():
        with file.open("xb") as f:f.write(data)
    assert file.read_bytes()==data
    print(test(),sha256(data).hexdigest())
