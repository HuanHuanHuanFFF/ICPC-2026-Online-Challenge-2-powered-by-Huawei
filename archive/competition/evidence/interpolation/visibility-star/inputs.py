"""Specified CF2291A instances. No solution inputs."""
from pathlib import Path
import argparse
import sys

sys.dont_write_bytecode = True
sys.path.insert(0,str(Path(__file__).resolve().parents[2]/"mosaic"))
from fixtures import stream

# X in milli-quality, signed leaf gain and risk in milli-units, B
CASES = {
    "lower-endpoints": (356038,537,753,500176655),
    "upper-endpoints": (356877,535,749,500233222),
    "lower-separation": (302357,-1204,-1995,502924874),
    "upper-separation": (396587,534,920,500294939),
    "lower-stability": (304221,-1208,-1992,505354799),
    "lower-ranked": (304479,-1206,-1987,505791668),
    "upper-stability": (384633,534,873,500270505),
    "upper-rounding": (384633,534,873,500270505),
    "upper-floor": (384633,534,873,500270505),
}


def instance(name):
    X,b,r,B = CASES[name]
    windows,edges,agents={},{},{}
    for i in range(1,501):
        lo=2*((i-1)//2)+1
        windows[i]=(lo,lo+1)
        agents[i]=[0,0,1,1]
    a,z = (497,498) if b>0 else (498,497)
    agents[a][1],agents[z][2]=50000,10000
    agents[1][2]={"upper-rounding":17,"upper-floor":2}.get(name,1)
    common=X-(300000 if b>0 else -249*b)
    for i in range(250):
        u,v=2*i+1,2*i+2
        if i==248:
            edges[a,z]=[100000,1000*int(b>0)]
            continue
        h=common if i==0 else 0
        if b>0:
            edges[u,v]=[h,0]
            edges[v,u]=[b+h,r]
        else:
            edges[u,v]=[-b+h,1000]
            edges[v,u]=[h,0]
    # The exceptional pair's two contacts carry its remaining 200 gain.
    # In the negative-leaf instance the risk belongs to the other pair.
    for i in range(249):
        for left in (0,1):
            for right in (0,1):
                arc=(2*i+2-left,2*i+3+right)
                special=(i==247 and right==(b<0)) or (i==248 and left==(b<0))
                g=100000*int(special)
                if b>0:
                    risk=1000*int(special)
                else:
                    leaf=right if i==248 else left
                    risk=(-r-1000)*(1-leaf)
                edges[arc]=[g,risk]
    return 500,B,agents,edges,windows


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("name",choices=CASES)
    parser.add_argument("file",type=Path)
    args=parser.parse_args()
    data=stream(instance(args.name))
    with args.file.open("xb") as out:
        out.write(data)
