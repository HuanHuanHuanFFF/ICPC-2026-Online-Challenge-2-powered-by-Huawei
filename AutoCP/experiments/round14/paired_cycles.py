"""Two overlapping three-cycles. Generate a CF input and check all 720 assignments."""
from itertools import permutations
from math import log
from pathlib import Path
import sys


def route(jobs):
    it = iter(jobs)
    return tuple(i if i%2 else next(it) for i in range(1,14))


identity = (2,4,6,8,10,12)
a = (6,4,10,8,2,12)
b = (2,8,6,12,10,4)
both = (6,8,10,12,2,4)
s = [[0]*14 for _ in range(14)]
for jobs, gain in [(identity,10),(both,12)]:
    path = route(jobs)
    for u,v in zip(path,path[1:]):
        s[u][v] = gain


def evaluate(jobs):
    pi = route(jobs)
    gain = sum(s[u][v] for u,v in zip(pi,pi[1:]))
    tokens = 1
    cost = 0
    for i in pi:
        cost += tokens*(100 if i == 4 else 1) + (i == 6)
        tokens += i == 6
    return gain,cost


def gradient(jobs):
    g,c = evaluate(jobs)
    delta_o = [int(i==6)-int(j==6) for i,j in zip(jobs,identity)]
    delta_p = [99*(int(i==4)-int(j==4)) for i,j in zip(jobs,identity)]
    residual = sum(delta_o[i]*delta_p[j] for i in range(6) for j in range(i+1,6))
    return 25*g-3*(c-residual)


def tangent(jobs):
    g,c = evaluate(jobs)
    return 25*g-3*c


def accurate(jobs):
    g,c = evaluate(jobs)
    return log(g)-c/1000 if g else -float('inf')


domain = [(1,5),(2,6),(1,3),(2,4),(3,5),(4,6)]
restricted = [p for p in permutations(identity)
              if all(l<=p.index(task)+1<=r for task,(l,r) in zip(identity,domain))]
assert len(restricted)==33
for f, winner in [(gradient,b),(tangent,both),(accurate,both)]:
    assert max(restricted,key=f)==winner
assert max(permutations(identity),key=accurate)==both
for j in [identity,a,b,both]:
    print(j,evaluate(j),accurate(j)-accurate(identity))
if len(sys.argv)>1:
    path = Path(sys.argv[1])
    with path.open('w',encoding='ascii') as out:
        print(13,1,1000,file=out)
        for i in range(1,14):
            print(0,int(i==6),100 if i==4 else 1,1,file=out)
        for row in s[1:]:
            print(*row[1:],file=out)
        for _ in range(13):
            print(*([0]*13),file=out)
        print(0,file=out)
        for i in range(1,14):
            print(*((i,i) if i%2 else (2,12)),file=out)
    path.with_suffix('.start').write_text(' '.join(map(str,route(identity)))+'\n')
