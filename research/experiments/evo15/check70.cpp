#define main routeSolverMain
#define CHECK
#include "../../solvers/CF2291A-Fusion-EvoX-Codex-V70.cpp"
#undef main
#include <cassert>

// 两个窗口内各两项，可行顺序均不改变第三、四项。
// 左侧交换增加费用 10，右侧交换降低费用 10 却损失 10 点相邻收益。
// 单次都不该接受；成对交换后恰好不超预算，相邻收益提高 10。
int main(){
    n=6; B=6156; c0=6006; Q=300000;
    for(int i=1;i<=n;i++){
        best.a[i]=i;
        L[i]=H[i]=i;
        P[i]=10;
    }
    L[2]=1;H[1]=2;
    L[6]=5;H[5]=6;
    O[1]=O[6]=1;O[2]=O[5]=2;
    S[2][1]=20000;S[5][6]=10000;
    best.count();record=best.value();
    assert(legal(best) && best.c==B);
    Route x=best,y=best;
    Move{0,1,1,2}.play(x);Move{4,5,5,6}.play(y);
    assert(x.c==B+10 && x.value()>record);
    assert(y.c==B-10 && y.value()<record);
    Trade::polish(1000);
    assert(legal(best) && best.c==B && best.g==320000);
    for(int i=1;i<=6;i++)printf("%d%c",best.a[i],i==6?'\n':' ');
}
