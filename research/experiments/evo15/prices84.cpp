#define main originalBeamMain
#include "../../solvers/CF2291A-Pro-Beam-Codex-V84.cpp"
#undef main
#include <cassert>
using namespace beam;

// 同样的剩余集合，只交换前两项。直接计算束搜索的排序值，绕过 n<=9 的穷举入口。
void probe(int x,int y){
    State s{};
    for(int v=1;v<=n;v++)if(v!=x){
        s.due[hi[v]]++;
        s.rows+=rowMax[v];s.cols+=colMax[v];s.riskLeft+=ports::maxRisk[v];
    }
    s.deg[x]=-1;
    int q=Q+gain(x,y),raw=min(s.cols-colMax[y],s.rows);
    ports::Bound prices;
    s.cost=floorCost;
    prices.collect(s,2);
    double ub=exp(prices.after(s,2,y,2,floorCost,q,raw));
    vector<int> rest={3,4,5};
    int opt=0,relax=0;
    do {
        int val=q,last=y;
        for(int v:rest)val+=gain(last,v),last=v;
        opt=max(opt,val);
    }while(next_permutation(rest.begin(),rest.end()));
    int rows[]={y,3,4,5},cols[]={0,3,4,5};
    do{
        bool ok=true;int sum=q;
        for(int i=0;i<4;i++){
            ok&=ports::possible(rows[i],cols[i]);
            sum+=gain(rows[i],cols[i]);
        }
        if(ok)relax=max(relax,sum);
    }while(next_permutation(cols,cols+4));
    assert(ub+1e-5>=opt);
    printf("%d%d %.1f %.1f %.1f %.1f\n",x,y,(q+raw)/1000.,ub/1000,relax/1000.,opt/1000.);
}
int main(){
    n=5;Q=10000;budget=100;floorCost=20;
    for(int i=1;i<=n;i++)lo[i]=i<=2?1:3,hi[i]=i<=2?2:5;
    for(int trial=0;trial<=1;trial++){
        for(int i=0;i<=n;i++){
            rowMax[i]=colMax[i]=ports::length[i]=ports::lastLength[i]=ports::maxRisk[i]=0;
            for(int j=0;j<=n;j++)edge[i][j]=0;
        }
        auto set=[](int x,int y,int g){
            edge[x][y]=(g*1000)<<10;
            rowMax[x]=max(rowMax[x],g*1000);colMax[y]=max(colMax[y],g*1000);
        };
        set(2,1,20);
        set(3,4,100);set(4,3,100);
        if(!trial){set(1,4,100);set(2,3,100);set(4,5,100);set(5,4,100);}
        else{set(1,5,100);set(2,3,90);set(4,5,90);}
        ports::prepare();probe(2,1);probe(1,2);
    }
}
