"""Check complete warm/output permutations and decompose the recorded score.exe deltas."""
import csv
import math
import sys
from pathlib import Path

base = Path("build/cf2291")
folder = base / "blankE13" / sys.argv[1]

def permutation(path):
    p = [int(x)-1 for x in path.read_text().split()]
    assert sorted(p) == list(range(n))
    return p

def exact(p):
    pos = {v:i+1 for i,v in enumerate(p)}
    for v in p:
        assert windows[v][0]<=pos[v]<=windows[v][1]
    for x,y in dag:
        assert pos[x-1]<pos[y-1]
    # Independent cost formula: suffix of prices, not prefix of volumes.
    price = 0
    cost = 0
    for i in reversed(p):
        _,o,t,q = jobs[i]
        cost += l0*t+o*(q+price)
        price += t
    assert cost<=budget
    arcs=set(zip(p,p[1:]))
    gain = math.fsum(s[x][y] for x,y in arcs)
    risk = math.fsum(r[x][y] for x,y in arcs)
    score = 100*(qual+gain)/(qual+100*(n-1))*math.exp(-cost/budget-.002*risk)
    return cost,gain,risk,score,arcs,pos

with (folder / "audit.csv").open("w",newline="") as out:
    writer=csv.writer(out)
    writer.writerow("case stage new_real_arcs moved maximum_shift sum_shift cost_delta gain_delta risk_delta dlog_quality dlog_risk dlog_cost points_delta".split())
    deltas={}
    focused={}
    for item in csv.DictReader((folder/"scores.csv").open()):
        graph=item["case"]
        stage=item["stage"]
        fields=(base/f"bench0-{graph}.in").read_text().splitlines()
        n,l0,budget=map(int,fields[0].split())
        jobs=[]
        for line in fields[1:1+n]:
            q,o,t,v=line.split()
            jobs.append((float(q),int(o),int(t),int(v)))
        qual=math.fsum(row[0] for row in jobs)
        s=[list(map(float,x.split())) for x in fields[n+1:2*n+1]]
        r=[list(map(float,x.split())) for x in fields[2*n+1:3*n+1]]
        dag=[list(map(int,x.split())) for x in fields[3*n+2:-n]]
        assert len(dag)==int(fields[3*n+1])
        windows=[list(map(int,x.split())) for x in fields[-n:]]
        name=f"bench0-{graph}.0.{stage}.out"
        a=permutation(base/"core13/scope9"/name)
        b=permutation(folder/name)
        c1,g1,e1,v1,h1,z1=exact(a)
        c2,g2,e2,v2,h2,z2=exact(b)
        assert abs(float(item["initial"])-v1)<2e-9
        assert abs(float(item["final"])-v2)<2e-9
        assert v2>=v1-2e-9
        shifts=[abs(z1[x]-z2[x]) for x in a]
        writer.writerow([graph,stage,len(h2-h1),sum(x!=0 for x in shifts),max(shifts),sum(shifts),
                         c2-c1,round(g2-g1,3),round(e2-e1,3),math.log((qual+g2)/(qual+g1)),
                         -.002*(e2-e1),(c1-c2)/budget,f"{v2-v1:.10f}"])
        deltas[stage]=deltas.get(stage,0)+v2-v1
        if graph in {"wide","cost","mix","risk"}:
            focused[stage]=focused.get(stage,0)+v2-v1
    print("all",deltas,"focus",focused)
