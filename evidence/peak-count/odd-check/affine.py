"""Second necessary test, checked against exact truth tables, fixed to a=3, k<=6."""
from collections import defaultdict
import json

from tables import check, graphs, pair_requirements, proposals, evaluate, folded


def alternating(peaks, events):
    # A contrast forced to alternate on a 2x2 square of its neighbors cannot be affine.
    adj = defaultdict(list)
    for both, x, y, rhs in events:
        if both & peaks == both:
            adj[x].append((y, rhs))
            adj[y].append((x, rhs))
    for v in range(1, 5):
        first = (v, 0)
        if first not in adj:
            continue
        bound = {}
        todo = [(first, 0)]
        while todo:
            item, sign = todo.pop()
            if item in bound:
                assert bound[item] == sign
                continue
            bound[item] = sign
            todo.extend((other, sign ^ rhs) for other, rhs in adj[item])
        left = 1 << (v-1)
        right = 1 << (v+1)
        square = [bound.get((v, label)) for label in (0, left, right, left|right)]
        if square == [0, 1, 1, 0]:
            return v+1
    return None


def audit(k, links, selected):
    stage1 = check(k, links, selected)
    events = pair_requirements(k, links)
    passed = set()
    removed = {}
    for mask in stage1["peak_tables"]:
        v = alternating(int(mask, 16), events)
        if v is None:
            passed.add(int(mask, 16))
        else:
            removed[mask] = v
    generated = [evaluate(k, terms, target) for terms, target, kind in proposals(k, links, selected)]
    assert set(generated) == passed and len(generated) == len(passed)
    in_graph = folded(k, links)
    any_adjacent = folded(k, (1 << (k-1))-1)
    assert in_graph <= passed
    return dict(k=k, seams=stage1["seams"], initial=stage1["initial"],
                pair_consistent=stage1["necessary"], alternating_at=removed,
                attainable=len(passed), in_graph_pairs=len(passed & in_graph),
                unrestricted_neighbor_pairs=len(passed & any_adjacent),
                not_from_any_matching=[hex(x) for x in sorted(passed-any_adjacent)],
                peak_tables=[hex(x) for x in sorted(passed)])


if __name__ == "__main__":
    rows = [audit(*g) for g in graphs()]
    assert len(rows) == 18
    print(json.dumps(rows, indent=2))
