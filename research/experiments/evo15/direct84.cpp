#define main routeMain
#ifndef DIRECT
#include "../../solvers/CF2291A-Pro-Beam-Codex-V84.cpp"
#else
#include "../../solvers/CF2291A-Pro-Beam-Codex-V84.2.cpp"
#endif
#undef main
#include <iostream>

// 五个任务，依赖 1 -> 2 -> 3。已执行 4，正要执行 1。
// 若下一项误把 3 也当成立即可用，就会计入不可能出现的 1->3 高收益。
int main(){
    using namespace beam;
    n=5;Q=10000;budget=100;floorCost=20;
    out[1]={2};out[2]={3};
    before[2].set(1);before[3].set(1);before[3].set(2);
    for(int i=1;i<=5;i++)lo[i]=1,hi[i]=5;
    lo[2]=2;lo[3]=3;hi[1]=3;hi[2]=4;
    edge[1][3]=100000<<10;rowMax[1]=100000;colMax[3]=100000;
    ports::prepare();
    State s{};
    s.seq[1]=4;s.deg[4]=-1;s.deg[2]=s.deg[3]=1;
    s.cost=20;s.due[3]=1;s.due[4]=1;s.due[5]=2;
    ports::Bound b;b.collect(s,2);
    double value=exp(b.after(s,2,1,5,20,10000,100000));
    cout.precision(12);cout<<value/1000<<" vs real "<<10<<"\n";
    return fabs(value-10000)>1e-9/ports::slope+1e-6; // 包络含 1e-9 的舍入余量
}

