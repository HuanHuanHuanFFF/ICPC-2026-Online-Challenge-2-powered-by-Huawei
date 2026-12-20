"""Read-only transport check with the three D/L pairs marked in +++0."""
from collections import Counter
from itertools import product
import json
from math import prod
from pathlib import Path


def level(row):
    return sum((0, 1, 1, 2)[int(c)] for c in row[:3]) + int(row[3])


if __name__ == "__main__":
    words = ["".join(t) for t in product("0123", "0123", "0123", "012")]
    weight = {w: prod(3 if c in "01" else 1 for c in w[:3]) * (2, 4, 2)[int(w[3])]
              for w in words}
    assert len(words) == 192 and sum(weight.values()) == 4096
    assert sum(weight[w] for w in words if level(w) == 3) == 1172
    marked = set()
    for i in range(3):
        a = "".join("2" if j == i else "1" for j in range(3))+"0"
        b = "".join("3" if j == i else "0" for j in range(3))+"1"
        assert weight[a] == 18 and weight[b] == 36
        assert level(a) == level(b) == 3
        marked.update((a, b))
    assert len(marked) == 6
    data = json.loads(Path(__file__).with_name("minimum.json").read_text(encoding="ascii"))
    assert len(data) == 2
    for start, rows in zip((2, 4), data):
        keys = Counter()
        for a, b, q in rows:
            assert type(q) is int and q > 0
            assert level(a) == start and level(b) == 3
            diff = [(i, {x, y}) for i, (x, y) in enumerate(zip(a, b)) if x != y]
            assert len(diff) == 1
            i, changed = diff[0]
            assert changed in ([set("01"), set("02"), set("13")] if i < 3
                               else [set("01"), set("12")])
            keys[a] += q
            keys[b] += q
        assert all(keys[w]+18*(w in marked) <= weight[w] for w in words)
        assert all(keys[w] == weight[w] for w in words if level(w) == start)
        print("starting level", start, "entries", len(rows), "total", sum(keys.values())//2)
    print("+++0 upper", 1172 - 18, "all types upper", 1160)
