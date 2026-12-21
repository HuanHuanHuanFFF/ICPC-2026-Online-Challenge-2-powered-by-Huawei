# 两张原邻接表：扣掉端点偏置后，有向差仍达到499维零和空间的最高秩

仅研究旧自造图 `01-chain-braid` 与 `03-fee-front` 已存的各一张质量表 S 和风险表 R，不新增输入、排列或读分。把原三位小数按整数毫单位读取。对任一表 A，令 D=A−Aᵀ。加到 A 上的任何逐行、逐列常数只会给 D 加上形如 aᵢ−aⱼ 的项。它绕三名任务一周的和为零，所以以下结果不会把单名的起末偏置错当作有向交互。

**四个表都一样极端。** 对500个实名的实零和空间 V，(x,y)↦xᵀDy 的秩均**恰为498**，是499奇数维能取到的最大值。各表只有一条不可见方向（根空间），且它在全部500个实名上都不为零。因此：

* 删去任何**一个**名字后，其余499名上的零和空间维数498，交替型仍有满秩498；删去任何**两个**名字后，余下的497维零和空间上恰有秩496。
* 在每张图上，质量表与风险表的两条根线不重合，二者在 V 中没有共同的非零不可见方向。这里分别研究两个原表，并非挑选混合价格。
* 不扣端点偏置，四个原 D 在全部500维上也都非退化。与之相比，**顺序费用中两个任务的先后差**仅为 Oᵢpⱼ−pᵢOⱼ，作为500×500交替表秩至多2；本结论说的是原数据的这两种不同结构，不是任何求解器所需的维数。

**为什么能同时证明所有单名删除，而非只抽查几处。** 以 bᵢ=eᵢ−e₅₀₀ (1≤i≤499) 作 V 的整基，矩阵 Qᵢⱼ=Dᵢⱼ−Dᵢ,₅₀₀−D₅₀₀,ⱼ，正是绕 i,j,500 走一周的原有向差和。用素数 ℓ=65521。四个 Q 的共同位置主块 N=Q[1..498,1..498] 在模 ℓ 均可逆，故在有理数域、实数域同样可逆。由于 Q 奇阶反对称，恰有秩498。唯一根向量可统一归一化：t₄₉₉=1，N t[1..498]=−Q[1..498,499]；物理坐标 r=(t₁,…,t₄₉₉,−Σt)。最后一条 Q 方程由反对称性自动成立；另外仍用全部原 D 验证 Dr 是常向量。确切有理数 r 的分母均与 ℓ 互素，故其500个模 ℓ 非零值足以逐个证明实数值非零。删除第 i 名得到超平面 Hᵢ={x∈V:xᵢ=0}，根线不落在其中，所以 Hᵢ 与根线直和为 V，Hᵢ 中的限制必非退化。再删一名是在这非退化偶维空间限制到一个超平面；其辛正交补是一条落在自身内的直线，故秩恰少2。两表根线的第1、2实名坐标小行列式非零，即证不重合。

表中 κ=(Dr)₁ 是根向量按上法归一化后的模 ℓ 值。如果 Dx=0 成立，则由 κ≠0 得 Σx=0，再由 x∈根线、Dr≠0 推出 x=0；所以原 D 满秩。等价地，在基 (b₁,…,b₄₉₈,r,e₅₀₀) 中，det D=det(N)κ²。下面独立直接按交替型消去计算的 Pfaffian 的平方，分别与所记两项行列式一致。

| 固定原表 | det(N) | Pf(N) | κ | det(D) | Pf(D) | r 的零坐标数 |
|---|---:|---:|---:|---:|---:|---:|
| chain01 S |38952|29151|59278|9081|37876|0|
| chain01 R |44168|27484|27408|9618|13465|0|
| fee03 S |62656|9693|65315|27836|31128|0|
| fee03 R |33279|8324|24620|45801|12808|0|

以上均为模 ℓ 值；每张图 S/R 归一化根的第1、2坐标行列式分别为20445、28850。四根按500个无符号小端16位余数序列化后，SHA256 分别为：
```
6d735c7aa60c6248296d4c1ddb11aa90fc75c8211c34aa0e8855e46955adf9a8
eae0b60ef4a27442feef731551b3e668f81dff7bec6dae36ad910241382ae32a
2bc15391d8d8fe508fc7dde36e5198b57d15fed95ffdfa12b62271fcf3518ff9
dd39dfb4dab39bdb5e691966d08e2b32aeb90831e206066d2d6f39f97bd7ee0e
```

**口径。** 这只是已存表内的实名循环差，不是对线上未知图、某个三角能否在合法词中共现、原分或实际时间的推断。沿合法全排列汇总得分是另一个函数；本结论不能推出它也有498个有效度。一些源表对角项非0（依上表顺序为468、470、500、499项），因此不要把这些历史原件说成逐项满足题面零对角。对角项在 D 中恒相消；按题面清零不更动本证任何一个数。换单位、分别重标全部名字以及增加任意行列常数都不影响 V 上秩和删名结论；**非线性**重标并无此保证。

**原件与独立核验。** 既有24图归档见 `f2c920db0bbd52ef472f4da5cd11bbf19147489d:evidence/given-routes/endpoint-recurrence/far-priority-fee-ledger.tar.gz` 内 `fixed/frozen-endpoints.tar.gz`（`df2fd66c23ed614b3bd06788bc9910dbf84c05bff3187d045b8102b33ae01b1a`）；本次检查读取已经保存在本机、具有下列原始 SHA 的两张原输入，未重新生成。主算按精确有限域行消去同时求 N 的行列式、r 并原格验算；另一个实现按反对称配对消去求 Pf(N)、Pf(D)，不解上述线性方程；实测两程序进程 CPU 分别1.187s、1.644s，均非参赛运行。几何席独立纸审了从模证书到实数域、两次删名及两表异根的推导；没有把这次纸审表述为第二次原数据测量。

以下为主算（Python + NumPy；目录参数只含已存同 SHA 的两份输入）。整数最大单项与列内求和不会触及 int64 边界。
```python
from pathlib import Path
from hashlib import sha256
import sys, json, math, time
import numpy as np
P=65521
assert all(P%k for k in range(2,math.isqrt(P)+1))
sources=(('01-chain-braid.in','dae122be38535ce5a38d085c01e5b078f748394d889912394a2430c93e2cefba'),('03-fee-front.in','6bc0b4146fcdb4a310ff9c4211dee4f29ffc804b15c6f18457012874accf4dd8'))
def milli(w):
    a,c,b=w.partition(b'.')
    assert not w.startswith(b'-') and len(b)<=3
    return 1000*int(a)+int((b+b'000')[:3])
def check(A):
    n=len(A); D=A-A.T
    Q=D[:-1,:-1]-D[:-1,-1,None]-D[None,-1,:-1]
    assert np.max(abs(Q+Q.T))==0
    T=Q[:-1,:]%P; m=n-2; det=1
    # T has 498 rows and selected columns 1..498, followed by original col 499.
    for j in range(m):
        nxt=np.flatnonzero(T[j:,j])
        if not len(nxt):raise ArithmeticError((j,'singular reference minor modulo prime'))
        k=j+int(nxt[0])
        if j!=k:T[[k,j]]=T[[j,k]];det=-det
        a=int(T[j,j]); det=det*a%P
        T[j,j:]=T[j,j:]*pow(a,-1,P)%P
        if j+1<m:
            T[j+1:,j:]=(T[j+1:,j:]-T[j+1:,j,None]*T[None,j,j:])%P
    x=np.zeros(n,dtype=np.int64);x[m]=1
    for j in range(m-1,-1,-1):x[j]=-int(T[j,j+1:]@x[j+1:-1])%P
    x[-1]=-int(sum(x[:-1]))%P
    assert np.all(Q@x[:-1]%P==0)
    w=(D@x)%P
    assert len(set(w))==1 and sum(x)%P==0
    return x,{'det498_mod':int(det),'radical_normalization':'x[499]=1; names 1..500','zero_names':[i+1 for i in np.where(x==0)[0].tolist()],'radical_first6_last2':list(map(int,x[:6]))+list(map(int,x[-2:])),'radical_sha256_u16le':sha256(x.astype('<u2').tobytes()).hexdigest(),'D_times_x_constant_mod':int(w[0]),'nonzero_diagonal':int(np.count_nonzero(A.diagonal()))}
r=[]; start=time.process_time()
for name,idh in sources:
    raw=(Path(sys.argv[1])/name).read_bytes();assert sha256(raw).hexdigest()==idh
    lines=raw.splitlines();n=int(lines[0].split()[0]);assert n==500
    rad=[]; audit=[]
    for k in range(2):
        A=np.asarray([[milli(x) for x in row.split()] for row in lines[n+1+k*n:n+1+(k+1)*n]],dtype=np.int64);assert A.shape==(n,n)
        v,t=check(A);rad.append(v);audit.append(t)
    x,y=rad; wedge=int((x[0]*y[1]-x[1]*y[0])%P)
    assert wedge
    r.append({'file':name,'sha256':idh,'prime':P,'tables':audit,'rS_rR_first_two_minor':wedge})
print(json.dumps({'graphs':r, 'process_s':time.process_time()-start},indent=2))
```
