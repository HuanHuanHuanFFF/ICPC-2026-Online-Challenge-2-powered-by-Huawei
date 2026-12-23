"""Two explicit menus, with the older seven-row experiment retained for comparison."""
from hashlib import sha256
from pathlib import Path
import gzip
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/"rigidity"))
from attain import B,HOT,emit

LOW=1498912
TARGETS={"L":(LOW,0),"H":(49900000,499000),"U":(14504923,499000),
         "M":(18130457,171466),"L2":(LOW,0),"P":(30205413,295955),"Z":(8890699,76207),
         "A":(40407082,401131),"T":(16814025,157894)}


def cold(step,assigned=()):
    special=dict(assigned)
    natural=[1+(i*step)%486 for i in range(486)]
    source=iter(i for i in natural if i not in special.values())
    return [special[j] if j in special else next(source) for j in range(1,487)]


def order(y,labels,counts):
    hot=[486+i for i in labels]
    pos={486+j-w:v for j,(v,w) in enumerate(zip(hot,counts,strict=True),1)}
    rest=iter(y)
    return [pos[i] if i in pos else next(rest) for i in range(1,501)]


def words():
    low=list(range(1,501))
    hot=list(range(1,15))
    high=order(cold(5),HOT,[486]*14)
    side=order(list(range(486,0,-1)),[1,5,4,2,*range(14,5,-1),3],[0]*14)
    other=low.copy()
    other[487:489]=[489,488]
    M=order(cold(7,[(1,1),(3,2),(5,3),(8,16)]),
            hot,[480,311,*range(135,125,-1),124,123])
    P=order(cold(11,[(280,2),(281,3),(282,16),(283,1)]),
            [*range(3,11),2,11,1,12,13,14],[*range(380,364,-2),365,260,207,100,70,47])
    Z=order(cold(13,[(1,1),(3,2),(5,3),(474,16)]),
            [*range(2,14),1,14],[465,*range(55,44,-1),13,1])
    A=order(cold(17,[(94,1),(95,2),(96,3),(97,16)]),
            [1,3,4,2,*range(5,15)],[405,403,401,393,*([389]*6),388,387,386,383])
    T=order(cold(19,[(364,2),(365,3),(366,16),(367,1)]),
            [2,3,4,5,1,*range(6,15)],[465,304,303,302,123,*range(77,69,-1),68])
    return {"L":low,"H":high,"U":side,"M":M,"L2":other,"P":P,"Z":Z,"A":A,"T":T}


def build(initial=False):
    routes=words()
    if initial:
        routes.pop("A")
        routes.pop("T")
        routes["U"]=order(cold(17),list(range(1,15)),[0]*14)
    assert all(sorted(row)==routes["L"] for row in routes.values())
    arcs={name:set(zip(row,row[1:])) for name,row in routes.items()}
    colours={edge:(100000,1000) for edge in arcs["H"]}
    if not initial:
        assert not ((arcs["L"]|arcs["L2"]) & (arcs["H"]|arcs["U"]))
    for name in ("U","L","M","P","Z","A","T"):
        if name not in routes:
            continue
        area={name,"L2"} if name=="L" else {name}
        grouped=set.intersection(*(arcs[z] for z in area))
        if name!="U" or initial:
            for k in arcs.keys()-area:
                grouped-=arcs[k]
        grouped-=colours.keys()
        g,r=(LOW+12000000,480000) if initial and name=="U" else TARGETS[name]
        for edge in arcs[name]&colours.keys():
            a,b=colours[edge]
            g-=a
            r-=b
        size=len(grouped)
        assert size>0 and 0<=g<=100000*size and 0<=r<=1000*size,(name,size)
        for j,edge in enumerate(sorted(grouped)):
            assert edge not in colours
            colours[edge]=(g//size+int(j<g%size),r//size+int(j<r%size))
    rows=[f"500 1 {B}"]
    for i in routes["L"]:
        q=12188+int(i<=284)
        output=50000*int(i>486)-87*int(i==487)-2*int(i==488)
        price=(10000 if i<=487 else 1)-int(i in (1,2,3,16,487))
        rows.append(f"{emit(q)} {output} {price} 1")
    for t in (0,1):
        for i in routes["L"]:
            rows.append(" ".join(emit(colours.get((i,j),(0,0))[t]) for j in routes["L"]))
    rows+=["0"]+["1 500"]*500
    return ("\n".join(rows)+"\n").encode("ascii"),routes


if __name__=="__main__":
    raw,rows=build()
    path=HERE/"nine.in.gz"
    if path.exists():
        assert gzip.decompress(path.read_bytes())==raw
    else:
        with path.open("xb") as out:
            out.write(gzip.compress(raw,mtime=0))
    print(sha256(raw).hexdigest())

