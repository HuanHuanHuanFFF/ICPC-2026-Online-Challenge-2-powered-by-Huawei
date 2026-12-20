"""A four-pair zero-cost-origin exception. Exact exhaustive certificate."""
from itertools import permutations
from hashlib import sha256
from pathlib import Path
import argparse
import gzip
import json

from verify import Readback, strict, show, certify, weaker, stronger, text

HOME = Path(__file__).resolve().parent


def build(t):
    lengths = [1, 1, 11, 1, 11, 2, 1, 16]
    pairs = [(0, 5), (1, 2), (3, 4), (6, 7)]
    win = {i: edge for edge in pairs for i in edge}
    old_fee = 800+sum((8-i)*v for i, v in enumerate(lengths))
    rows = [f"8 100 {old_fee+20}"]
    rows.extend(f"{i+1} {v} 1 1" for i, v in enumerate(lengths))
    G = [[0]*8 for _ in range(8)]
    R = [["0"]*8 for _ in range(8)]
    for i in range(7):
        for a, x in enumerate((i, sum(win[i])-i)):
            for b, y in enumerate((i+1, sum(win[i+1])-i-1)):
                if win[i] == win[i+1] and a != b:
                    continue
                g = 60
                if i == 0:
                    g = 80-t*int(a == b == 0)
                elif i == 2:
                    g = 80-t*int(a == b == 1)
                elif i == 4:
                    g = 20+t*int(a == 1 and not b)
                elif i == 5:
                    g = ((60, 20+t), (0, 30))[a][b]
                elif i == 6 and a:
                    g = 100
                assert 0 <= g <= 100
                G[x][y] = g
                R[x][y] = "0.65" if a != b else ("0.15" if a else "0.25")
    for mat in G, R:
        rows.extend(" ".join(map(str, row)) for row in mat)
    rows.append("0")
    rows.extend(f"{win[i][0]+1} {win[i][1]+1}" for i in range(8))
    return ("\n".join(rows)+"\n").encode("ascii")


def read(blob, t):
    # Decode integer/centi input directly. Enumerate all 8! physical words,
    # irrespective of their intended pair labels.
    it = iter(blob.decode("ascii").split())
    n, l0, B = (int(next(it)) for _ in range(3))
    assert n == 8 and 1 <= l0 <= 200000 and B == 974
    jobs = [tuple(int(next(it)) for _ in range(4)) for _ in range(n)]
    assert all(0 < q <= 100 and 0 < o <= 50000 and p == r == 1 for q, o, p, r in jobs)
    G = [[int(next(it)) for _ in range(n)] for _ in range(n)]
    vals = {"0": 0, "0.65": 650, "0.15": 150, "0.25": 250}
    R = [[vals[next(it)] for _ in range(n)] for _ in range(n)]
    assert all(G[i][i] == R[i][i] == 0 for i in range(n))
    assert all(0 <= x <= 100 for row in G for x in row)
    assert int(next(it)) == 0
    win = [(int(next(it))-1, int(next(it))-1) for _ in range(n)]
    assert next(it, None) is None and all(0 <= i <= j < n for i, j in win)
    graph = Readback.__new__(Readback)
    graph.Q = sum(q*1000 for q, *_ in jobs)
    graph.U = graph.Q+700000
    graph.B = B
    words, led, paid = {}, {}, {}
    for word in permutations(range(n)):
        if not all(win[a][0] <= i <= win[a][1] for i, a in enumerate(word)):
            continue
        mask = sum(int(word[left] != left) << i for i, (left, _) in enumerate(sorted(set(win))))
        assert mask not in words
        words[mask] = word
        a, b, c, d = (mask >> j & 1 for j in range(4))
        context, fee = l0, 0
        for x in word:
            _, o, pin, pout = jobs[x]
            fee += pin*context+pout*o
            context += o
        gain = sum(G[x][y] for x, y in zip(word, word[1:]))
        risk = sum(R[x][y] for x, y in zip(word, word[1:]))
        assert fee == 954+5*a+10*b+10*c+15*d
        assert gain == 420-60*a+70*a*d-t*(1-a-b-c-d+a*b+a*c+a*d+b*c)
        if fee <= B:
            led[mask] = fee, gain*1000, risk
            paid[mask] = graph.points(led[mask])
    assert len(words) == 16 and set(paid) == {0, 1, 2, 4, 8, 3, 5, 6, 9}
    certify(paid.values())
    assert strict(paid[9], paid[6])
    paths = [[6, 2, 0, 8, 9], [6, 2, 3, 1, 9], [6, 4, 5, 1, 9]]
    for path in paths:
        assert all((a ^ b).bit_count() == 1 for a, b in zip(path, path[1:]))
        assert len({a ^ b for a, b in zip(path, path[1:])}) == 4
    floors = [weaker(paid[i] for i in path) for path in paths]
    # Every route either uses the origin or must reach the 'a' singleton
    # through ab or ac. The displayed witnesses meet both upper bounds.
    cap = weaker([paid[6], paid[1], stronger([paid[3], paid[5]])])
    assert stronger(floors[1:]) == cap
    assert floors[0] == weaker([paid[0], paid[6]])
    best = stronger(floors)
    if t == 0:
        assert best == paid[6]
    if t == 40:
        assert strict(paid[6], best) and strict(best, cap)
    if t == 80:
        assert best == cap and strict(cap, paid[0])
    row = dict(t=t, sha256=sha256(blob).hexdigest(), optimum=show(best), bypass=show(cap),
               routes=[dict(words=[text(i) for i in p], low=show(f)) for p, f in zip(paths, floors)],
               records={text(i): dict(order=[x+1 for x in words[i]], C=led[i][0],
                                      G=led[i][1]//1000, R_milli=led[i][2], raw=show(paid[i]))
                        for i in sorted(led)})
    return G, words, led, row


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    folder = HOME/"exception"
    if args.create:
        folder.mkdir(exist_ok=True)
    out = []
    for t in (0, 40, 80):
        data = build(t)
        file = folder/f"four-{t}.in.gz"
        if args.create and not file.exists():
            with file.open("xb") as stream:
                stream.write(gzip.compress(data, mtime=0))
        raw = gzip.decompress(file.read_bytes())
        assert raw == data
        G, words, led, row = read(raw, t)
        if not t:
            original, known = G, led
        else:
            assert {i for i in known if known[i] != led[i]} == {0}
            changes = {(i, j) for i in range(8) for j in range(8) if original[i][j] != G[i][j]}
            assert len(changes) == 4
            used = {(a, b) for i, seq in words.items() if i in led and i for a, b in zip(seq, seq[1:])}
            assert changes <= used
            row["changed_seen_edges"] = [[i+1, j+1] for i, j in sorted(changes)]
        out.append(row)
        print(t, row["optimum"], row["bypass"])
    content = (json.dumps(out, indent=2)+"\n").encode()
    file = folder/"summary.json"
    if args.create and not file.exists():
        with file.open("xb") as stream:
            stream.write(content)
    assert content == file.read_bytes()
    print(sha256(content).hexdigest())


if __name__ == "__main__":
    main()
