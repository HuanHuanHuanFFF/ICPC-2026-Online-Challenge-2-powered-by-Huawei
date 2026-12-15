"""Transfer the early reference-order beam from V111 into V114. Thresholds use only precedence and scheduling pressure."""
from prepare import a,r,source
p=r/'main'
raw=source(111).read_text(encoding='utf8')
base=source(114).read_text(encoding='utf8')
def grab(x,y):return raw[raw.index(x):raw.index(y,raw.index(x))]
fragment='namespace Prefix {\n'+grab('using i64 =','using Clock =')+grab('constexpr int N','/** 使用包含输入时间')
fragment+='\ndouble cutoff;\ninline bool expired(){return seconds()>=cutoff;}\n'
fragment+=grab('inline u64 randomBits()', '/** 从标准输入')+grab('struct Edge {','/** 建立正反')
fragment+=r"""
void load(){
    n=routing::n;budget=B;fixedCost=c0;totalQuality=Q;
    Graph &g=graph[0],&r=graph[1];
    for(int i=1;i<=n;i++){
        g.o[i]=r.p[i]=O[i];g.p[i]=r.o[i]=P[i];
        g.lo[i]=L[i]; g.hi[i]=H[i]; r.lo[i]=n+1-H[i]; r.hi[i]=n+1-L[i];
        g.in[i]=r.out[i]=routing::in[i];g.out[i]=r.in[i]=routing::out[i];
        for(int j=1;j<=n;j++) g.edge[i][j]=r.edge[j][i]={S[i][j],R[i][j]};
        vertexSalt[i]=randomBits(); tailSalt[i]=randomBits();
    }
    prepareGraph(g);prepareGraph(r);
    for(int i=1;i<=n;i++){g.hi[i]=n+1-r.lo[i];r.hi[i]=n+1-g.lo[i];}
    preparePorts(0);preparePorts(1);
}
"""
fragment+=grab('struct Solution {','struct Decision {')
fragment+=r"""
// 当大部分任务有可比祖先而关键路径相对长时，提前决定跨链先后，
// 让原接缝搜索只需在这一费用起点上继续改善。按实际图形判定，不依赖测试编号。
void run(double end){
    if(routing::n<24 || routing::record<0 || seconds()+.12>end)return;
    int deep=0,linked=0,forks=0;
    for(int i=1;i<=routing::n;i++){
        deep=max(deep,int(before[i].count()));
        linked+=!routing::in[i].empty();
        forks+=routing::in[i].size()>1 || routing::out[i].size()>1;
    }
    if(deep<6 || linked*4<routing::n*3 || forks*5>routing::n)return;
    cutoff=min(end,seconds()+.32);
    load();
    Order origin{};
    for(int i=1;i<=n;i++)origin[i]=routing::cheap.a[i];
    evaluate(origin);
    for(int i=1;i<=n;i++)origin[i]=routing::best.a[i];
    evaluate(origin);
    for(int d=0;d<2;d++)densitySeed(d,true);
    for(int k=0;!expired()&&k<40;k++){
        Solution ref=k%3==2?best:cheapest,donor=best;
        globalSearch(ref,donor,k%2,clamp(16500/n,24,164),false,k<2?1.:.87+.55*uniform01(),k);
    }
    Route t{};
    for(int i=1;i<=n;i++)t.a[i]=best.a[i];
    t.count();
    if(legal(t) && t.c<=B)keep(t);
}
}
"""
out=base.replace('#include <algorithm>','#include <algorithm>\n#include <functional>\n#include <numeric>')
out=out.replace('/** 先确保费用可行',fragment+'\n/** 先确保费用可行')
out=out.replace('if(record>=0 && seconds()+.025<end)solve(end,false);','Prefix::run(end);\n            if(record>=0 && seconds()+.025<end)solve(end,false);')
out=out.replace('if(!(j&7) && seconds()>=end)return;','if(!(j&7) && seconds()>=end)break;')
target=p/'Graft.cpp'
target.write_text(out,encoding='utf8',newline='\n')
print(len(target.read_bytes()))
assert len(target.read_bytes())<65000

