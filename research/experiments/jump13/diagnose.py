"""Post-hoc funnel diagnostics for the fixed recovery protocol, no search."""
import statistics
from report import load
from study import OUT, record


def bench(rows):
    return [r for r in rows if r["pair"] != "toy"]


def describe(rows, label):
    def num(key):
        return sum(r[key] > 0 for r in rows)

    def total(key):
        return int(sum(r[key] for r in rows))

    def ratio(x, y):
        denom = sum(r[y] for r in rows)
        return round(100 * sum(r[x] for r in rows) / denom, 3) if denom else "-"

    record0 = dict(group=label, n=len(rows), cover=num("covers"), path=num("paths"),
                   window=num("windowOK"), valid=num("valid"), routes=total("valid"),
                   improvement=num("better"), hits=total("hit"),
                   fake=ratio("fakeMs","elapsed"), revisit=ratio("repeat","transitions"),
                   events=total("events"), degree=ratio("degEvents","events"))
    print(*record0.values())
    return record0


def closure(rows):
    for mode in sorted(set(r["mode"] for r in rows)):
        part = [r for r in rows if r["mode"]==mode and r["spliceValid"]>0]
        if not part:
            continue
        gap = [r["spliceBest"]-r["A"] for r in part]
        end = [r["replay"]-r["A"] for r in part]
        print(mode, "splice:",len(part),"feasible; sum legal stable placements",
              int(sum(r["spliceValid"] for r in part)), "better", int(sum(r["spliceBetter"] for r in part)),
              "median/best before",round(statistics.median(gap),6),round(max(gap),6),
              "after",round(statistics.median(end),6),round(max(end),6),
              "improved from splice", sum(y>x+1e-9 for x,y in zip(gap,end)),
              "median splice ms",round(statistics.median(r["spliceMs"] for r in part),4))


def records():
    primary=bench(load("gate",False))
    for r in primary:
        if r["valid"]:
            print("gate valid",r["pair"],r["name"],int(r["trial"]),int(r["valid"]),
                  "A/target/min/max",r["A"],r["target"],r["worst"],r["replay"])
    print("group n cover path window valid routes improvement hits fake% revisit% events degree%")
    yield describe(primary,"gate")
    yield describe([r for r in primary if r["pair"]!="long" and r["trial"]==0],"fj_0")
    for tag in ("abl","exact","ctrl","high"):
        rows=bench(load(tag,False))
        for mode in sorted(set(r["mode"] for r in rows)):
            part=[r for r in rows if r["mode"]==mode]
            yield describe(part,tag+"_"+mode)
        if tag in ("ctrl","high"):
            closure(rows)
        if tag=="high":
            part=[r for r in rows if r["mode"]=="fj"]
            print("high proxy hits",sum(r["initialProxy"]>r["target"] for r in part),
                  "out of",len(part),"median change",statistics.median(r["initialProxy"]-r["A"] for r in part))


if __name__ == "__main__":
    record(OUT/"funnel.csv", records())
