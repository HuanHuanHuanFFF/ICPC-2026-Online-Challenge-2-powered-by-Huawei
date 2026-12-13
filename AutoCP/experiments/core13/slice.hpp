// Combine A and B by taking a consistent cut of a word of adjacent swaps.
// At most j swaps cross boundary j during left-to-right insertion.
namespace slice {
struct Node{short x,l,r,via;ll fee;double val;};
Node line[N][2*N];
int last[N];
void join(const Route &A,const Route &B){
    if(A.a==B.a)return;
    int pos0[N];
    for(int i=1;i<=n;++i){
        int x=A.a[i];pos0[x]=i;
        line[i][last[i]=0]={short(x),0,0,0,0,0};
    }
    for(int i=1;i<=n;++i){
        int t=B.a[i];
        for(int j=pos0[t]-1;j>=i;--j){
            auto a=line[j][last[j]],b=line[j+1][last[j+1]];
            int u=a.x;
            ++a.r;++b.l;
            a.fee+=len[t]*price[u]-len[u]*price[t];
            a.x=t;b.x=u;
            pos0[u]=j+1;
            line[j][++last[j]]=a;
            line[j+1][++last[j+1]]=b;
        }
    }
    double scale=1./max(1,A.quality),rate=1./budget;
    for(int i=1;i<=n;++i){
        int l=0;
        for(int j=0;j<=last[i];++j){
            auto &b=line[i][j];
            b.val=-INF;
            if(lo[b.x]>i||hi[b.x]<i)continue;
            while(l<=last[i-1]&&line[i-1][l].r<b.l)++l;
            for(int k=l;k<=last[i-1]&&line[i-1][k].r==b.l;++k){
                auto &a=line[i-1][k];
                Edge e=edge[a.x][b.x];
                double z=a.val+scale*e.gain-2.e-6*e.risk;
                if(z>b.val)b.val=z,b.via=k;
            }
            b.val-=b.fee*rate;
        }
    }
    int j=0;
    for(int k=1;k<=last[n];++k)if(line[n][k].val>line[n][j].val)j=k;
    Route s;
    for(int i=n;i;--i){
        auto &p=line[i][j];s.a[i]=p.x;j=p.via;
    }
    s.measure();
    record(s);
}
}
