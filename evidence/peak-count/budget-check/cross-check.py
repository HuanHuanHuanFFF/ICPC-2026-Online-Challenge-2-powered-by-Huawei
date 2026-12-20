"""Direct finite checking of the chosen small faces and every legal-neighbor claim."""
from itertools import product
from math import comb
import json


def compatible(n, r, s, d):
    # Number of one-bits among the d positions where the two orientations differ.
    x = r+d-s
    return x % 2 == 0 and 0 <= x//2 <= d and 0 <= r-x//2 <= n-d


def middle():
    cases = 0
    for n in range(1, 251):
        for r in {n//2, (n+1)//2}:
            for s in {n//2, (n+1)//2}:
                for d in range(n+1):
                    assert compatible(n, r, s, d) == ((r+s+d) % 2 == 0)
                    if 0 < d < n and not compatible(n, r, s, d):
                        assert compatible(n-2, r-1, s-1, d-1)
                    cases += 1
    return cases


def diag4():
    # A1,A2, y,z, B1,B2. The four proposed slices are entered directly.
    # 10 uses the globally complementary representative, which has the same rank-2 layer.
    offsets = {"00": "0110", "01": "0100", "10": "1110", "11": "0000"}
    tests = []
    for z in (0, 1):
        pair = []
        for y in (0, 1):
            word = f"00{y}{z}"
            cost = f"{y}{z}"
            assert sum(x != s for x, s in zip(word, offsets[cost])) == 2
            pair.append(dict(exterior=cost, interior=word))
        assert offsets[f"0{z}"][2] == offsets[f"1{z}"][2]
        tests.append(pair)
    assert offsets["00"][2] != offsets["01"][2]
    return tests


def triple_faces():
    records = []
    for op in ("OR", "XOR"):
        for u, v in product(range(2), repeat=2):
            # t=2. A,B,C plus two far bits, first far bit is observed, last fixed at one.
            a, b, c = 0, int(u+v > 0) if op == "OR" else 0, 0
            vals = []
            for y, z in ((0, 0), (1, 0), (0, 1), (1, 1)):
                f = y | z if op == "OR" else y ^ z
                h = (a ^ u*y)+(b ^ f)+(c ^ v*z)
                r = 2+(y ^ z ^ (u*y) ^ f ^ (v*z))
                vals.append(r-h-1)
            # Check all choices too, including the exceptional XOR pattern.
            possible = []
            for a, b, c, last in product(range(2), repeat=4):
                signs = []
                for y, z in ((0, 0), (1, 0), (0, 1), (1, 1)):
                    f = y | z if op == "OR" else y ^ z
                    h = (a ^ u*y)+(b ^ f)+(c ^ v*z)
                    r = 2+(y ^ z ^ (u*y) ^ f ^ (v*z))
                    signs.append(r-h-last)
                if signs in ([0, 1, 1, 0], [1, 0, 0, 1]):
                    possible.append([a, b, c, last, signs])
            if op == "OR":
                assert vals in ([0, 1, 1, 0], [1, 0, 0, 1])
            assert bool(possible) != (op == "XOR" and u == v == 1)
            records.append(dict(op=op, u=u, v=v, witnesses=possible))
    return records


def xor_cases(alpha):
    requested = {
        0: [("0000000", "0100000"), ("1000000", "1100000"), ("0010100", "0011100"), ("1010000", "1110000")],
        1: [("0000000", "0100000"), ("1100100", "1101100"), ("0010000", "0110000"), ("1010000", "1110000")],
    }[alpha]
    peaks = set()
    for w in product((0, 1), repeat=7):
        a, y, b, z, c, d, e = w
        if (a ^ (1-y))+(b ^ y ^ z)+(c ^ (1-z))+d+e == 2+(alpha ^ y ^ z):
            peaks.add("".join(map(str, w)))
    assert len(peaks) == 4*comb(5, 2)

    def preference(x, i):
        on = x[:i]+"1"+x[i+1:]
        off = x[:i]+"0"+x[i+1:]
        assert (on in peaks) != (off in peaks)
        def feasible_witness(v):
            return min(p for p in peaks if all(a <= b for a, b in zip(v, p)))
        return dict(off=off, on=on, off_under=feasible_witness(off), on_under=feasible_witness(on),
                    prefer=int(on in peaks))

    table, signs = [], []
    for left, right in requested:
        row = dict(AB=left[0]+left[2], left=left, right=right)
        row["D"] = d = [preference(x, 5) for x in (left, right)]
        assert d[0]["prefer"] != d[1]["prefer"]
        if left[1] != right[1]:
            assert left[1] == "0" and left[:1]+left[2:] == right[:1]+right[2:]
            sign = 1-d[0]["prefer"]
        else:
            assert left[:3]+left[4:] == right[:3]+right[4:]
            row["y"] = y = [preference(x, 1) for x in (left, right)]
            assert y[0]["prefer"] != y[1]["prefer"]
            sign = d[0]["prefer"] ^ y[0]["prefer"]
        row["opposite"] = sign
        signs.append(sign)
        table.append(row)
    assert signs == ([1, 0, 0, 1] if alpha == 0 else [0, 1, 1, 0])
    return table


if __name__ == "__main__":
    print(json.dumps(dict(middle_cases=middle(), four=diag4(), triples=triple_faces(),
                          xor=[xor_cases(alpha) for alpha in (0, 1)]), indent=2))
