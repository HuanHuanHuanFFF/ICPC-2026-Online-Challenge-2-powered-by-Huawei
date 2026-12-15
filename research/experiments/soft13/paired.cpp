// Mechanism test: exact same incumbent, window, fragments, direction and
// beam width, resetting the incumbent before each decode and every trial.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main v5_unused
#include "../../solvers/CF2291A-Legacy-Start-Unknown-V5.cpp"
#undef main
#pragma GCC diagnostic pop
#include "stitch.inc"
double points(const Route &s) {
    return 100.*s.quality/max(1,qsum+100000*(n-1))*exp(-s.cost/double(budget)-2e-6*s.risk);
}
int main(int argc,char**argv) {
    assert(argc==3);
    readInput();prepare();
    ifstream f(argv[1]);
    Route init;
    for(int i=1;i<=n;i++){f>>init.a[i];assert(f);}
    init.measure();record(init);
    globalSearch::priceArcs();
    int trials=atoi(argv[2]);
    double raw=points(init);
    int wins[3]{},lead=0,loss=0,collide=0,extra=0;
    double gain[3]{};
    for(int iter=0;iter<trials;iter++){
        int m=min(n,16+rnd(19)),width=16+rnd(36);
        int len=min(n,m+(rnd(3)?rnd(2*m):0));
        int l=rnd(n-len+1)+1;
        int cuts[64];cuts[0]=l;cuts[m]=l+len;
        if(len==m) {
            for(int i=1;i<m;i++)cuts[i]=l+i;
        } else {
            bool used[N]{};
            auto score=[&](int t){return globalSearch::loss[init.a[t-1]][init.a[t]];};
            for(int i=1;i<m;i++){
                int t;
                do t=l+1+rnd(len-1);while(used[t]);
                for(int rep=0;rep<4;rep++){
                    int u=l+1+rnd(len-1);
                    if(!used[u] && score(u)>score(t))t=u;
                }
                used[t]=true;
            }
            for(int j=l+1,h=1;j<l+len;j++)if(used[j])cuts[h++]=j;
        }
        bool rev=rnd(2);
        uint64_t seq=seed;
        double score[3];
        for(int type=0;type<3;type++) {
            seed=seq;best=init;bestValue=init.value();
            soft::stitch::look=type!=0;
            soft::stitch::collisions=type==2;
            soft::stitch::decode(l,l+len-1,cuts,m,rev,width);
            score[type]=points(best)-raw;
            gain[type]+=score[type];wins[type]+=score[type]>1e-11;
            if(type==1 && relink::cap>1e-12) {
                // At the initial prefix, only count rows whose relaxed
                // cheapest choice survives the cap. Exclude current row 0.
                bool taken[64]{};int count=0;
                for(int i=1;i<=m;i++) {
                    int j=0;
                    if(relink::degree[i] && relink::moves[i][0].regret<relink::slack[i][0])
                        j=relink::moves[i][0].to;
                    if(!j && relink::slack[i][0]>=relink::cap)continue;
                    count+=taken[j];taken[j]=true;
                }
                collide+=count>0;extra+=count;
            }
        }
        lead+=score[1]>score[0]+1e-11;
        loss+=score[1]+1e-11<score[0];
    }
    cout<<fixed<<setprecision(12)<<trials<<'\t'<<collide<<'\t'<<extra<<'\t'<<lead<<'\t'<<loss;
    for(int type=0;type<3;type++)cout<<'\t'<<wins[type]<<'\t'<<gain[type];
    cout<<'\n';
}
