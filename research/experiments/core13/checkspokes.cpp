#define main old_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V10.cpp"
#undef main
#include "spokes.hpp"
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    cur=best;refresh(1,n);
    long long found=0,compared=0;
    for(int h=0;h<=n;++h){
        int k=6;
        bool forward[N]{},backward[N]{};
        for(int x:goodNext[cur.a[h]])if(pos[x]!=h+1&&--k>=0)forward[pos[x]-1]=true;
        k=6;
        for(int x:goodPrev[cur.a[h+1]])if(pos[x]!=h&&--k>=0)backward[pos[x]]=true;
        static int stamp[N][N];
        auto visit=[&](int p,int q,int r){
            assert(0<=p&&p<q&&q<r&&r<=n);
            int i=h==p?q:h==q?r:p,j=h==p?r:h==q?p:q;
            assert((p==h||q==h||r==h)&&(forward[i]||backward[j]));
            assert(defect::permits(p,q,r));
            ++found;stamp[i][j]=h+1;
        };
        spokes<false>(h,6,0,visit);
        spokes<true>(h,6,0,visit);
        auto ref=[&](int p,int q,int r){
            int i=h==p?q:h==q?r:p,j=h==p?r:h==q?p:q;
            if(forward[i]||backward[j]){
                assert(stamp[i][j]==h+1);
                ++compared;
            }
        };
        defect::neighbors(h,n,ref);
    }
    cout<<found<<" with duplicates; "<<compared<<" expected\n";
}
