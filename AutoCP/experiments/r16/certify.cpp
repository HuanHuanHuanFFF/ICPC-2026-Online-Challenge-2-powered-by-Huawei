// 独立复核三条链可任意穿插、其余任务保持参考顺序时的对数切线上界。
#include <bits/stdc++.h>
using namespace std;
using I=__int128_t;
using ll=long long;
constexpr int N=501;
const I low=-(I(1)<<115);
struct Row{I v[4];};
int n,o[N],p[N],s[N][N],e[N][N],par[N];
ll B;
I weight[N][N],unit[N];
int head(int i){return par[i]==i?i:par[i]=head(par[i]);}
int readm(){double x;cin>>x;return llround(x*1000);}
I solve(const array<vector<int>,4> &t){
    int nx[4],sz=1;
    vector<int> pref[4];
    for(int j=3;j>=0;--j){
        nx[j]=t[j].size();
        assert(t[j][0]==0);
        pref[j].resize(nx[j]);
        for(int i=1;i<nx[j];i++)pref[j][i]=pref[j][i-1]+o[t[j][i]];
        if(j)sz*=nx[j];
    }
    vector<Row> dp(sz);
    int stride[4]={0,nx[2]*nx[3],nx[3],1};
    for(int a=0;a<nx[0];a++)for(int b=0;b<nx[1];b++)
    for(int c=0;c<nx[2];c++)for(int d=0;d<nx[3];d++){
        int z=(b*nx[2]+c)*nx[3]+d;
        if(!(a+b+c+d)){dp[0]={{0,0,0,0}};continue;}
        int x[4]={a,b,c,d},last[4]={t[0][a],t[1][b],t[2][c],t[3][d]};
        int total=pref[0][a]+pref[1][b]+pref[2][c]+pref[3][d];
        Row row;
        for(int k=0;k<4;k++){
            if(!x[k]){row.v[k]=low;continue;}
            int y=last[k],old=last[k];
            last[k]=t[k][x[k]-1];
            const Row& from=dp[z-stride[k]];
            I l=max(from.v[0]+weight[last[0]][y],from.v[1]+weight[last[1]][y]);
            I r=max(from.v[2]+weight[last[2]][y],from.v[3]+weight[last[3]][y]);
            row.v[k]=max(l,r)-unit[y]*(total-o[y]);
            last[k]=old;
        }
        dp[z]=row;
    }
    return *max_element(begin(dp.back().v),end(dp.back().v));
}
int main(int argc,char **argv){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    int start,m;cin>>n>>start>>B;
    ll g0=0;
    for(int i=1,q;i<=n;i++){
        g0+=readm();cin>>o[i]>>p[i]>>q;par[i]=i;
    }
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)s[i][j]=readm();
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)e[i][j]=readm();
    assert(argc==2&&n>=1&&n<N);
    ifstream in(argv[1]);int at[N]={},order[N]={};
    for(int i=1;i<=n;i++){
        int x;in>>x;assert(x>=1&&x<=n&&!at[x]);at[x]=i;order[i]=x;
        g0+=s[order[i-1]][x];
    }
    assert(g0>0);
    cin>>m;
    bool link[N][N]={};
    for(int j=0,a,b;j<m;j++){
        cin>>a>>b;assert(at[a]<at[b]);link[a][b]=1;
        par[head(a)]=head(b);
    }
    for(int i=1,l,h;i<=n;i++){cin>>l>>h;assert(l==1&&h==n);}
    int groups=0,seen[N]={},id[N]={},tail[N]={},prev=0,total=0;
    I root=0;
    for(int i=1;i<=n;i++){
        int y=order[i],r=head(y);
        if(!seen[r])seen[r]=++groups;
        id[y]=seen[r];
        if(tail[r])assert(link[tail[r]][y]);
        tail[r]=y;
        unit[y]=I(500000)*g0*p[y];
        for(int j=1;j<=n;j++)weight[j][y]=I(B)*(500000LL*s[j][y]-g0*e[j][y]);
        root+=weight[prev][y]-unit[y]*total;
        total+=o[y];prev=y;
    }
    assert(groups==12);
    cout<<"a,b,c,cells,gap_zero,log_gain_bound\n";
    for(int u=1;u<=groups;u++)for(int v=u+1;v<=groups;v++)for(int k=v+1;k<=groups;k++){
        array<vector<int>,4> paths;
        for(auto &t:paths)t.push_back(0);
        for(int i=1;i<=n;i++){
            int y=order[i];paths[id[y]==u?1:id[y]==v?2:id[y]==k?3:0].push_back(y);
        }
        I top=solve(paths);
        assert(top>=root);
        uint64_t cells=1;for(auto&t:paths)cells*=t.size();
        cout<<u<<','<<v<<','<<k<<','<<cells<<','<<(top==root)<<','<<setprecision(16)<<double(top-root)/500000/B/g0<<endl;
    }
}
