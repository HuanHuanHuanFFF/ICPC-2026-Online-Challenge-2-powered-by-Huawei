# -*- coding: utf-8 -*-
"""
固定500任务压力图：每个奖励数目的偶奇计数都不同，前249次幂和却逐项相同。

原件来自旧 evidence/global-models/multipass-bonds/raw-evidence-1700-01.tar.gz
（Git fc34024b6017f65e7d190756bbee4be055582ca0），包中的 pressure-500.in.gz
SHA256 885c17f6ed6bb5d2fe47b11fb8c3b7fb5be146782ea066dc16b0de23ba338c99；
解压1,007,512 B，SHA256 074e0db1ca097893af7e103ad856965c8f7affb24edaa2eea4231929d2616664。
原矩阵仅i→250+i（i=1,...,250）有100收益，余弧收益0，全部风险0。O=0，
L0=p=q=1，C=B=500；原窗全宽、无DAG，故全部500!个实名排列都硬合法。
以下只是固定对象的精确组合账，不用样本、未知图、在线结果或任何求解器。

令F、J是250组具名有向对中正向、反向紧邻的数量，J不是原风险。
sgn是原实名从1到500的排列符号。逐词的形式多项式恰为
    ∑ sgn(π) x^F y^J = − 250! (x−y)^250.
由此同时得到（以下各式均为真实整数计数）：
• 固定(F=f,J=j)且f+j<250的每一个细档，偶、奇严格等量。f+j=250时则整个
  档只有同一符号，含 binom(250,j)·250! 份，符号是(−1)^{j+1}。
• 只固定f时，每档偶数减奇数恰为 (−1)^{251−f}·binom(250,f)·250!，
  0≤f≤250无一为零。全部偏差均来自两方向合计250组全紧邻的原词，数量仅占
  原域的 2^250·250!/500!=1/(1·3·5·…·499)；加入J虽揭示偏差落在哪一格，
  各档差的绝对值之和并不增加。因此全域极小的系统性差异仍可遍及每个档。
• 对任何总次数<250的二元多项式P，两类的P(F,J)之和完全相同；不是近似。
  若a+b=250，则偶数类的F^a J^b之和减奇数类之和正好为−(−1)^b(250!)²。
  这是完整计数恒等，不是运行时能预测哪份词、可从混合统计还原答卷的结论。

证明。只按原250对各自占的无序二槽分组，不生成任何具体答卷。只要尚有一对
未紧邻，它在所占两处的两种原有朝向对F,J贡献均为(0,0)，其他249对不受影响，
而置换符号相反；故全组有符号和为零。若250对全都紧邻，则500个槽被原双块
铺满，相邻槽块的边界唯一，整块先后有250!种。交换两个二元块引出4次逆序，
故所有全正方向同号。按原始对i→250+i，任两对的较小和较大端点在数轴交错；
全正向的符号是(−1)^binom(250,2)=−1。每一负向把符号乘−1，遂得上式。
全局符号取决于约定，若用任意全正方向的排列作为参照，则右边改为正；
所有消项与绝对量不变，也不是利用任务编号优化。
在(x,y)=(1,1)作用(x∂x)^a(y∂y)^b。低于250次的混合导数全为零；恰到250时
唯最高导数项不消，其值即−(−1)^b(250!)²。等幂和不意味着各档人数相同。
下面只校原题给定字节、原弧及符号约定。没有运行输入生成器或生成新词。
"""
import gzip
import hashlib
import sys
from math import comb, factorial
from pathlib import Path


def verify(path):
 enc=Path(path).read_bytes()
 assert hashlib.sha256(enc).hexdigest()=="885c17f6ed6bb5d2fe47b11fb8c3b7fb5be146782ea066dc16b0de23ba338c99"
 raw=gzip.decompress(enc)
 assert len(raw)==1007512 and hashlib.sha256(raw).hexdigest()=="074e0db1ca097893af7e103ad856965c8f7affb24edaa2eea4231929d2616664"
 rows=raw.splitlines(); n=500; k=250
 assert rows[0].split()==[b'500',b'1',b'500'] and len(rows)==4*n+2
 assert all(x.split()==[b'1',b'0',b'1',b'1'] for x in rows[1:n+1])
 assert all(x.split()==[b'1',b'500'] for x in rows[3*n+2:]) and rows[3*n+1]==b'0'
 for i,r in enumerate(rows[n+1:2*n+1]):
  v=r.split();assert len(v)==n and all(x==(b'100' if i<k and j==i+k else b'0') for j,x in enumerate(v))
 for rr in rows[2*n+1:3*n+1]:
  v=rr.split();assert len(v)==n and set(v)=={b'0'}
 eps=(-1)**comb(k,2);assert eps==-1
 D=[eps*(-1)**(k-f)*comb(k,f)*factorial(k) for f in range(k+1)]
 assert sum(D)==0 and sum(map(abs,D))==2**k*factorial(k)
 for a in (1,2,50,248,249,250):
  assert sum(v*f**a for f,v in enumerate(D))==(eps*factorial(k)**2 if a==k else 0)
 print("500! legal; signed binary polynomial = -250!*(x-y)^250; first nonzero power degree 250")
if __name__=="__main__":verify(sys.argv[1])
