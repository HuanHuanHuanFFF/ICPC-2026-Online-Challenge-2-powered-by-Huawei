"""Bounds for precisely the unresolved color lengths; integer endpoints only."""

from collections import defaultdict
from json import dumps,loads
from pathlib import Path
import sys

from pieces import HERE,records,model,split
from atlas import merged
from envelope import probes,denominators,mask_limits,tails
from markers import coordinate
from stencil import arrays
from response import weights


def parameters(p,c,vertices,i):
    inv={y:x for x,y in p.items()}
    m=len(vertices)
    exits=sum(c[p[x]]!=i for x in vertices)
    fixed=sum((p[x]==x) or (c[p[x]]!=i and c[inv[x]]!=i) for x in vertices)
    cap=(exits<=4 and m<=71) or (exits<=6 and m<=24)
    return m,fixed,cap


def cases():
    lengths=defaultdict(set)
    for row,profile in zip(records(),merged(),strict=True):
        if not profile['unresolved']:
            continue
        p,s,c,g=model(row)
        for ids,base in split(p,s,c)[0]:
            if ids[0] not in profile['unresolved']:
                continue
            for i in ids:
                m,z,cap=parameters(base,c,g[i],i)
                if not cap:
                    lengths[m].add(z)
    return sorted((m,sorted(z)) for m,z in lengths.items())


def generate(begin=1,end=501):
    for m,z in cases():
        if not begin<=m<=end:
            continue
        result=probes(m,z)
        yield {'m':m,'limits':result}
        for obj in (denominators,mask_limits,arrays,weights,coordinate,tails):
            obj.cache_clear()


def table():
    return {row['m']:{int(z):v for z,v in row['limits'].items()}
            for row in map(loads,(HERE/'table.jsonl').read_bytes().splitlines())}


if __name__=='__main__':
    if '--write-new' in sys.argv:
        with (HERE/'table.jsonl').open('x',encoding='ascii') as out:
            for row in generate():
                print(dumps(row,separators=(',',':')),file=out,flush=True)
                if row['m']%20==0:
                    print('checked',row['m'],flush=True)
    else:
        for row in generate(*map(int,sys.argv[1:])):
            print(dumps(row,separators=(',',':')))
