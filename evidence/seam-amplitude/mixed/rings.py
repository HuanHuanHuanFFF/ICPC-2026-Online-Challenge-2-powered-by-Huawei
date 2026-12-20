"""The 83-ring pressure panels, generated from the specified integer signs."""
from hashlib import sha256
from pathlib import Path
import argparse
import gzip

HERE = Path(__file__).resolve().parent
FOLDER = HERE/"rings"
COUNT = 83
LIMIT = 23999


def emit_tick(t):
    assert 0 <= t <= 100000
    return str(t//1000) if not t % 1000 else f"{t//1000}.{t%1000:03d}"


def native(theta):
    assert len(theta) == COUNT and max(map(abs, theta)) <= LIMIT
    tags = []
    for j in range(COUNT):
        tags.extend((3*j, 3*j+1, 3*j+1, 3*j+2, 3*j+2))
    tags.append(3*COUNT)
    tags.extend(3*j for j in reversed(range(COUNT+1)))
    assert len(tags) == 500
    win = [[i for i, v in enumerate(tags) if v == label] for label in tags]
    lines = ["500 100 1000000000"]
    for i, x in enumerate(tags):
        extra = int(x % 3 == 0 and i == win[i][1])
        lines.append(f"1 {1+extra} 1 1")
    G = [["0"]*500 for _ in range(500)]
    R = [["0"]*500 for _ in range(500)]
    seen = set()
    for i, (u, v) in enumerate(zip(tags, tags[1:])):
        for x in (0, 1):
            for y in (0, 1):
                if u == v and x != y:
                    continue
                a, b = (sum(win[i])-i if x else i), (sum(win[i+1])-i-1 if y else i+1)
                assert (a, b) not in seen
                seen.add((a, b))
                g, r = 50000, 100
                if u == v:
                    if u == 3*COUNT:
                        r += x
                elif u % 3 == 1:  # Private p to q.
                    t = theta[u//3]
                    g = ((2000, 2000), (2000, 75999+t))[x][y]
                elif u % 3 == 2:  # q to right connector.
                    t = theta[u//3]
                    g = ((75000, 75000), (1000, 71000-t))[x][y]
                elif v == u+1:  # Left connector to p.
                    t = theta[u//3]
                    g = ((50000, 50000), (30000, 26000-t))[x][y]
                    r += x
                else:  # Right connector back to left.
                    assert v == u-3
                    t = theta[v//3]
                    g = ((40000, 40000), (20000, 36000+t))[x][y]
                G[a][b] = emit_tick(g)
                R[a][b] = emit_tick(r)
    for mat in G, R:
        lines.extend(" ".join(row) for row in mat)
    lines.append("0")
    lines.extend(f"{a+1} {b+1}" for a, b in win)
    return ("\n".join(lines)+"\n").encode("ascii")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    if args.create:
        FOLDER.mkdir(exist_ok=True)
    for name, t in (("zero", [0]*COUNT), ("left", [1]+[-LIMIT]*(COUNT-1)),
                    ("middle", [-LIMIT]*41+[1]+[-LIMIT]*41),
                    ("right", [-LIMIT]*(COUNT-1)+[1]), ("max", [LIMIT]*COUNT)):
        blob = native(t)
        path = FOLDER/f"{name}.in.gz"
        if args.create and not path.exists():
            with path.open("xb") as f:
                f.write(gzip.compress(blob, mtime=0))
        assert gzip.decompress(path.read_bytes()) == blob
        print(name, sha256(blob).hexdigest())


if __name__ == "__main__":
    main()
