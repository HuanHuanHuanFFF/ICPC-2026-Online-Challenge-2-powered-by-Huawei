// 调用两个原始 tree，显式绕过小规模 main 的穷举入口。
#include <bits/stdc++.h>
using namespace std;
#define CHECK
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
namespace original {
#include "../../solvers/CF2291A-Fusion-FourWay-Astra-V29.cpp"
}
namespace alternate {
#include "../../solvers/CF2291A-Pro-Arc-Codex-V104.cpp"
}
#pragma GCC diagnostic pop

// 两臂设置相同的 n、费用、起点、收益、随机数、根位置和展开上限。
int weights[20][20];
#define RUN(NS) { \
    using namespace NS; \
    seed=1234; n=sizeN; Q=(witness?100000:10000)*n; B=witness?700:1000;c0=witness?n:2*n;openWindows=n; \
    cur=Route{}; cheap.c=LLONG_MAX;record=-1; \
    for(int i=1;i<=n;i++){ \
        O[i]=!witness;P[i]=L[i]=1;H[i]=n;cur.a[i]=witness?order[i]:i; \
        for(int j=1;j<=n;j++)S[i][j]=weights[i][j]*1000; \
    } \
    cur.count();keep(cur);market(cur);price=slope; \
    if(!rep)for(float &z:noise)z=witness?0:-logf(-logf(min(uniform01(),.9999999f))); \
    radius=witness?12:n;band=thin=0;heat=0;credit=.95;seed=randomSeed; \
    tree(cut,depth); \
    assert(legal(best)); \
    int q=Q;for(int k=2;k<=n;k++)q+=S[best.a[k-1]][best.a[k]]; \
    assert(q==best.g && best.c==c0+(!witness)*n*(n-1)/2); \
    answer[ix++]=(q-Q)/1000; \
}

int main(){
    int order[]={0,2,7,3,4,1,6,5};
    bool witness=true;
    {
        // 网页 Pro 给出的固定输入，在本地原件和独立实现上重新调用。
        int a[7][7]={
            {0,76,83,85,8,91,43},{26,0,4,40,64,40,70},{84,78,0,96,10,63,68},
            {97,27,20,0,95,41,78},{68,38,27,42,0,68,71},{10,47,48,19,90,0,2},
            {34,68,56,52,15,67,0}};
        for(int i=0;i<7;i++)for(int j=0;j<7;j++)weights[i+1][j+1]=a[i][j];
        int sizeN=7,cut=5,depth=4,rep=0,randomSeed=123,ix=0,answer[2];
        RUN(original)
        RUN(alternate)
        cout<<"Pro example "<<answer[0]<<" -> "<<answer[1]<<"\n";
    }
    witness=false;
    mt19937 gen(290104);
    for(int sizeN:{7,12}){
        int w=0,l=0,t=0,deep=0,changed=0;
        for(int rep=0;rep<25000;rep++){
            int starting=50+gen()%46;
            for(int i=1;i<=sizeN;i++)for(int j=1;j<=sizeN;j++)
                weights[i][j]=(i==j?0:j==i+1?starting:int(gen()%101));
            int depth=16,cut=gen()%(sizeN+1),ix=0,answer[2];
            unsigned randomSeed=gen();
            RUN(original)
            RUN(alternate)
            deep+=original::active>1;
            changed+=original::active!=alternate::active;
            if(answer[1]==answer[0]){++t;continue;}
            bool improved=answer[1]>answer[0];
            if((improved?++w:++l)==1){
                cout<<sizeN<<" rep="<<rep<<" cut="<<cut<<" seed="<<randomSeed
                    <<" gain="<<answer[0]<<" -> "<<answer[1]<<"\n";
                for(int i=1;i<=sizeN;i++)
                    for(int j=1;j<=sizeN;j++)cout<<weights[i][j]<<(j==sizeN?'\n':' ');
            }
        }
        cout<<sizeN<<" W/T/L "<<w<<' '<<t<<' '<<l<<" expanded>=3 "<<deep<<" depth changes "<<changed<<"\n";
    }
}
