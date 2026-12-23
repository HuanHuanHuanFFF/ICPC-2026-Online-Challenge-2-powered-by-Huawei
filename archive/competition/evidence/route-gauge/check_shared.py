"""Does any repeated adjacency difference have opposite signs across contexts?"""
from collections import Counter, defaultdict
from itertools import combinations
import csv
import sys

from check_panel import HERE, get_cases, route_sha, tsv, log_interval
from check_ordinal import read_path, reconstruct, true_order


class Comparisons:
    def __init__(self, name, g):
        self.name, self.g = name, g
        self.data = {}
        self.groups = defaultdict(set)

    def extend(self, paths):
        n = self.g.n+1
        ids = []
        for location, p in paths:
            h = route_sha(p)
            if h not in self.data:
                self.data[h] = location, read_path(self.g, p), {i*n+j for i, j in zip(p, p[1:])}
            ids.append(h)
        for a, b in combinations(dict.fromkeys(ids), 2):
            A, B = self.data[a][2], self.data[b][2]
            remove = tuple(sorted(A-B))
            add = tuple(sorted(B-A))
            assert remove and len(remove) == len(add)
            if remove > add:
                a, b, remove, add = b, a, add, remove
            self.groups[remove, add].add((a, b))

    def summarize(self, tag):
        stats = Counter(paths=len(self.data), changes=len(self.groups),
                        pairs=sum(map(len, self.groups.values())), repeated=0, contexts=0,
                        fee_changes=0, mixed_signs=0, mixed_ties=0)
        details = []
        for (remove, add), pairs in sorted(self.groups.items()):
            if len(pairs) < 2:
                continue
            stats["repeated"] += 1
            stats["contexts"] += len(pairs)
            values = [(self.data[a][1], self.data[b][1]) for a, b in sorted(pairs)]
            signs = [true_order(b, a) for a, b in values]
            assert len({(b[0]-a[0], b[2]-a[2]) for a, b in values}) == 1
            stats["fee_changes"] += int(len({b[1]-a[1] for a, b in values}) > 1)
            stats["mixed_signs"] += int(min(signs) == -1 and max(signs) == 1)
            stats["mixed_ties"] += int(0 in signs and len(set(signs)) > 1)
            if min(signs) == max(signs):
                continue
            fmt = lambda z: ",".join(f"{e//(self.g.n+1)}>{e%(self.g.n+1)}" for e in z)
            for s in [min(signs), max(signs)]:
                i = signs.index(s)
                a, b = values[i]
                x, y = sorted(pairs)[i]
                lo, hi = log_interval(b[0], a[0])
                lo, hi = lo-b[3]+a[3], hi-b[3]+a[3]
                details.append(dict(case=self.name, tag=tag, remove=fmt(remove), add=fmt(add),
                                    x_source=self.data[x][0], y_source=self.data[y][0],
                                    x_sha=x, y_sha=y, Hx=a[0], Cx=a[1], Rx=a[2],
                                    Hy=b[0], Cy=b[1], Ry=b[2], sign=s,
                                    midpoint=float((lo+hi)/2), exact_lo=str(lo), exact_hi=str(hi)))
        return stats, details


if __name__ == "__main__":
    assert __debug__
    keep = defaultdict(list)
    with (HERE / "certificates.tsv").open(encoding="utf-8") as f:
        for rec in csv.DictReader(f, delimiter="\t"):
            if rec["legal"] == "1":
                keep[rec["case"]].append(rec)
    summary, details = [], []
    lines = []
    for dataset in ("probes", "dev"):
        counted = defaultdict(Counter)
        for name, g, routes in get_cases(dataset):
            obs = Comparisons(name, g)
            obs.extend((k, v[0]) for k, v in routes.items())
            for tag in ("old", "augmented"):
                if tag == "augmented":
                    for row in keep[name]:
                        k, arm = row["k"], row["arm"]
                        i, j = (str(int(k)-1), k) if arm == "rec" else (k+":1", k+":"+arm)
                        paths, _ = reconstruct(g, (routes[i][0], routes[j][0]), row)
                        label = "/".join(row[c] for c in ("k", "arm", "mode", "host"))
                        obs.extend((label+"/"+str(t), p) for t, p in enumerate(paths))
                stats, hits = obs.summarize(tag)
                summary.append(dict(case=name, tag=tag, **stats))
                details.extend(hits)
                counted[tag].update(stats)
        for tag, counts in counted.items():
            lines.append(dataset+" "+tag+" "+" ".join(f"{k}={v}" for k, v in counts.items()))
    files = {"shared.txt": "\n".join(lines)+"\n", "shared.tsv": tsv(summary)}
    if details:
        files["opposites.tsv"] = tsv(details)
    print(files["shared.txt"], end="")
    for name, text in files.items():
        file = HERE / name
        if "--record" in sys.argv:
            with file.open("x", encoding="utf-8", newline="\n") as f:
                f.write(text)
        else:
            assert file.read_text(encoding="utf-8") == text
