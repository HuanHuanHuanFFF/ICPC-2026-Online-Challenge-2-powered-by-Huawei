# -*- coding: utf-8 -*-
"""
两张既有普通自造图：原始DAG的顺序维数并不低。

对象只有原始必须先后的有向边及其严格传递闭包，既不是四条或若干条已存终点的
共识，也不含位置窗、费用硬上限或评分。偏序维数 dim(P) 是至少多少个全序的
交才能恰等于 P；不要求这些数学全序本身符合未纳入 P 的其他题面条件。
这里不生成或存储任何全序。维数不同于最长链长度、最大反链宽度、嵌入图的平面性。

原图                                      任务 / 边     已核维数下界     不共用实名的证书组
dev-chain-braid-02                        463 / 680          4                  6
dev-risk-coupled-02                       441 / 2099         6                  3

证书。每一行给两组实际存在的原任务 a_i 与 b_i。只看这些任务的原图可达关系，恰有
a_i < b_j (i≠j)；同位 a_i,b_i 不可比，同一排内也不可比。这是阶 d 的标准例。
如果若干全序的交恰为原偏序，那么每个同位对都必须至少在一次全序中有 b_i<a_i。
两个不等索引不可能同时如此，因为 b_i<a_i<b_j<a_j<b_i 会矛盾。所以至少要 d 份。
标准例的维数下界是经典引理，新增的是对这两张原始数据的、不依赖采样的具名证书。
并未证明原偏序维数一定就是4或6，也未计算全体原题硬合法词的交偏序维数；
往偏序中再添强制先后，不保证同位对仍不可比，不能直接外推。

由于同一原图的各组完全不共用任何实名，chain02 按原已成立的关系忽略任意至多5名、
risk02 忽略任意至多2名，诱导子偏序中总分别至少保留完整一组，下界依然成立。
这里的动作是既定偏序的限制，不是删原DAG节点及沿其经过的可达关系后重新建图。
同理，若用3个全序近似chain02，至少6个不同原本不可比的同位对会被错说成a_i<b_i；
risk02若仅用4个全序，至少6个不同同位对会如此，前提是所用全序都遵守各原DAG弧。
这是全序交的逻辑边界，不是排序、预测、筛选或竞赛求解方法。

复核：python3 -B fixed_native_dag_dimension.py /path/to/fixed-native-replay.tar.gz
父包是旧 evidence/given-routes/native-rank-replay/base/fixed-native-replay.tar.gz.part*
的既存拼接，SHA256 8ae96b7721b9ef9f7440e26a61382fb8d9cda6f6d95fc552c35f1597d3877ede。
检查器仅读两份具名原输入，不开任何词或日志；直接解析原弧，逐格比对每个证书。
"""
import hashlib
import sys
import tarfile
from pathlib import Path

PARENT_SHA = "8ae96b7721b9ef9f7440e26a61382fb8d9cda6f6d95fc552c35f1597d3877ede"
CASES = {
    "dev-chain-braid-02": (
        463, 680, "a2b92303383a235cef7cce95604d066ccd979aeb174c2e2db6202aed9f846f78",
        [
            ([20,73,79,182],[71,1,43,144]),
            ([2,142,361,378],[81,77,95,172]),
            ([149,335,356,358],[138,13,374,193]),
            ([25,190,39,84],[187,194,227,327]),
            ([60,6,51,448],[104,163,230,318]),
            ([64,86,242,340],[9,15,36,336]),
        ],
    ),
    "dev-risk-coupled-02": (
        441, 2099, "a451be1bd88021e5de584df94c1cd06a0e36d597dae64805d3094a1882d4200d",
        [
            ([11,159,48,219,440,381],[42,68,130,287,414,420]),
            ([1,133,336,386,19,181],[25,46,132,151,182,251]),
            ([20,222,230,248,270,303],[140,58,143,102,30,29]),
        ],
    ),
}

def check(t, name, spec):
    n,m,sha,groups=spec
    raw=t.extractfile("inputs/"+name+".in").read()
    assert hashlib.sha256(raw).hexdigest()==sha
    lines=raw.splitlines()
    assert int(lines[0].split()[0])==n and int(lines[3*n+1])==m
    edges=[tuple(int(x)-1 for x in l.split()) for l in lines[3*n+2:3*n+2+m]]
    assert len(set(edges))==m
    # Strict successor closure; no topological sort or linear extension is produced.
    reach=[0]*n
    for a,b in edges:
        assert 0<=a<n and 0<=b<n and a!=b
        reach[a]|=1<<b
    for k in range(n):
        bit=1<<k
        for j,x in enumerate(reach):
            if x&bit: reach[j]|=reach[k]
    assert not any(x>>j&1 for j,x in enumerate(reach))
    used=set()
    for low,high in groups:
        d=len(low); w=low+high
        assert len(high)==d and len(set(w))==2*d and not used.intersection(w)
        used.update(w)
        for i,a in enumerate(w):
            for j,b in enumerate(w):
                expected=i<d<=j and i!=j-d
                assert bool(reach[a-1]>>(b-1)&1)==expected,(name,a,b)
    print(name, "n,m",n,m,"DAG dimension >=",d,"vertex-disjoint groups",len(groups))

if __name__=="__main__":
    p=Path(sys.argv[1])
    assert hashlib.sha256(p.read_bytes()).hexdigest()==PARENT_SHA
    with tarfile.open(p) as t:
        for k,v in CASES.items(): check(t,k,v)
