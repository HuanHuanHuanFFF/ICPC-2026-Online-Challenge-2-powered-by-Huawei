// CF2291A. Experimental: precedence isotonicity and a free-fragment interleaver.
#include <bits/stdc++.h>
using namespace std;
using LL=long long;
using VI=vector<int>;
constexpr int N=512;
constexpr double INF=1e50;
int n,L[N],U[N];
LL l[N],w[N],fixedC,B;
double qs,gg[N][N],rr[N][N],tp[N],massw[N],z[N],theta[N],tot,scale;
vector<pair<int,int>> E;
bitset<N> pre[N],suc[N];
using Tim=chrono::steady_clock;
auto began=Tim::now();
double secs(){return chrono::duration<double>(Tim::now()-began).count();}
unsigned rnd=34254421;
inline unsigned rnum(){rnd^=rnd<<13;rnd^=rnd>>17;rnd^=rnd<<5;return rnd;}
inline int R(int k){return ((uint64_t)rnum()*(unsigned)k)>>32;}
double unif(){return (rnum()+.5)*0x1p-32;}
struct Score{
    double g=0,r=0;
    LL c=fixedC;
    double val() const{return log(max(1e-30,(qs+g)/max(qs+100*(n-1),1e-30)))-.002*r-double(c)/B;}
    double penal() const{return val()-max(0.,double(c-B)/B)*4.;}
};
Score score(const VI &a){
    Score s;
    LL left=0;
    for(int i=0;i<n;++i){
        int u=a[i];
        s.c+=left*w[u];
        left+=l[u];
        if(i+1<n)s.g+=gg[u][a[i+1]],s.r+=rr[u][a[i+1]];
    }
    return s;
}
double fastreal(){
    static char buf[65536];
    static int pos=0,end=0;
    auto next=[]()->int{
        if(pos==end)cin.read(buf,sizeof buf),end=cin.gcount(),pos=0;
        if(!end)return -1;
        return buf[pos++];
    };
    int a=next();
    while(a>=0&&a<=32)a=next();
    int x=0,b=1;
    while(a>='0'&&a<='9')x=x*10+a-'0',a=next();
    if(a=='.'){
        a=next();while(a>='0'&&a<='9')x=x*10+a-'0',a=next(),b*=10;
    }
    return x/double(b);
}
void init(){
    LL initial;
    cin>>n>>initial>>B;assert(n>0&&n<N);
    LL suml=0,sumw=0;
    for(int i=0;i<n;++i){
        LL v;double q;
        cin>>q>>l[i]>>w[i]>>v;
        qs+=q;suml+=l[i];sumw+=w[i];fixedC+=initial*w[i]+v*l[i];
    }
    scale=double(suml)*sumw/(2.*B);
    for(int i=0;i<n;++i){
        double a=l[i]/double(max(suml,1LL)),b=w[i]/double(max(sumw,1LL));
        massw[i]=max(a+b,1e-10);
        z[i]=theta[i]=(a-b)/massw[i];
    }
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)gg[i][j]=fastreal();
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)rr[i][j]=fastreal();
    int m=int(fastreal());
    while(m--){
        int x=int(fastreal())-1,y=int(fastreal())-1;
        E.emplace_back(x,y);pre[y][x]=1;
    }
    for(int i=0;i<n;++i)L[i]=int(fastreal())-1,U[i]=int(fastreal())-1;
    for(int t=0;t<4;t++){
        for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(pre[j][i])pre[j]|=pre[i];
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(pre[i][j])suc[j][i]=1;
        for(int i=0;i<n;++i){
            L[i]=max(L[i],int(pre[i].count()));U[i]=min(U[i],n-1-int(suc[i].count()));
            for(int j=0;j<n;++j)if(pre[i][j])L[i]=max(L[i],L[j]+1),U[j]=min(U[j],U[i]-1);
        }
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(U[j]<=L[i]&&i!=j)pre[i][j]=1;
    }
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(pre[i][j])suc[j][i]=1;
}
vector<double> flow;
void isotonic(){
    // Project z into the order cone, by Hildreth coordinate ascent.
    flow.resize(E.size());
    for(int t=0;t<256;++t){
        double err=0;
        for(int j=0;j<(int)E.size();j++){
            auto [x,y]=E[j];
            double a=1/massw[x],b=1/massw[y];
            double d=max(-flow[j],(theta[x]-theta[y])/(a+b));
            flow[j]+=d;
            theta[x]-=d*a;theta[y]+=d*b;err+=abs(d);
        }
        if(err<1e-9)break;
    }
}
VI seed(){
    // A deadline-tight prefix is a forced ideal; pick any released member.
    VI a;
    int cnt[N]{};
    bitset<N> used;
    for(int i=0;i<n;++i)++cnt[U[i]];
    for(int s=0;s<n;++s){
        int t=s,sum=cnt[t];
        while(t+1<n&&sum<t-s+1)sum+=cnt[++t];
        double key=INF;int p=-1;
        for(int i=0;i<n;++i)if(!used[i]&&U[i]<=t&&L[i]<=s&&(pre[i]&~used).none()){
            double k=theta[i]+1e-5*z[i];
            if(k<key)key=k,p=i;
        }
        if(p<0)abort();
        --cnt[U[p]];used[p]=true;a.push_back(p);
    }
    return a;
}
// Fixed chain 0,1,...h-1 with k free chains: exact subset-DP at the tangent of log quality.
struct Block {
    int x,y,head,tail,lo=0,hi=N;
    LL a=0,b=0;
    bitset<N> nodes,pred;
    int req=0,upto=0;
    Block()=default;
    Block(const VI &v,int i,int j):x(i),y(j),head(v[i]),tail(v[j-1]){
        for(int t=i;t<j;++t){
            int u=v[t];a+=l[u];b+=w[u];nodes[u]=1;pred|=pre[u];
            lo=max(lo,L[u]-t+i);hi=min(hi,U[u]-t+i);
        }
    }
};
constexpr int K=10,H=36;
double dp[H+1][1<<K][K+1];
int pa[H+1][1<<K][K+1];
struct Sums{LL a,b;int len;};
Sums sub[1<<K],spine[H+1];
Sums add(Sums p,Block b){return {p.a+b.a,p.b+b.b,p.len+b.y-b.x};}
int calls;
VI compose(const VI& v,Score s,int left,int right,VI cuts,int k, double jitter){
    int h=cuts.size()-1-k;
    Block b[K+H];
    const int m=k+h;
    unsigned free=0;int i1=0,i2=k;
    for(int j=0;j<m;++j){
        bool pick=R(m-j)<k-i1;
        b[pick?i1++:i2++]=Block(v,cuts[j],cuts[j+1]);
    }
    for(int i=0;i<m;++i)for(int j=0;j<m;++j)if(i!=j&&(b[i].pred&b[j].nodes).any()){
        if(j<k)b[i].req|=1<<j;
        else b[i].upto=max(b[i].upto,j-k+1);
    }
    for(int x=1;x<1<<k;++x)sub[x]=add(sub[x&(x-1)],b[__builtin_ctz(x)]);
    for(int x=1;x<=h;++x)spine[x]=add(spine[x-1],b[k+x-1]);
    double price[K+H+1][K+H+1],unit=1/max(1.,qs+s.g);
    double beta=(s.c>B?5.:1.)/B;
    for(int i=0;i<=m;++i)for(int j=0;j<=m;++j){
        int u=i<m?b[i].tail:left?v[left-1]:n,t=j<m?b[j].head:right<n?v[right]:n;
        price[i][j]=.002*rr[u][t]-unit*gg[u][t]+jitter*unif();
    }
    int full=(1<<k)-1;
    for(int t=0;t<=h;++t)for(int mask=0;mask<=full;++mask)fill(dp[t][mask],dp[t][mask]+k+1,INF);
    dp[0][0][k]=0;
    for(int t=0;t<=h;++t)for(int mask=0;mask<=full;++mask){
        int pos=left+spine[t].len+sub[mask].len;
        LL sum=spine[t].a+sub[mask].a;
        int todo=(full^mask)|((t<h)<<k);
        for(int zz=todo;zz;zz&=zz-1){
            int j=__builtin_ctz(zz),u=j==k?k+t:j;
            auto &f=b[u];
            if(pos<f.lo||pos>f.hi||t<f.upto||(f.req&~mask))continue;
            auto *d=dp[t][mask];
            int p=t?k+t-1:m;
            double best=d[k]+price[p][u];
            int pred=k;
            for(int z=mask;z;z&=z-1){
                int i=__builtin_ctz(z);
                double val=d[i]+price[i][u];
                if(val<best)best=val,pred=i;
            }
            int nt=t+(j==k),nx=mask|((1<<j)&full);
            dp[nt][nx][j]=best+beta*(sum*f.b);pa[nt][nx][j]=pred;
        }
    }
    double best=INF;
    int last=-1;
    for(int j=0;j<=k;++j){
        double c=dp[h][full][j]+price[j==k?k+h-1:j][m];
        if(c<best)best=c,last=j;
    }
    assert(last>=0);
    VI out=v;
    int at=right,t=h,mask=full;
    while(t||mask){
        int id=last==k?k+t-1:last,prev=pa[t][mask][last];
        auto &f=b[id];
        at-=f.y-f.x;
        copy(v.begin()+f.x,v.begin()+f.y,out.begin()+at);
        if(last==k)--t;else mask^=1<<last;
        last=prev;
    }
    ++calls;return out;
}
VI search(VI v,double end){
    auto s=score(v);VI best=v;
    double hi=s.penal(),start=secs();
    while(n>=5&&secs()<end){
        double stage=clamp((secs()-start)/(end-start),0.,1.);
        int k=min(n-1,5+R(4)),h=1+R(min(n-k,9)),m=h+k;
        int width=m+R(min(3*m,n-m+1));
        int left=R(n-width+1),right=left+width;
        VI cuts{left,right};
        for(int i=left+1,r=m-1;i<right;++i)if(R(right-i)<r)cuts.push_back(i),--r;
        sort(cuts.begin(),cuts.end());
        double T=.00005*pow(.02,stage)*450/n;
        auto a=compose(v,s,left,right,cuts,k,T*3);
        if(a!=v){
            auto b=score(a);
            if(b.penal()>=s.penal()+T*log(unif())){
                v=a;s=b;
                if(b.penal()>hi)best=v,hi=b.penal();
            }
        }
    }
    return best;
}
int main(int argc,char** argv){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    init();isotonic();
    auto a=seed();auto b=score(a);
    cerr<<fixed<<setprecision(6)<<"init "<<secs()<<" tc "<<b.c*1./B<<" s0 "<<exp(b.val())*100;
    if(argc>=3){
        ifstream f(argv[2]);for(int &u:a)f>>u,--u;
    }
    a=search(a,argc>=2?atof(argv[1]):1.);
    b=score(a);
    cerr<<" s "<<exp(b.val())*100<<" c "<<double(b.c)/B<<" dp "<<calls<<" time "<<secs()<<"\n";
    for(int i=0;i<n;++i)cout<<a[i]+1<<" \n"[i==n-1];
}
