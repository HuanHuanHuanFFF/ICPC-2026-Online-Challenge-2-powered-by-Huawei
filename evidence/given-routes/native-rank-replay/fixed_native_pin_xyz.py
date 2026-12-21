#!/usr/bin/env python3
"""四张原生 window-pins 图：钉牢名的同侧事件严格违反纯偏序 XYZ 的直接推广。

范围：只读原图的窗、DAG 和账单字段及 16 份已经完整归档的合法词。图 02、08、
14、20 各 384 名。没有补全词，没有拟合分布，没有线上结论。与旧
fixed_native_pin_components.py（Git 9dcda26e50973cb926bf31028729265ebca877b3）
的逐步移动不变量不同，本稿完全没有移动或路径。同源取证文件与上述回执相同。

纯偏序的 XYZ 定理（Shepp 1982，doi:10.1214/aop/1176993791；亦见 Brightwell 与
Trotter 的原论文定理 2.1，https://trotter.math.gatech.edu/papers/117.pdf ）：
在一个有限偏序的全部线性扩展上均匀抽样，同一名 x 与另外两名比较的
[x 在 v 后]、[x 在 w 后] 协方差非负。以下各图不服从这个前提：固定的是原窗、
DAG 及预算下的合法域。没有否定原定理，也没有把有限旧样本混称全域均匀概率。

令 x 的原生窗等于 [r,r]。对每个其余实名 v，I_v=[v 在 x 前]。
取任意支持在硬合法域内、并给四份已知词均赋正质量的概率律（当然包括
全硬合法域的均匀律）。每个样本都有 sum I_v=r-1。在四词中侧别发生过变化
的 t 个实名都具有正方差。故对其中每个 v，
sum_{w!=v} Cov(I_v,I_w)=-Var(I_v)<0。至少有 ceil(t/2) 个不同的负协方差对。

更强：在全部实名（不含 x）中以负协方差作无向边。对于其中一个连通分量 K，
由于跨边协方差都非负，而跨边之和是 -Var(sum_{v in K}I_v)，所以该和为零，
K 内前侧人数在每个正概率词上恒定。只看 K 中四词内变化的实名，其余实名在
这四词上恒定，不影响这个判据。因此每个有变化名的 K 至少有两个这样的名；
若恰两个，它们的四态签名只能逐项互补。记 n_b 为 T 中四态签名 b 的重数，
P 为七对非恒定互补签名各自两重数较小者的和。若 c 个分量含上述变化名，
其中 p 个恰含两个，则 t >= 2p+3(c-p)，p <= P。每一分量在全体负边中
至少有该分量内变化实名数减 1 条边（允许经过在四词未变化的名）。所以共至少
t-floor((t+P)/3) 个不同的负对。只是一条下界，不声称它可达、给出真实分量、
指定哪些实物对在任意概率律必负，或者在未知均匀真域中有统一的负幅度。

按 (锚 x; 无序实名对 {v,w}) 计数。四图依次有 27/27/20/22 个钉牢实名。
至少 27/27/19/22 个锚在现成端点中出现过换侧。按上段固定真域定理，至少
132/166/138/158 个不同的带锚三元组严格违反 XYZ 的非负号，合计 594；
若仅用各点正方差则为 126/148/129/148，合计 551。不同概率律的负对可不同。
相比之下，只在每图四份现成词 A/B/2x/8x 上等权，分别有
642/911/929/1108 个负对，51/55/71/46 个达到两个指标的最小协方差 -1/4（各指标方差不超过1/4，应用 Cauchy–Schwarz）。
例如图14，锚28的物理位置245，360在它前面的四值为(1,0,1,0)，21的四值为
(0,1,0,1)。不把该具体数值或这两个实名推广到真实全域均匀律。

复核：python -B fixed_native_pin_xyz.py BASE FIXED-WINDOWS-24.json.gz。
BASE = 已归档 24 图原生整数账与四端点包所在目录。
本次从原生窗摘录和 SHA 匹配的 DAG、作业字段重新验证全部16份既存词，不声称
本次又重读了四张原输入的全部物理矩阵，也未使用分数或搜索程序。
"""
from collections import Counter
from itertools import combinations
from pathlib import Path
from hashlib import sha256
import csv,gzip,json,sys,tarfile

hashes = {
    "bills-24.tsv": "1c38ea6e6a6013c55cb9440d65a07d232ae8be104f08d3cfbc04cc06ae39a266",
    "native-dags.json.gz": "768faa3ae0ffa93268672064db678cc2489dae190f291a861b79d9693e537d03",
    "native-jobs.json.gz": "5e386f4f40e8a4d086e6684b6902da2b0d2bd35a54e5d4ee886d4769391ea4bf",
    "frozen-endpoints.tar.gz": "df2fd66c23ed614b3bd06788bc9910dbf84c05bff3187d045b8102b33ae01b1a",
    "windows": "d7692ba3a9ed385f2c202d7becd20cbd3a49d1012ab941bd9a4bc6d62042aafa",
}
input_shas = {
    2:"d449c7e9b4754e62dd41126b177a6bdf09dfefa575646a520e5953cfcfd5355f",
    8:"0553fd366aadb8f6794cd9ac8e967c885ff6055ee4195589e0d0ba83247855bb",
    14:"380d2c792450167b04987518507534d7e699b472e090d4078105d930ff713f14",
    20:"f3ba377069e8ac35c07661d0b05303e9237a90567658f6fe57854d163881115a",
}
expected={2:(27,27,243,126,132,642,51),8:(27,27,291,148,166,911,55),
          14:(20,19,246,129,138,929,71),20:(22,22,287,148,158,1108,46)}
def audited(path, name):
    data = path.read_bytes()
    assert sha256(data).hexdigest()==hashes[name]
    return data
def main(base,window_file):
    base=Path(base)
    W=json.loads(gzip.decompress(audited(Path(window_file),"windows")))
    dag=json.loads(gzip.decompress(audited(base/"native-dags.json.gz","native-dags.json.gz")))
    jobs=json.loads(gzip.decompress(audited(base/"native-jobs.json.gz","native-jobs.json.gz")))
    bills=list(csv.DictReader(audited(base/"bills-24.tsv","bills-24.tsv").decode().splitlines(),delimiter="\t"))
    bundle=base/"frozen-endpoints.tar.gz"; audited(bundle,"frozen-endpoints.tar.gz")
    arms=("A","B","2x","8x")
    with tarfile.open(bundle,"r:gz") as archive:
        meta={r["index"]:r for r in json.load(archive.extractfile("replay/inputs.json"))}
        for i,ih in input_shas.items():
            Z,J,E=W[i],jobs[i],dag[i]
            assert Z["n"]==384 and Z["input_sha"]==J["sha"]==E["sha256"]==meta[i]["sha256"]==ih
            assert meta[i]["family"]=="window-pins"
            rows={r["label"]:r for r in bills if int(r["i"])==i};assert set(rows)==set(arms)
            position=[]
            for a in arms:
                raw=archive.extractfile(f"replay/outputs/{i:02d}-{a}.out").read()
                assert sha256(raw).hexdigest()==rows[a]["order_sha"] and rows[a]["input_sha"]==ih
                w=list(map(int,raw.split()));pos={v:k for k,v in enumerate(w,1)}
                assert len(w)==384 and set(w)==set(range(1,385))
                assert all(l<=pos[u]<=r for u,(l,r) in enumerate(Z["windows"],1))
                assert all(pos[u+1]<pos[v+1] for u,v in E["native_dag"])
                C,L=0,J["L0"]
                for v in w:
                    o,p,q=J["jobs"][v-1];C+=L*p+o*q;L+=o
                assert C==int(rows[a]["c"])<=J["B"]==int(rows[a]["B"])
                position.append(pos)
            sums=[0]*7
            for x,(k,l) in enumerate(Z["windows"],1):
                if k!=l:continue
                assert all(pos[x]==k for pos in position)
                sig={v:sum((pos[v]<k)<<j for j,pos in enumerate(position)) for v in range(1,385) if v!=x}
                c=Counter(sig.values());t=383-c[0]-c[15];p=sum(min(c[b],c[15-b]) for b in range(1,8))
                neg=extreme=0
                for b,d in combinations(range(1,15),2):
                    # This is 16 times the exact covariance. Within one equal-signature group it is nonnegative.
                    det=4*(b&d).bit_count()-b.bit_count()*d.bit_count()
                    if det<0:neg+=c[b]*c[d]
                    if det==-4:extreme+=c[b]*c[d]
                if i==14 and x==28: assert k==245 and sig[360]==5 and sig[21]==10
                vals=(1,t>0,t,(t+1)//2,t-(t+p)//3,neg,extreme)
                sums=[a+b for a,b in zip(sums,vals)]
            assert tuple(sums)==expected[i],(i,sums,expected[i])
            print(i,*sums)
if __name__=="__main__":
    main(*sys.argv[1:])
