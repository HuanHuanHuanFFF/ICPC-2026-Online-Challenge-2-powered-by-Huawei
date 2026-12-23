#!/usr/bin/env python3
"""01/03原题中的串并障碍：真实硬域的共同先后，不是一次DAG抽样。

固定01链织图的全部硬合法答案，无论是否在过去找到，共同先后偏序中至少有8,548个
具名诱导N（四名可比图是四顶点无弦路P4）。62份证书的四名集合两两不交。因此从
这个真实共同偏序中忽略任意61名，余下仍不可能完全按串行/并行递归分解。这里的
忽略是限制原关系，不是删原输入任务后重算费用或可行性。03费用图则给出关键对照：
原DAG有837个N，加绝对窗必然先后后有617,688个，却未从那四份旧词证到完整硬域
一个N。这是证据不足，不是硬域无N。没有生成、建议、评测或提交任何答案。

定义D=原严格DAG闭包；L=加上原窗 r_u<l_v 所强制关系后取严格闭包；T=全体满足原窗、
DAG和硬预算的已有或未见完整词的共同偏序；U=四份已存、重新判合法真词的共同先后。
D⊆L⊆T⊆U。对四个不同任务，只要 L 强制 a<b,c<b,c<d，U 确认 a∥c,b∥d,a∥d，
则T中六对关系全已确定；这没有把没见到的对当不可能。一个这样的实名四集有唯一
中箭c<b、唯一共有上名b与独有下名a。故按中箭计数即不同四集数，另用两底计数独验。
序和在两个子块间加上同一方向的全部比较，直和不加任何跨块比较；其非平凡诱导
子序依然可如此递归。最后一次非空直和使可比图断开，非空序和使可比图的补图断开。
P4及其补都连通，故这是真正的串并分解反证。没有求最少删名数或给出修复方法。

                                   01链织            03费用
D全部N                          214,184,367              837
L全部N                          160,000,116          617,688
在D与L仍同一N                    96,464,356              834
由D及旧词证到T的N                     7,714                0
由L及旧词证到T的N                     8,548                0
其中一批直接核实名字无交的证书数            62                0
故加入窗的必然关系既可能消去也可能产生N；不能拿单个松弛/单个旧菜单的N数作为T的
上界或下界。03的原始无向支撑是一片森林，也不等同串并偏序。未声称以上是T的准确
总数，或线上收益；没有排除在树之外再加其他硬约束/跨块相互作用。

01例 (a,b,c,d)=(272,38,3,53)：四份原词 A/B/2x/8x 中这四名的位置分别为
272:(317,337,334,312)，38:(376,415,382,394)，3:(327,296,307,291)，
53:(381,369,331,341)。三对不可比都已有双向见证；三条必然比较由原DAG本身确认。

输入是同轮固定档 fixed-prefix-exchange.tar.gz（Git fbc4b2c0b66b87d723cb11c25dd503ba57be9cf6）
中的逐字约束与旧词摘录，不是新输入，哈希写于下方。两图历史原件的S/R对角有非零，
不同任务组成的硬约束不读取它们。该材料不代表官方测试。运行：python -B 本文件 档.tar.gz。
"""
import gzip, hashlib, json, sys, tarfile
from pathlib import Path
def sha(b): return hashlib.sha256(b).hexdigest()
ZIPSHA="eaf7bf488cbbea25d9b3b202e0f2a5c37c6ca2f15b60a75ab30ec2815c612d7e"
SLICESHA="ec6308f3c56ac8d59af7b224f24aabeb3ce01d2d39ef415ed5a3b2bbee274549"
ORIGINAL={"1":"dae122be38535ce5a38d085c01e5b078f748394d889912394a2430c93e2cefba",
          "3":"6bc0b4146fcdb4a310ff9c4211dee4f29ffc804b15c6f18457012874accf4dd8"}
def members(s):
    while s:
        b=s&-s
        yield b.bit_length()-1
        s-=b
def build(z):
    n,l0,budget=map(int,z["header"].split()); assert n==500
    full=(1<<n)-1; lines=z["hard_constraint_rows"];m=int(lines[0])
    raw=[tuple(int(t)-1 for t in line.split()) for line in lines[1:m+1]]
    windows=[tuple(map(int,line.split())) for line in lines[1+m:]]
    fields=[list(map(int,line.split()[1:])) for line in z["item_rows"]]
    assert len(set(raw))==m and len(windows)==len(fields)==n
    words=[]
    for tag in ("A","B","2x","8x"):
        o=z["old_words"][tag]; assert sha(o["verbatim"].encode())==o["sha256"]
        w=tuple(int(x)-1 for x in o["verbatim"].split()); words.append(w)
        assert len(w)==n and set(w)==set(range(n))
        p={v:i+1 for i,v in enumerate(w)}
        assert all(p[u]<p[v] for u,v in raw)
        assert all(l<=p[u]<=r for u,(l,r) in enumerate(windows))
        length=l0;c=0
        for v in w:
            out,pi,qi=fields[v];c+=length*pi+out*qi;length+=out
        assert c<=budget
    direct=[0]*n
    for u,v in raw: direct[u]|=1<<v
    forced=[mask|sum(1<<j for j,(l,_) in enumerate(windows) if windows[i][1]<l)
            for i,mask in enumerate(direct)]
    # The topological order used for closure is already an archived lawful word.
    for r in (direct,forced):
        for i in reversed(words[0]):
            for j in members(r[i]): r[i]|=r[j]
    seen=[full]*n
    for w in words:
        tail=0
        for i in reversed(w):
            seen[i]&=tail;tail|=1<<i
    assert all(not (direct[i]&~forced[i] or forced[i]&~seen[i]) for i in range(n))
    def prep(up):
        down=[0]*n
        for i,m0 in enumerate(up):
            for j in members(m0):down[j]|=1<<i
        return up,down,[full ^ (up[i]|down[i]|1<<i) for i in range(n)]
    return tuple(map(prep,(direct,forced,seen)))
def census(low,high,disjoint=False):
    up,down,_=low;inc=high[2];n=0;cert=[];used=0
    for c,above in enumerate(up):
        for b in members(above):
            aa=down[b]&inc[c];dd=up[c]&inc[b]
            if aa and dd:
                cb=1<<c|1<<b
                for a in members(aa):
                    ds=dd&inc[a];n+=ds.bit_count()
                    if disjoint and not (used&(cb|1<<a)) and ds&~used:
                        d=next(members(ds&~used));cert.append((a,b,c,d));used|=cb|1<<a|1<<d
    return n,cert
def check_lows(low,high):
    up=low[0];inc=high[2];n=0
    for a in range(len(up)):
        for c in members(inc[a]&((1<<a)-1)):
            both=up[a]&up[c]; one=(up[a]&inc[c])|(up[c]&inc[a])
            for b in members(both):n+=(one&inc[b]).bit_count()
    return n
def verify(path):
    assert sha(path.read_bytes())==ZIPSHA
    with tarfile.open(path,"r:gz") as f:blob=f.extractfile("verbatim-old-slices.json.gz").read()
    assert sha(blob)==SLICESHA
    data=json.loads(gzip.decompress(blob))
    for v,z in sorted(data.items()):
        assert z["source_sha256"]==ORIGINAL[v]
        D,L,U=build(z)
        total,p=census(L,U,True)
        assert total==check_lows(L,U) and len(p)*4==len(set(x for quad in p for x in quad))
        for a,b,c,d in p:
            assert all(L[0][i]>>j&1 for i,j in ((a,b),(c,b),(c,d)))
            assert all(U[2][i]>>j&1 for i,j in ((a,c),(b,d),(a,d)))
        out=tuple(census(x,y)[0] for x,y in ((D,D),(L,L),(D,L),(D,U)))+(total,len(p))
        assert out==({"1":(214184367,160000116,96464356,7714,8548,62),
                      "3":(837,617688,834,0,0,0)})[v]
        print(v,out)
if __name__=="__main__":verify(Path(sys.argv[1]))
