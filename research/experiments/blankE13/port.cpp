#ifndef E13_PORT
#define E13_PORT
// E13: carry one directed port while building a large alternating circuit.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using U = uint64_t;
using Clock = chrono::steady_clock;
constexpr int N = 504;
using Perm = array<int,N>;
Clock::time_point t0;
double elapsed(){return chrono::duration<double>(Clock::now()-t0).count();}
double seconds;
int n,m,L0;
ll B, C0;
double Q, S[N][N], R[N][N];
int O[N], P[N], L[N], H[N];
vector<int> succ[N], pred[N];
// The input numbers are nonnegative and have at most three decimal places.
// Avoid repeated locale-aware floating point reads for the two dense matrices.
struct Reader{
    char data[65536];
    size_t ptr=0,length=0;
    int get(){
        if(ptr==length){
            ptr=0;
            length=fread(data,1,sizeof(data),stdin);
            if(!length)return 0;
        }
        return (unsigned char)data[ptr++];
    }
    int first(){
        int c;
        do{c=get();}while(c>0&&c<=32);
        return c;
    }
    ll integer(){
        ll r=0;
        for(int c=first();c>32;c=get())r=10*r+c-'0';
        return r;
    }
    double real(){
        int c=first(),v=0,d=1;
        for(;c>32 && c!='.';c=get())v=10*v+c-'0';
        if(c=='.')for(c=get();c>32;c=get())v=10*v+c-'0',d*=10;
        return double(v)/d;
    }
};
void read(){
    Reader in;
    n=in.integer();L0=in.integer();B=in.integer();
    for(int i=1;i<=n;i++){
        Q+=in.real();O[i]=in.integer();P[i]=in.integer();int r=in.integer();
        C0+=1LL*L0*P[i]+1LL*O[i]*r;
    }
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)S[i][j]=in.real();
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)R[i][j]=in.real();
    m=in.integer();
    for(int z=0;z<m;z++){
        int i=in.integer(),j=in.integer();
        succ[i].push_back(j);
        pred[j].push_back(i);
    }
    for(int i=1;i<=n;i++)L[i]=in.integer(),H[i]=in.integer();
}
struct Eval {
    ll cost=0;
    double gain=0, risk=0, f=-1e50;
};
Eval evaluate(const Perm& a){
    Eval e;
    Perm inv{};
    int t=0;
    e.cost=C0;
    for(int i=1;i<=n;i++){
        int x=a[i];
        if(x<1 || x>n || i<L[x] || i>H[x] || inv[x])return e;
        inv[x]=i;
        for(int y:pred[x])if(!inv[y])return e;
        e.cost+=1LL*t*P[x];
        t+=O[x];
        e.gain+=S[a[i-1]][x];
        e.risk+=R[a[i-1]][x];
    }
    if(e.cost<=B)e.f=log(max(1e-12,Q+e.gain))-double(e.cost)/B-.002*e.risk;
    return e;
}
U seed=20261300019ULL;
U rnd(){
    seed^=seed<<7;
    seed^=seed>>9;
    return seed;
}
float frnd(){return float(rnd()&0xffffff)/16777216;}
bool trace;
int env(const char* s,int def){return getenv(s)?atoi(getenv(s)):def;}
constexpr int KMAX=56;
int width, depth, K;
long long states, cand, legal;
int sweeps, ngood, maxchange;

// Every original edge is a port 0..n (0 is the extra node closing the path).
// A partial circuit has free outgoing port u and free incoming port v.
// In the tentative permutation these are held together by a virtual, unpaid edge.
struct State {
    int u,v;
    float profit;
    U key;
    bitset<N> used;
    Perm at,loc,so,sp;
    void rebuild(const Perm& original){
        loc[0]=0; so[0]=sp[0]=0;
        for(int i=1;i<=n;i++){
            int z=at[i];
            loc[z]=i;
            so[i]=so[i-1]+O[original[z]];
            sp[i]=sp[i-1]+P[original[z]];
        }
    }
    ll delta(int i,int j,int k)const{
        return 1LL*(so[k]-so[j])*(sp[j]-sp[i])-1LL*(so[j]-so[i])*(sp[k]-sp[j]);
    }
};
struct Next {
    int from,i,j,k,u,v,a,b;
    float profit,rank;
    U key;
};
struct Arc {
    float profit;
    int to;
};
struct Port {
    Arc out[KMAX],in[KMAX];
};
float D[N][N], g[N][N], pen[N][N];
U tag[N][N];
Port port[N];
Perm old;
int oldpos[N];
float unit, scale;

#ifndef RIBBON
void prepare(const Perm& a,const Eval& e,float bias){
    old=a;
    double W=Q+e.gain;
    unit=W/B;
    float mean=0;
    for(int i=0;i<=n;i++)oldpos[a[i]]=i;
    for(int i=0;i<=n;i++){
        int x=a[i];
        for(int j=0;j<=n;j++){
            int y=a[j+1];
            D[i][j]=100-S[x][y]+.002*W*R[x][y];
        }
        if(i && i<n)mean+=D[i][i];
    }
    mean/=max(1,n-1);
    scale=0;
    for(int i=1;i<n;i++)scale+=abs(D[i][i]-mean);
    scale=max(1.f,scale/n);
    // Subtract the sentinel's constant penalty (two incident arcs, whatever order).
    for(int i=0;i<=n;i++)D[i][n]=D[0][i]=mean;
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
        int x=a[i],y=a[j+1];
        g[i][j]=.5f*(D[i][i]+D[j][j])-D[i][j];
        int dz=i-j;
        float w=scale*bias*min(12.f,.00022f*dz*dz);
        if(x&&y&&(L[x]+1>H[y] || H[x]+1<L[y]))w+=1e6;
        if(x==y || i==j)w=1e8;
        pen[i][j]=w;
    }
    for(int i=0;i<=n;i++){
        auto fill=[&](bool out){
            pair<float,int> choices[N];
            for(int j=0;j<=n;j++){
                auto val=out?pen[i][j]-g[i][j]:pen[j][i]-g[j][i];
                choices[j]={val,j};
            }
            nth_element(choices,choices+K,choices+n+1);
            sort(choices,choices+K);
            for(int z=0;z<K;z++){
                int j=choices[z].second;
                (out?port[i].out:port[i].in)[z]={out?g[i][j]:g[j][i],j};
            }
        };
        fill(true); fill(false);
    }
}
#endif
bool feasible(const State& s,int i,int j,int k){
    for(int z=i+1;z<=j;z++){
        int x=old[s.at[z]];
        if(z+(k-j)>H[x])return false;
        for(int y:succ[x]){
            int q=s.loc[oldpos[y]];
            if(q>j && q<=k)return false;
        }
    }
    for(int z=j+1;z<=k;z++)if(z-(j-i)<L[old[s.at[z]]])return false;
    return true;
}
void copyrot(Perm& a,const State& s,int i,int j,int k){
    int* p=a.data();
    const int* q=s.at.data();
    memcpy(p,q,(i+1)*4);
    memcpy(p+i+1,q+j+1,(k-j)*4);
    memcpy(p+i+1+k-j,q+i+1,(j-i)*4);
    memcpy(p+k+1,q+k+1,(n-k)*4);
}
struct Result{
    Perm a{};
    Eval e{};
    int changed=0;
    float linear=0;
};
constexpr int T=1<<18;
U recent[T];
vector<State> A,C;
vector<Next> nxt;
int gapstamp[N][N],gen;
#ifndef RIBBON
Result explore(const Perm& start,const Eval& val,float bias,float noise){
    sweeps++;
    prepare(start,val,bias);
    if(trace>=1)fprintf(stderr,"epoch %d t=%.4f scale %.2f\n",sweeps,elapsed(),scale);
    A.resize(n+1);
    for(int i=0;i<=n;i++){
        State& s=A[i];
        s.u=s.v=i;
        s.profit=0;
        s.key=0;
        s.used.reset();
        s.used[i]=1;
        if(i==0){
            iota(s.at.begin(),s.at.end(),0);
            s.rebuild(old);
        }else{
            s.at=A[0].at;s.loc=A[0].loc;s.so=A[0].so;s.sp=A[0].sp;
        }
    }
    memset(recent,0,sizeof(recent));
    Result best;
    float top=-1e20f;
    for(int d=1;d<=depth;d++){
        nxt.clear();
        int w=width;
        float threshold=-100*scale;
        auto cmp=[](const Next& x,const Next& y){return x.rank>y.rank;};
        auto trim=[&](){
            if(int(nxt.size())<=2*w)return;
            nth_element(nxt.begin(),nxt.begin()+2*w,nxt.end(),cmp);
            threshold=nxt[2*w].rank;
            nxt.resize(2*w);
        };
        for(int id=0;id<(int)A.size();id++){
            if(!(id&63) && elapsed()>seconds)return best;
            states++;
            const State& s=A[id];
            int u=s.u,v=s.v;
            int p=s.loc[u];
            auto take=[&](int a,int b,int x,int y,float prof,U tags){
                int l=s.loc[a],r=s.loc[b];
                int i,j,k;
                if(p<l && l<r)i=p,j=l,k=r;
                else if(l<r && r<p)i=l,j=r,k=p;
                else if(r<p && p<l)i=r,j=p,k=l;
                else return;
                float q=s.profit+prof-unit*s.delta(i,j,k);
                float close=q+g[x][y];
                float rank=q;
                if(rank<=threshold && close<=top)return;
                if(noise>0)rank+=noise*scale*frnd();
                U key=s.key^tags;
                if(recent[key&(T-1)]==key)return;
                if(!feasible(s,i,j,k))return;
                recent[key&(T-1)]=key;
                if(close>top){
                    Perm at;
                    copyrot(at,s,i,j,k);
                    Perm sol{};
                    for(int z=1;z<=n;z++)sol[z]=old[at[z]];
                    Eval e=evaluate(sol);
                    if(e.f>best.e.f){
                        top=close;
                        best={sol,e,2*d+1,close};
                    }
                }
                if(rank<=threshold || d==depth)return;
                nxt.push_back({id,i,j,k,x,y,a,b,q,rank,key});
                if(int(nxt.size())>=4*w)trim();
            };
            // Pierce two uncut edges a,b; cyclic order around the virtual edge must
            // be (... u|v ... a|a ... b|b ...). Pay any two of the three new links.
            for(int h=0;h<K;h++){
                auto [pa,a]=port[u].out[h];
                if(s.used[a])continue;
                for(int z=0;z<K;z++){
                    auto [pb,b]=port[v].in[z];
                    if(!s.used[b])take(a,b,a,b,pa+pb,tag[u][a]^tag[b][v]);
                }
                if(d!=1)for(int z=0;z<K;z++){
                    auto [pb,b]=port[a].out[z];
                    if(!s.used[b])take(a,b,b,v,pa+pb,tag[u][a]^tag[a][b]);
                }
            }
            if(d!=1)for(int h=0;h<K;h++){
                auto [pb,b]=port[v].in[h];
                if(s.used[b])continue;
                for(int z=0;z<K;z++){
                    auto [pa,a]=port[b].in[z];
                    if(!s.used[a])take(a,b,u,a,pa+pb,tag[a][b]^tag[b][v]);
                }
            }
        }
        if(nxt.empty())break;
        trim();
        sort(nxt.begin(),nxt.end(),cmp);
        if(trace)fprintf(stderr,"  d %2d best %.2f lim %.2f open %.2f t=%.4f\n",d,top,threshold,nxt.front().profit,elapsed());
        C.resize(w);
        gen++;
        int count=0;
        for(auto &r:nxt){
            if(gapstamp[r.u][r.v]==gen)continue;
            gapstamp[r.u][r.v]=gen;
            auto& s=A[r.from];
            State& t=C[count++];
            t.u=r.u;t.v=r.v;
            t.profit=r.profit;
            t.key=r.key;
            t.used=s.used;
            t.used[r.a]=t.used[r.b]=1;
            copyrot(t.at,s,r.i,r.j,r.k);
            t.rebuild(old);
            if(count==w)break;
        }
        C.resize(count);
        swap(A,C);
    }
    return best;
}
int main(int argc,char** argv){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if(argc<3)return 1;
    read();
    Perm start{};
    ifstream in(argv[1]);
    for(int i=1;i<=n;i++)if(!(in>>start[i]))return 1;
    Eval first=evaluate(start);
    if(first.f<-1e40)return 2;
    seconds=atof(argv[2]);
    width=env("WW",400);
    depth=env("DEP",11);
    K=min({env("KK",17),KMAX,n});
    trace=env("TRACE",0);
    int epochs=env("EP",100000);
    t0=Clock::now();
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)tag[i][j]=rnd();
    Perm a=start;
    Eval e=first;
    int stall=0;
    while(elapsed()<seconds && sweeps<epochs && n>2){
        float bias=stall?.12f+frnd()*.75f:.33f;
        float noise=stall?.2f+frnd()*2:0;
        auto res=explore(a,e,bias,noise);
        if(res.e.f>e.f+1e-12){
            ngood++;stall=0;
            if(trace)fprintf(stderr,"profit %.3f, edges %d, dF %.5f\n",res.linear,res.changed,(res.e.f-e.f)*1000);
            a=res.a;e=res.e;
            maxchange=max(maxchange,res.changed);
        }else if(++stall>5)break;
    }
    fprintf(stderr,"t=%.4f epochs=%d states=%lld improvements=%d Kmax=%d dF=%.6f\n",elapsed(),sweeps,states,ngood,maxchange,(e.f-first.f)*1000);
    for(int i=1;i<=n;i++)cout<<a[i]<<(i==n?'\n':' ');
}
#endif
#endif
