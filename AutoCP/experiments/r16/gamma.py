"""R16 Q1. Verify the order-cost allocation for arbitrary zeroed forced pairs. Build direct constructive candidate."""
from prepare import source,a,r
import random,itertools,math
def verify():
    rng=random.Random(3861816)
    count=0
    for n in range(2,8):
        for trial in range(18):
            # Include zeros for forced pairs; large endpoints; arbitrary rather than rank-one orientation.
            d=[[0]*(n+1) for _ in range(n+1)]
            for i in range(1,n+1):
                for j in range(1,i):
                    x,y=(i,j) if rng.randrange(2) else (j,i)
                    if rng.randrange(3):d[x][y]=rng.randrange(500000001)
            def g(i,j):
                if not i:return sum(d[j])
                if not j:return sum(x[i] for x in d)
                return 2*d[i][j]+sum(min(d[h][i]+d[h][j],d[i][h]+d[j][h]) for h in range(1,n+1) if h!=i and h!=j)
            gamma=[[g(i,j) for j in range(n+1)] for i in range(n+1)]
            for seq in itertools.permutations(range(1,n+1)):
                x=L=t=cost=split=0
                for k,j in enumerate(seq):
                    delta=sum(d[j][h] for h in seq[k+1:])
                    gap=sum(d[j][h]+d[h][j] for h in seq[k+1:])
                    dx=gap-gamma[j][0]
                    x+=dx
                    assert x==sum(d[i][h] for i in seq[:k+1] for h in seq[k+1:])
                    l=2*x+2*delta-dx
                    residual=4*delta-gamma[t][j]-l+L
                    assert residual>=0 and (k or not residual)
                    cost+=delta
                    split+=gamma[t][j]+residual
                    t,L=j,l
                assert L==gamma[t][0] and split+gamma[t][0]==4*cost
                count+=1
    print(count,'permutations, exact integer accounting')
def build():
    src=source(93).read_text(encoding='utf8')
    def change(x,y):
        nonlocal src
        assert src.count(x)==1,x
        src=src.replace(x,y)
    change('// V93 · 缓存每一层存活的成员集合，在合流处重选历史。从空序列逐项构造。保留多份不同的前缀，每次计入它对所有剩余任务锁定的费用。','// Q1 · 两项相邻时，第三项只能在它们之前或之后。将这部分不可避免的顺序费用分到边上，按集合退回已计费用。')
    change('ll regret[N],gap[N],cost,uncertain;', 'll regret[N],gap[N],cost,uncertain,crossing;')
    change('inline double score(int i,int j,bool current){',"""// d(i,j) 是 i 在 j 前面超出该对最低费用的部分。若顺序已定，两向都记零。
// 始终存四倍弧价，避免取整。任一对任务最多各连两条弧，直接相邻时
// 两次第三方贡献改成一次双倍贡献，故所有弧费相加不超过实际多付费用。
ll fee4[N][N];
void allocate(){
    for(int i=1;i<=n;i++){
        for(int h=1;h<=n;h++){
            fee4[0][i]+=extra[h][i];
            fee4[i][0]+=extra[i][h];
        }
        for(int j=1;j<=n;j++)if(i!=j && possible(i,j)){
            ll total=2LL*extra[j][i];
            for(int h=1;h<=n;h++)if(h!=i && h!=j)
                total+=min(extra[i][h]+extra[j][h],extra[h][i]+extra[h][j]);
            fee4[i][j]=total;
        }
    }
}
inline double score(int i,int j,bool current){""")
    change('    // 已选前缀到所有剩余任务的费用都已计入下界，末点行不能再次扣费。','    // 当前端点与普通端点统一定价，前缀计费在 after 中单独冲回。')
    change('(current?0.:double(extra[j][i])/budget)','(.25*fee4[i][j]/budget)')
    change('    slope=1./max(1,Q+100000*(n-1));','    allocate();\n    slope=1./max(1,Q+100000*(n-1));')
    change('double bound=columns-price[j]+rows-first[j]-loss[j]+last;',"""// 前缀到剩余项的交叉费 X。选 j 后新增交叉费 dx，已提前支付
        // 的未来端口份额为 (2X + 2*delta + dx)/4。扣除后每一步余费都非负。
        ll dx=s.gap[j]-fee4[j][0];
        ll refund=2*s.crossing+2*s.regret[j]+dx;
        double bound=columns-price[j]+rows-first[j]-loss[j]+last+.25*refund/budget;""")
    change('t.cost+=t.regret[j];','t.crossing+=t.gap[j]-ports::fee4[j][0];\n            t.cost+=t.regret[j];')
    change('if(!j)return hi[i]==n;','if(!j)return hi[i]==n;')
    # Skip strict intermediate predecessors for candidate directed edges.
    change('bitset<N> direct[N];','bitset<N> direct[N],descendants[N];')
    change('return i!=j && !before[i][j] && lo[i]+1<=hi[j] && lo[j]<=hi[i]+1;', 'return i!=j && !before[i][j] && lo[i]+1<=hi[j] && lo[j]<=hi[i]+1 && (descendants[i]&before[j]).none();')
    change('    allocate();','    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(before[j][i])descendants[i].set(j);\n    allocate();')
    change('if(b[c].hash==h.hash && b[c].seq[k]==j)','if(b[c].hash==h.hash && b[c].seq[k]==j && a[h.parent].used==(b[c].used & ~bitset<N>().set(j)))')
    # Save diagnostic variant separating closure filtering from joint prices, under exactly the same work limit.
    (r/'main/Gamma.cpp').write_text(src,encoding='utf8',newline='\n')
    (r/'main/NoGamma.cpp').write_text(src.replace('    allocate();','').replace('+.25*refund/budget',''),encoding='utf8',newline='\n')
if __name__=='__main__':
    verify()
    build()
