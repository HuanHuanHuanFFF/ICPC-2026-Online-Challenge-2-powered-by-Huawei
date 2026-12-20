"""Stress the specified scheduling rules on small symbolic carrier trees.

All masses are multiplied by 50. Sparse chains stand for abstract streams, not
legal-size CF inputs. Simultaneous matching is exact integer arithmetic.
"""
import argparse
from collections import defaultdict
from fractions import Fraction as F
from hashlib import sha256
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent


def cap(scale, priority):
    assert scale >= priority > 0
    return 100 + 60*((scale-1)//priority).bit_length()


class Carrier:
    def __init__(self, mass, tag="", a=None, b=None, n=None, w=None):
        self.p = int(50*mass)
        assert self.p > 0 and self.p == 50*mass and self.p % 50 == 0
        self.x = 0
        self.tag = tag
        self.a, self.b, self.n, self.w = a, b, n, w
        self.call = False
        if n is not None:
            assert tag and a and b
            assert 30*self.p <= 100*a.p <= 35*self.p
            assert 80*self.p <= 100*b.p <= 85*self.p
            self.z = a.p+b.p-self.p
            assert n.p == self.z+(w.p if w else 0)
            assert n.p <= 43000*self.p
        elif a is not None:
            assert b and a.p+b.p == self.p
            assert 4*self.p <= 10*a.p <= 6*self.p

    def path(self):
        node = self
        track = []
        while node is not None and node.x < node.p:
            track.append(node)
            if node.a is None:
                break
            assert node.a.x+node.b.x == node.x+(node.z if node.call else 0)
            if node.a.x < node.a.p:
                assert node.b.x == 0
                node = node.a
            else:
                node = node.b
        return track


def pair(left, right):
    return Carrier((left.p+right.p)//50, a=left, b=right)


def conflict(q, tag, a=None, b=None, w=None, n=None):
    assert q % 100 == 0
    a = a or Carrier(q*30//100)
    b = b or Carrier(q*85//100)
    t = (a.p+b.p)//50-q
    n = n or Carrier(t+(w.p//50 if w else 0))
    return Carrier(q, tag, a, b, n, w)


def comb(q, target, levels):
    # Refine only the nested carrier containing the prescribed target.
    tail = []
    for _ in range(levels):
        assert q % 2 == 0
        q //= 2
        right = target > q
        if right:
            target -= q
        if not target:
            break
        tail.append((Carrier(q), right))
    node = Carrier(q)
    for sibling, right in reversed(tail):
        node = pair(sibling, node) if right else pair(node, sibling)
    return node


class Clock:
    def __init__(self, left, right):
        self.left = left
        self.right = right
        assert left.p == right.p
        self.nodes = []
        pending = [(left, 1), (right, -1)]
        while pending:
            v, sign = pending.pop()
            if v is None:
                continue
            v.sign = sign
            self.nodes.append(v)
            pending.extend(((v.a, sign), (v.b, sign), (v.n, -sign), (v.w, sign)))
        assert len(set(self.nodes)) == len(self.nodes)
        self.steps = 0
        self.max_open = 0
        self.max_calls = 0
        self.waiting = defaultdict(int)
        self.crossed = set()
        self.released = {}
        self.events = []
        self.tie = 0
        self.phase = 0

    def check(self, first, second, parked):
        # Count all partial nodes directly and verify they are either on the
        # two current paths or on a charged part of the suspended calls.
        assert sum(v.x*v.sign for v in self.nodes if v.a is None) == 0
        open_nodes = {v for v in self.nodes if 0 < v.x < v.p}
        active = {v for v in first+second if v.x}
        assert not (parked & active) and (parked | active) == open_nodes
        self.max_open = max(self.max_open, len(open_nodes))

    def section(self, left, right, limit, M, parked, calls, extra=None):
        self.phase += 1
        phase = self.phase
        start = left.x
        self.max_calls = max(calls, self.max_calls)
        while left.x < limit:
            l, r = left.path(), right.path()
            self.check(l, r, parked)
            assert l and r
            left_depth = sum(bool(v.x) for v in l)
            right_depth = sum(bool(v.x) for v in r)
            gap = min(limit-left.x, l[-1].p-l[-1].x, r[-1].p-r[-1].x)
            requests = []
            for moving, depth, chain, other in ((left, right_depth, l, r), (right, left_depth, r, l)):
                for i, v in enumerate(chain):
                    if v.n is None or v.call:
                        continue
                    if v.x < v.p//50:
                        gap = min(gap, v.p//50-v.x)
                    else:
                        gap = min(gap, v.p-v.b.p-v.x)
                        requests.append((v.tag, v, depth, set(chain[:i+1]) | set(other)))
            if extra is not None:
                j = left.x-start
                if j < extra.p//50:
                    gap = min(gap, extra.p//50-j)
                else:
                    requests.append((extra.tag+"/W", extra, left_depth, set(l)))
            for key, v, _, _ in requests:
                if self.released.setdefault(key, phase) != phase:
                    self.crossed.add(key)
                assert M >= v.p
            admissible = [rec for rec in requests if rec[2] <= cap(M, rec[1].p)]
            if admissible:
                self.tie += int(len(admissible) > 1)
                key, g, d, sleeping = max(admissible, key=lambda event: event[1].p)
                held = {v for v in sleeping if v.x}
                assert not (held & parked)
                insertion = key.endswith("/W")
                local = left.x-start if insertion else g.x
                assert local == self.waiting[key]+g.p//50
                assert local*100 < 3*g.p
                self.events.append(dict(name=key, calls=calls, actual=str(F(local, g.p)),
                                        wait=str(F(self.waiting[key], g.p)), depth=d,
                                        cap=cap(M, g.p), tied=[a for a, *_ in admissible]))
                if insertion:
                    assert extra is g and g.w and g.w.x == 0
                    self.section(g.w, right, g.w.p, M, parked | held, calls)
                    extra = None
                    self.phase += 1
                    phase = self.phase
                else:
                    assert not g.call and g.n.x == 0 and g.a.x == g.x
                    g.call = True
                    self.section(g.a, g.n, g.a.x+g.z, max(g.p, g.n.p), parked | held,
                                 calls+1, g if g.w else None)
                    assert g.n.x == g.n.p
                continue
            # The open chains are unchanged between these events. Skip the
            # interior grid points of this single pair of linear pieces.
            assert gap > 0
            for key, v, _, _ in requests:
                self.waiting[key] += gap
                self.charges[key, phase] += gap
                assert 100000*self.charges[key, phase]*M*M < v.p**3
            for v in l+r:
                v.x += gap
                assert v.x <= v.p
            self.steps += 1
        assert extra is None

    def run(self):
        self.charges = defaultdict(int)
        self.section(self.left, self.right, self.left.p, self.left.p, set(), 0)
        assert all(v.x == v.p for v in self.nodes)
        assert all(v.call == (v.n is not None) for v in self.nodes)
        assert sum(v.x*v.sign for v in self.nodes if v.a is None) == 0
        assert len(self.events) == sum(int(v.call)+int(v.w is not None) for v in self.nodes)
        return dict(nodes=len(self.nodes), linear_segments=self.steps, peak_open=self.max_open,
                    nested_calls=self.max_calls, conflicts=self.tie, crossed=sorted(self.crossed),
                    requests=len(self.events), positive_wait=sum(d["wait"] != "0" for d in self.events),
                    exceptions=[d for d in self.events if d["wait"] != "0" or
                                len(d["tied"]) > 1 or d["name"] in self.crossed][:15])


def chain(q, levels, tag):
    if levels == 0:
        return Carrier(q)
    # Opposite branches may have larger net amplitude than their parent.
    return conflict(q, tag, a=chain(3*q//10, levels-1, tag+"a"),
                    n=chain(2*q, levels-1, tag+"n"),
                    w=chain(185*q//100, levels-1, tag+"w"))


def coincidence(q, eps):
    # Lower activation opens at .02*(q-eps); the upper one opens at .02*q.
    # A rightmost dyadic chain ends at the exact upper opening.
    g = (q-eps)//51
    assert 51*g == q-eps
    a = pair(Carrier(g), conflict(g, "lower"))
    for _ in range(3):
        a = pair(a, Carrier(a.p//50))
    outer = conflict(q, "outer", a=a)
    nxt = comb(q//50, q//50, 550)
    for length in [q*14//400, q//16, q//8, q//4, q//2, q]:
        nxt = pair(nxt, Carrier(length-nxt.p//50))
    return outer, nxt


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    assert F(85, 100)**60 < F(1, 2**14)
    assert 6*F(85, 100)**100 < F(1, 100000)
    assert F(3, 100000)/(1-F(85, 100)**2) < F(1, 100)
    assert 43000*F(7, 8)**128 < F(85, 100)
    q = 510000*2**620
    cases = {
        "coincident": coincidence(q, 0),
        "cross_field": coincidence(q, 510000),
        "deep_wait": (conflict(q, "deep"), comb(q, q//50, 155)),
        "park_A": (conflict(q, "insert", a=comb(3*q//10, q//25, 155),
                            w=Carrier(q//10)), Carrier(q)),
        "both_sides": (chain(10**13, 5, "L"), chain(10**13, 5, "R")),
        "lopsided": (chain(10**13, 5, "H"), chain(10**13, 2, "J")),
    }
    out = {name: Clock(*p).run() for name, p in cases.items()}
    assert "lower" in out["cross_field"]["crossed"]
    assert out["deep_wait"]["positive_wait"] > 0
    assert out["park_A"]["positive_wait"] > 0
    assert out["coincident"]["conflicts"] > 0
    data = (json.dumps(out, indent=2)+"\n").encode()
    dest = HERE/"clock.json"
    if args.create and not dest.exists():
        with dest.open("xb") as stream:
            stream.write(data)
    assert dest.read_bytes() == data
    print("clock", sha256(data).hexdigest())
    for name, rec in out.items():
        print(name, {k: v for k, v in rec.items() if k not in ("exceptions", "crossed")}, rec["crossed"][:6])


if __name__ == "__main__":
    main()
