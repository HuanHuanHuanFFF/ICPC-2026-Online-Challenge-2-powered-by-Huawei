## T500/501：唯一一份四件手造见证的独立公式复算

2026-12-17 14:19 UTC。仅同一作者用 Python 标准库按原题逐项更新 L、C，枚举该单一输入的六个真排列。没有编译/调用竞赛求解器、没有跑开发图批次、没有线上提交。这是数值自检，不是第二作者的独立审稿，不验证整篇一般定理。

输入就是 548 的 A→B、H1→H2；p=q=L0=1、O_A=1、其余 O=0、全窗。所有算术为整数/有理数。

```
U order original_C prediction error
12 A,B,H1,H2 8 33/4 -1/4
13 A,H1,B,H2 8 31/4 1/4
14 A,H1,H2,B 8 31/4 1/4
23 H1,A,B,H2 7 27/4 1/4
24 H1,A,H2,B 7 27/4 1/4
34 H1,H2,A,B 6 25/4 -1/4
actual corner fee differences: [(1, [1]), (2, [0, 1]), (3, [0])]
equal occupancy dual width: 1/2
```

````python
from fractions import Fraction as F
from itertools import permutations
tasks=('A','B','H1','H2')
def original_C(word):
    L=1; c=0
    for x in word:
        O=int(x=='A')
        c+=L+O
        L+=O
    return c
beta=[F(v,8) for v in (17,9,5,5)]
D={}
for word in permutations(tasks):
    if word.index('A')>word.index('B') or word.index('H1')>word.index('H2'): continue
    U=tuple(t for t,x in enumerate(word,1) if x in ('A','B'))
    c=original_C(word); approx=5+sum(beta[t-1] for t in U)
    D[U]=(word,c,approx,c-approx)
print('U order original_C prediction error')
for U,v in sorted(D.items()):
    print(''.join(map(str,U)),','.join(v[0]),v[1],v[2],v[3])
by_t={}
for U,(word,base,*_) in D.items():
    for ti in range(3):
        if word[ti][0]!='H' or word[ti+1] not in ('A','B'): continue
        new=word[:ti]+(word[ti+1],word[ti])+word[ti+2:]
        by_t.setdefault(ti+1,set()).add(original_C(new)-base)
print('actual corner fee differences:',[(t,sorted(ds)) for t,ds in sorted(by_t.items())])
def average(keys): return sum(D[u][1] for u in keys)*F(1,2)
print('equal occupancy dual width:',average(((1,3),(2,4)))-average(((1,2),(3,4))))
assert max(abs(v[3]) for v in D.values())==F(1,4)
assert len(D)==6 and by_t=={1:{1},2:{0,1},3:{0}}
````
