#define main contest_main
#include "../../../solvers/CF2291A-EvoX-Relay43-Astra-V45.cpp"
#undef main
// n<=11 保证活动环个数不超过 5。独立逐位置取两份父本任一任务后查合法性。
int main() {
    n=10;Q=1234;
    int valid=0,strict=0,over=0;
    for(int run=0;run<2000;run++) {
        Route a{},b{};
        for(int i=1;i<=n;i++) {
            in[i].clear();out[i].clear();
            O[i]=pick(60);P[i]=pick(60)+1;
            a.a[i]=b.a[i]=i;
            for(int j=1;j<=n;j++) S[i][j]=pick(100001),R[i][j]=pick(1001);
        }
        for(int i=1;i<=n;i++) swap(b.a[i],b.a[i+pick(n+1-i)]);
        a.count();b.count();
        for(int i=1;i<=n;i++) {
            L[i]=min(i,b.pos[i]);H[i]=max(i,b.pos[i]);
            for(int j=i+1;j<=n;j++) if(b.pos[i]<b.pos[j] && !pick(4))
                out[i].push_back(j),in[j].push_back(i);
        }
        cheap.c=LLONG_MAX;
        B=run&1?max(a.c,b.c):min(a.c,b.c);
        record=-1;
        keep(a);keep(b);
        double top=record,old=top;
        Route t=a;
        for(int s=0;s<(1<<n);s++) {
            for(int i=1;i<=n;i++) t.a[i]=(s>>(i-1)&1)?a.a[i]:b.a[i];
            t.count();
            if(!legal(t)) continue;
            if(t.c>B) {++over;continue;}
            ++valid;top=max(top,t.value());
        }
        mixCycles(a,b);
        if(record!=top || !legal(best))return 1;
        strict+=record>old;
    }
    cout<<"2000 cases, "<<valid<<" feasible assignments (duplicates counted), "
        <<over<<" above budget, "<<strict<<" strict gains\n";
}
