// Compile this translation unit only. Experimental kernels can also be built separately.
#define PORTFOLIO
#include "ribbon.cpp"
#include "flow.cpp"

double movableFraction(const Perm& a){
    Perm idx{};
    for(int i=1;i<=n;i++)idx[a[i]]=i;
    int span=0;
    for(int x=1;x<=n;x++){
        int left=L[x],right=H[x];
        for(int y:pred[x])left=max(left,idx[y]+1);
        for(int y:succ[x])right=min(right,idx[y]-1);
        span+=right-left+1;
    }
    return double(span)/(n*n);
}

int main(int argc,char** argv){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    if(argc<3)return 1;
    read();
    Perm a{};
    ifstream start(argv[1]);
    for(int j=1;j<=n;j++)if(!(start>>a[j]))return 1;
    Eval first=evaluate(a);
    if(first.f<-1e30)return 2;
    seconds=max(0.,atof(argv[2]));
    t0=Clock::now();
    double mobility=movableFraction(a);
    int useRibbon=env("E13_RIBBON",mobility>.48);
    if(env("TRACE",0))fprintf(stderr,"movable %.5f\n",mobility);
    Perm result=useRibbon ? runRibbon(a) : runFlow(a);
    if(evaluate(result).f<first.f)result=a;
    for(int i=1;i<=n;i++)cout<<result[i]<<(i==n?'\n':' ');
}
