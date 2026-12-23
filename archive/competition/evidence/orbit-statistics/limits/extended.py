"""Revisit the earlier cut-assessment ceiling on unresolved rows only."""

from fractions import Fraction as F
from json import loads,dumps

from pieces import model,split,records,HERE
from atlas import merged
from ports import scan,sector
from contract import assess
from evaluate import summarize


def permit(p,c):
    if max(sum(c[x]==i for x in p) for i in {c[x] for x in p})>71:
        return False
    if len({c[x] for x in p})==2 and sector(p,c)[1]<=6:
        return True
    return scan(p,c,5,{},set(),6000)


def profiles():
    data=merged()
    for j,row in loads((HERE/'extended.json').read_bytes())['updates']:
        data[j]=row
    return data


def run():
    rows=records()
    data=merged()
    updates=[]
    for j,(row,prev) in enumerate(zip(rows,data)):
        if not prev['unresolved']:
            continue
        p,s,c,g=model(row)
        extra=[]
        for ids,block in split(p,s,c)[0]:
            if ids[0] in prev['unresolved'] and permit(block,c):
                extra.extend(ids)
        if extra:
            take=(set(range(len(g)))-set(prev['unresolved']))|set(extra)
            data[j]=assess(row,permit=lambda p,c:c[next(iter(p))] in take)
            assert set(data[j]['unresolved'])==set(prev['unresolved'])-set(extra)
            updates.append((j,data[j]))
    return dict(summary=summarize(data,rows,loads((HERE.parent/'colors.json').read_bytes())),updates=updates)


if __name__=='__main__':
    print(dumps(run(),separators=(',',':')))
