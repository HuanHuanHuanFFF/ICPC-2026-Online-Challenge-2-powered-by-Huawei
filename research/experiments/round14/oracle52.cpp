// 小图逐项核验传递性、硬边和最小释放权。位置窗与评分另由整程序检验。
#define main contest_main
#include "../../solvers/CF2291A-Direct-Order-Codex-V52.cpp"
#undef main

int main(){
    using namespace Ideal;
    using namespace Ideal::Cut;
    mt19937 rnd(602913);
    int checks=0,changes=0;
    for(int r=0;r<3000;r++){
        int k=Ideal::m=3+rnd()%8;
        for(int i=0;i<k;i++){
            hard[i].reset();required[i].reset();
            for(int j=0;j<i;j++) {
                required[i].set(j);
                if(rnd()%8==0)hard[i]|=hard[j],hard[i].set(j);
            }
        }
        for(int z=0;z<8;z++){
            int s=rnd()%k,t=rnd()%k;
            if(s>t)swap(s,t);
            if(!required[t][s])continue;
            bool rev=rnd()%2;
            Set h,old[12],inc[12];
            h[s]=h[t]=1;
            for(int i=0;i<k;i++) {
                old[i]=required[i];
                if(required[i][s]&&required[t][i])h[i]=1;
                for(int j=0;j<k;j++)
                    if(i!=j&&!required[i][j]&&!required[j][i])inc[i].set(j);
            }
            auto weight=[&](int i,int j){
                if(!rev && i==s && j==t)return 0;
                if(hard[j][i])return Inf;
                return 1+int((inc[i]&inc[j]).count());
            };
            int optimum=Inf;
            for(int mask=0;mask<(1<<k);mask++){
                if(!(mask>>s&1)||(mask>>t&1))continue;
                int cost=0;
                for(int i=s;i<t;i++)if(h[i]&&(mask>>i&1))
                    for(int j=i+1;j<=t;j++)if(h[j]&&!(mask>>j&1)&&old[j][i])cost+=weight(i,j);
                optimum=min(optimum,cost);
            }
            bool ok=Ideal::Cut::open(rev?t:s,rev?s:t);
            assert(ok==(optimum>0&&optimum<Inf));
            int cost=0;
            for(int i=0;i<k;i++){
                assert((hard[i]&~required[i]).none());
                assert((required[i]&~old[i]).none());
                for(int j=0;j<i;j++){
                    if(required[i][j])assert((required[j]&~required[i]).none());
                    if(old[i][j]&&!required[i][j])cost+=weight(j,i);
                }
            }
            assert(cost==(ok?optimum:0));
            if(ok){
                assert(required[t][s]==!rev);
                for(int j=s+1;j<t;j++)assert(!required[t][j]||!required[j][s]);
            }
            checks++;changes+=ok;
        }
    }
    cout<<"checked "<<checks<<" successful "<<changes<<'\n';
}
