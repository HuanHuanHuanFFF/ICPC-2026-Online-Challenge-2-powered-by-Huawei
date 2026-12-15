// CF2291A development witness: exhaustive exchange test around an edit.
// Input as for the solver. Arguments are two saved permutations.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main v5_unused
#include "../../solvers/CF2291A-Legacy-Start-Unknown-V5.cpp"
#undef main
#pragma GCC diagnostic pop

struct Box { int dmin=-1000,dmax=1000,inside=0; };
Box spanBox[N][N];
int incoming[N][N];
double points(const Route& s) {
    return 100.*s.quality/max(1,qsum+100000*(n-1))*exp(-s.cost/double(budget)-2e-6*s.risk);
}
double old;
struct Scan {
    ll count=0,window=0,prec=0,bgt=0,improve=0;
    double high=-1e9;
    int cuts[4]{};
    void go(int l,int j,int k,int r) {
        ++count;
        auto &A=spanBox[l][j],&B=spanBox[k][r],&M=spanBox[j+1][k-1];
        int d=(r-k)-(j-l);
        if(r-j>A.dmax || l-k<B.dmin || d<M.dmin || d>M.dmax) {++window;return;}
        if(spanBox[l][r].inside!=A.inside+B.inside+M.inside){++prec;return;}
        const auto &a=cur.a;
        ll oa=sumLen[j]-sumLen[l-1],pa=sumPrice[j]-sumPrice[l-1];
        ll ob=sumLen[r]-sumLen[k-1],pb=sumPrice[r]-sumPrice[k-1];
        ll om=sumLen[k-1]-sumLen[j],pm=sumPrice[k-1]-sumPrice[j];
        ll cost=cur.cost+ob*(pa+pm)-pb*(oa+om)+om*pa-pm*oa;
        if(cost>budget){++bgt;return;}
        int q=cur.quality,risk=cur.risk;
        auto diff=[&](int x,int y,int u,int v){
            q+=edge[u][v].gain-edge[x][y].gain;
            risk+=edge[u][v].risk-edge[x][y].risk;
        };
        diff(a[l-1],a[l],a[l-1],a[k]);
        diff(a[r],a[r+1],a[j],a[r+1]);
        if(j+1==k)diff(a[j],a[k],a[r],a[l]);
        else{
            diff(a[j],a[j+1],a[r],a[j+1]);
            diff(a[k-1],a[k],a[k-1],a[l]);
        }
        double z=100.*q/max(1,qsum+100000*(n-1))*exp(-cost/double(budget)-2e-6*risk)-old;
        improve+=z>1e-12;
        if(z>high)high=z,cuts[0]=l,cuts[1]=j,cuts[2]=k,cuts[3]=r;
    }
    void show(const char *label){
        cout<<label<<" trials="<<count<<" window="<<window<<" dag="<<prec<<" budget="<<bgt
            <<" valid="<<(count-window-prec-bgt)<<" positive="<<improve<<" best="<<high<<" at";
        for(int x:cuts)cout<<' '<<x;
        cout<<'\n';
    }
};
int main(int argc,char **argv) {
    assert(argc==3);readInput();
    auto load=[](const char *file) {
        ifstream f(file);Route s;bool seen[N]{};
        for(int i=1;i<=n;i++) {
            int x;f>>x;
            assert(f && x>0 && x<=n && !seen[x] && lo[x]<=i && i<=hi[x]);
            for(int p:pred[x])assert(seen[p]);seen[x]=true;
            s.a[i]=x;
        }
        s.measure();assert(s.cost<=budget);
        return s;
    };
    cur=load(argv[1]);Route other=load(argv[2]);old=points(cur);refresh(1,n);
    int l=n+1,r=0,diff=0;
    for(int i=1;i<=n;i++)if(cur.a[i]!=other.a[i])l=min(l,i),r=i,++diff;
    cout<<fixed<<setprecision(12)<<argv[1]<<" -> "<<argv[2]<<" ["<<l<<","<<r<<"] changed="<<diff
        <<" points="<<old<<" -> "<<points(other)<<" gain="<<points(other)-old<<'\n';
    if(!diff)return 0;
    cout<<"Order in old 1-based positions:";
    for(int i=l;i<=r;){
        int j=i;
        while(j<r && pos[other.a[j+1]]==pos[other.a[j]]+1)++j;
        cout<<' '<<pos[other.a[i]];
        if(j>i)cout<<'-'<<pos[other.a[j]];
        i=j+1;
    }
    cout<<'\n';
    for(int i=1;i<=n;i++) {
        for(int y:pred[cur.a[i]])incoming[i][pos[y]]++;
        for(int t=i-1;t;t--)incoming[i][t]+=incoming[i][t+1];
    }
    for(int i=1;i<=n;i++)for(int j=i;j<=n;j++) {
        auto& b=spanBox[i][j]; b=spanBox[i][j-1];
        int x=cur.a[j];
        b.dmin=max(b.dmin,lo[x]-j);b.dmax=min(b.dmax,hi[x]-j);
        b.inside+=incoming[j][i];
    }
    Scan all,local;
    for(int i=1;i<n;i++)for(int j=i;j<n;j++)for(int v=j+1;v<=n;v++)all.go(i,j,j+1,v);
    all.show("global Adjacent");
    if(r-l<140) {
        for(int i=l;i<r;i++)for(int j=i;j<r;j++)for(int k=j+1;k<=r;k++)for(int v=k;v<=r;v++)
            local.go(i,j,k,v);
        local.show("edit AllBlocks");
    }
}
