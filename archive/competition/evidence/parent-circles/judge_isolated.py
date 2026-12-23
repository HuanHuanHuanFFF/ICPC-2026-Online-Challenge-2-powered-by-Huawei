"""Run the repository's existing independent judge against the two frozen synthetic inputs."""
from pathlib import Path
from tempfile import TemporaryDirectory
from hashlib import sha256
import gzip
import json
import sys

ROOT = Path(__file__).resolve().parent
OTHER = ROOT.parent / "structural-discovery" / "scripts"
JUDGE = "90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3"
assert sha256((OTHER/"judge.py").read_bytes()).hexdigest() == JUDGE
sys.path.insert(0, str(OTHER))
from judge import Instance


def sample(n, stem, work):
    d = json.loads((ROOT/(stem+".json")).read_text(encoding="utf-8"))["largest"]
    path = work / "example.in"
    path.write_bytes(gzip.decompress((ROOT/f"isolated-{n}.in.gz").read_bytes()))
    assert sha256(path.read_bytes()).hexdigest() == d["sha256_unpacked"]
    instance = Instance(path)
    old, new = d["old"], d["new"]
    assert len(old) == len(new) == n == instance.n and 1 <= n <= 500
    assert all(0 <= q <= 100000 and 0 <= o <= 50000 and 1 <= p <= 10000 and 1 <= r <= 10000
               for q,o,p,r in instance.items)
    assert 1 <= instance.B <= 10**15 and instance.L == 1
    assert not instance.edges and instance.windows == [(1,n)]*n
    assert not any(instance.S) and not any(instance.R)
    def measure(word):
        return instance.judge(" ".join(map(str,word)).encode("ascii"))
    a,b = measure(old), measure(new)
    assert a["valid"] and b["valid"] and b["score"] > a["score"]
    assert a["cost"] == instance.B > b["cost"]
    p = dict(zip([0]+old,old+[0]))
    q = dict(zip([0]+new,new+[0]))
    inv = {y:x for x,y in p.items()}
    rel = {x:inv[q[x]] for x in p}
    pairs = sorted((x,y) for x,y in rel.items() if x<y)
    assert all(rel[y] == x for x,y in rel.items())
    assert pairs == [(x,x+len(pairs)) for x in range(len(pairs))]
    seen = []
    for t in range(2,len(pairs),2):
        # Prefixes and centered gaps use only the two raw endpoint successor tables.
        for pick in (pairs[:t],pairs[:t//2]+pairs[-t//2:]):
            changes = {i for pair in pick for i in pair}
            x, mixed = 0, []
            for _ in range(n+1):
                x = (q if x in changes else p)[x]
                if not x:
                    break
                mixed.append(x)
            mark = measure(mixed)
            assert not mark["valid"] and mark["reason"] == "budget"
            seen.append(mark["cost"] - instance.B)
    return {"n":n,"raw_sha":d["sha256_unpacked"],"old":a,"new":b,"pairs":len(pairs),
            "selected_interior_budget_rejections":len(seen),"selected_overages":seen}


def run():
    with TemporaryDirectory(dir=ROOT, prefix="judge-") as folder:
        return {"judge":JUDGE, "fixtures":[sample(n,stem,Path(folder)) for n,stem in
                       [(255,"verify_isolated"),(500,"verify_capacity")]]}


if __name__ == "__main__":
    print(json.dumps(run(),indent=2))
