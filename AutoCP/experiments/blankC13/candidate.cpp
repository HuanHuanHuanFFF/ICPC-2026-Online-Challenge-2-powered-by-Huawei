// CF2291A / C13. Search on legal packet moves, alternating cut circuits
// and matching-bounded subset beams. Internal slots: 0..n-1. Job IDs: 1..n.
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;

using i64 = long long;
using u32 = uint32_t;
using u64 = uint64_t;
using RealClock = chrono::steady_clock;
const auto epoch = RealClock::now();
inline double seconds(){ return chrono::duration<double>(RealClock::now()-epoch).count(); }
double deadline=4.68;
int ablate=0;  // LOCAL: skip circuits (1), skip packet beams (2), isolate price solver (4).

namespace Reader {
    char buf[65536]; int p=0, sz=0;
    int ch(){
        if(p==sz){
            sz=int(fread(buf,1,sizeof(buf),stdin)); p=0;
            if(!sz)return -1;
        }
        return buf[p++];
    }
    i64 num(){
        int c; do c=ch();while(c<=32&&c>=0);
        i64 x=0;
        while('0'<=c&&c<='9'){x=x*10+c-'0';c=ch();}
        return x;
    }
    int scaled(){
        int c; do c=ch();while(c<=32&&c>=0);
        if(c=='+'||c=='-')c=ch();
        int x=0,k=3;
        bool fractional=false;
        while(c=='.'||('0'<=c&&c<='9')){
            if(c=='.')fractional=true;
            else{
                k-=fractional;
                if(x<1000000)x=x*10+c-'0';
                else ++k;
            }
            c=ch();
        }
        if(c=='e'||c=='E'){
            c=ch();bool neg=c=='-';
            if(c=='-'||c=='+')c=ch();
            int d=0;
            while('0'<=c&&c<='9'){d=min(12,d*10+c-'0');c=ch();}
            if(neg)k-=d;else k+=d;
        }
        while(k<0){x/=10;++k;}
        while(k-->0)x*=10;
        return x;
    }
}

struct Dice {
    u64 state=0xbf12a836177b3a5dull;
    inline u32 next(){
        state^=state<<7; state^=state>>9;
        return u32(state);
    }
    inline int operator()(int n){ return int((u64(next())*u32(n))>>32); }
    inline double uniform(){ return (next()+0.5)*(1./4294967296.); }
} rng;

constexpr int N=512;
using Path=array<int,N>;
int n,m,Q,D;
i64 initial,B,basecost;
int vol[N],price[N],L[N],R[N];
vector<int> pred[N],succ[N],top;
bitset<N> before[N],after[N];
// Four edge values can be added in parallel. The zero node pads both endpoints.
u32 E[N][N];
inline int gain(u32 e){return e>>12;}
inline int risk(u32 e){return e&4095;}
double edgeSD,avgW;
float expo[8192],gumbel[8192];
inline double exponential(){
    u32 x=rng.next();
    return (x>>19)?expo[x>>19]:-log((x+.5)/4294967296.);
}
bool uniquePath;

void read(){
    using namespace Reader;
    n=num();initial=num();B=num();
    for(int i=1;i<=n;i++){
        Q+=scaled();vol[i]=num();price[i]=num();
        basecost+=vol[i]*num()+price[i]*initial;
    }
    D=Q+100000*(n-1);
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)E[i][j]=u32(scaled())<<12;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)E[i][j]|=scaled();
    int edges=num();
    for(int h=0;h<edges;h++){
        int i=num(),j=num();
        if(after[i][j])continue;
        after[i].set(j);++m;
        succ[i].push_back(j);
        pred[j].push_back(i);
    }
    for(int i=1;i<=n;i++){L[i]=int(num())-1;R[i]=int(num())-1;}
}

void prepare(){
    int cnt[N]={};
    for(int i=1;i<=n;i++){
        cnt[i]=int(pred[i].size());
        if(!cnt[i])top.push_back(i);
    }
    int tmp[N];
    for(int h=0;h<n;h++){
        int i=top[h],k=0;
        for(int j:pred[i]){before[i]|=before[j];before[i].set(j);}
        for(int j=1;j<=n;j++)if(before[i][j])tmp[k++]=L[j];
        sort(tmp,tmp+k);
        for(int j=0;j<k;j++)L[i]=max(L[i],tmp[j]+k-j);
        for(int j:succ[i])if(!--cnt[j])top.push_back(j);
    }
    for(int h=n-1;h>=0;h--){
        int i=top[h],k=0;
        for(int j:succ[i]){after[i]|=after[j];after[i].set(j);}
        for(int j=1;j<=n;j++)if(after[i][j])tmp[k++]=R[j];
        sort(tmp,tmp+k);
        for(int j=0;j<k;j++)R[i]=min(R[i],tmp[j]-1-j);
        avgW+=R[i]-L[i]+1;
    }
    avgW/=n;
    double upper=0;
    for(int i=1;i<=n;i++){
        int peak=0;
        for(int j=1;j<=n;j++)if(i!=j)peak=max(peak,gain(E[i][j]));
        upper+=peak*.001;
    }
    double T=(Q*0.001+min(90.*(n-1),upper))*.002;
    for(int i=1;i<=n;i++){
        int k=0;
        double s=0,ss=0;
        for(int j=1;j<=n;j++)if(j!=i&&!before[i][j]&&L[i]+1<=R[j]&&R[i]+1>=L[j]){
            u32 e=E[i][j];
            double w=(gain(e)-risk(e)*T)*0.001;
            s+=w;ss+=w*w;
            ++k;
        }
        if(k)edgeSD+=sqrt(max(0.,ss/k-s*s/(k*k)));
    }
    edgeSD=max(.1,edgeSD/n);
    for(int i=0;i<8192;i++){
        double x=-log((i+0.5)/8192.);
        expo[i]=float(x);
        gumbel[i]=float(-log(x));
    }
}

struct Value {
    i64 c=0;
    int g=0,r=0;
    double T()const{return (Q+g)*0.001;}
    double logp()const{
        return log(max(1.e-50,T())) - double(c)/B - 0.000002*r;
    }
    double points()const{
        return (D?100.*(Q+g)/D:100.)*exp(-double(c)/B-0.000002*r);
    }
};
Value evaluate(const Path& a,bool verify=false){
    Value w{basecost,0,0};
    int sum=0,last=0;
    bool used[N]={};
    for(int j=0;j<n;j++){
        int i=a[j];
        if(verify){
            assert(1<=i&&i<=n&&L[i]<=j&&j<=R[i]&&!used[i]);
            for(int y:pred[i]){assert(used[y]);}
            used[i]=true;
        }
        w.c+=i64(sum)*price[i];sum+=vol[i];
        w.g+=gain(E[last][i]);w.r+=risk(E[last][i]);last=i;
    }
    return w;
}
struct Record {
    Value v{1LL<<61}; Path a{};
    double score=-1e100;
    bool update(Value x,const Path& path){
        if(x.c>B&&x.c>=v.c)return false;
        double f=x.logp();
        if(v.c<=B&&f<=score+1.e-14)return false;
        v=x;score=f;a=path;
        return true;
    }
} best;

// Near-zero quality makes the logarithmic tangent ill-conditioned on very
// small paths. Evaluate all feasible leaves there, with no surrogate.
void tiny(Path& a,int t,u32 mask,int sum,int prev,Value v){
    if(t==n){best.update(v,a);return;}
    for(int i=1;i<=n;i++)if(!(mask>>i&1)&&L[i]<=t&&t<=R[i]){
        bool ok=true;
        for(int j:pred[i])if(!(mask>>j&1)){ok=false;break;}
        if(!ok)continue;
        i64 c=v.c+i64(sum)*price[i];
        if(c>B)continue;
        a[t]=i;
        u32 e=E[prev][i];
        tiny(a,t+1,mask|(1u<<i),sum+vol[i],i,{c,v.g+gain(e),v.r+risk(e)});
    }
}

// With intervals clipped to the remaining time slots, removing a slot only
// tightens Hall's inequalities on prefixes. Pick within the first tight prefix.
Path seed(int variant){
    int in[N]={},due[N]={};
    double key[N]={};
    for(int i:top){
        in[i]=pred[i].size();
        due[R[i]]++;
        key[i]=double(price[i])/(price[i]+0.2*vol[i]);
    }
    if(variant==1||variant==2){
        for(int h=n-1;h>=0;h--){
            int i=top[h];
            double w=1;
            for(int j:succ[i])if(key[j]>key[i]){
                double z=1./pred[j].size();
                key[i]+=(key[j]-key[i])*z/(w+z);
                w+=z;
            }
        }
    }
    Path a{};
    uniquePath=true;
    for(int h=0;h<n;h++){
        int cap=h,slack=0;
        while((slack+=1-due[cap])>0)++cap;
        double mx=-1e100; int v=-1,num=0;
        for(int i:top)if(in[i]==0&&L[i]<=h&&R[i]<=cap){
            ++num;
            double w=key[i];
            if(variant==1){
                u32 e=E[h?a[h-1]:0][i];
                w+=(gain(e)-risk(e)*(Q*0.001+80*(n-1))*0.002)*1.e-5;
            }
            if(variant==3)w=-i;
            if(variant==4)w=-(L[i]+R[i]);
            if(variant==5)w=key[i]+1./(R[i]-h+1.);
            if(w>mx){mx=w;v=i;}
        }
        if(num>1)uniquePath=false;
        assert(v>=1);
        in[v]=-1;due[R[v]]--;
        a[h]=v;
        for(int j:succ[v])in[j]--;
    }
    return a;
}

// For hard budgets, price each unscheduled vertex together with its entire
// unscheduled predecessor ideal. Pick a dense ideal, then shrink it to an
// available source. This also notices very profitable tasks behind a gate.
Path groupedPrice(){
    bitset<N> ready;
    int due[N]={},in[N]={};
    i64 p[N]={},v[N]={};
    for(int i:top){
        in[i]=int(pred[i].size());++due[R[i]];
        for(int j:top)if(before[i][j]||j==i){p[i]+=price[j];v[i]+=vol[j];}
    }
    Path a{};
    for(int h=0;h<n;h++){
        int cap=h,slack=0;
        while((slack+=1-due[cap])>0)++cap;
        for(int i:top)ready[i]=!in[i]&&L[i]<=h&&R[i]<=cap;
        int pick=0;
        for(int i:top)if((ready[i]||(ready&before[i]).any())&&(!pick||p[i]*v[pick]>p[pick]*v[i]))pick=i;
        if(!ready[pick]){
            ready&=before[pick];pick=0;
            for(int i:top)if(ready[i]&&(!pick||p[i]*v[pick]>p[pick]*v[i]))pick=i;
        }
        assert(pick);a[h]=pick;in[pick]=-1;--due[R[pick]];
        for(int i:succ[pick])--in[i];
        for(int i:top)if(after[pick][i]){p[i]-=price[pick];v[i]-=vol[pick];}
    }
    return a;
}

// Infeasible-budget fallback. For a fixed completed set, a cheaper prefix
// dominates every dearer one for cost minimization, independent of last ID.
// Small instances can therefore use exact subset DP.
void exactPrice(){
    int states=1<<n;
    vector<i64> dp(states,B+1);
    vector<int> output(states);
    vector<unsigned char> last(states);
    int req[N]={};
    for(int i:top)for(int j:pred[i])req[i]|=1<<(j-1);
    dp[0]=basecost;
    for(int s=0;s<states;s++){
        if(s){
            int j=1+countr_zero(unsigned(s));
            output[s]=output[s&(s-1)]+vol[j];
        }
        if(dp[s]>B)continue;
        int h=popcount(unsigned(s));
        for(unsigned z=(states-1)^s;z;z&=z-1){
            int j=1+countr_zero(z);
            if((req[j]&~s)||L[j]>h||R[j]<h)continue;
            i64 c=dp[s]+i64(output[s])*price[j];
            int a=s|(1<<(j-1));
            if(c<dp[a]){dp[a]=c;last[a]=j;}
        }
    }
    int s=states-1;
    if(dp[s]>B)return;
    Path a{};
    for(int h=n-1;h>=0;--h){a[h]=last[s];s^=1<<(a[h]-1);}
    Value x=evaluate(a,true);
    assert(x.c==dp.back());
    best.update(x,a);
}

// The same idea at large n. A state's bound is its prefix followed by
// the Smith-sorted remainder. Selecting i now charges exactly the inversions
// against cheaper remaining tasks; evaluate all children in one scan.
void priceBeam(double stop){
    static constexpr int W=88;
    struct State {bitset<N> used; i64 bound; u64 hash;};
    struct Choice {i64 bound; u64 hash; int from,job;};
    vector<State> now(W),next(W);
    vector<Choice> choices(W*n);
    vector<int> slots(1<<17,-1);
    vector<array<pair<int,int>,W>> trace(n);
    u64 tag[N];
    Dice privateRng;
    vector<int> smith=top;
    sort(smith.begin(),smith.end(),[](int i,int j){
        return i64(vol[i])*price[j]<i64(vol[j])*price[i];
    });
    now[0]={bitset<N>{},basecost,0};
    int out=0;
    for(int i:smith){
        tag[i]=u64(privateRng.next())<<32;
        tag[i]|=privateRng.next();
        now[0].bound+=i64(out)*price[i];out+=vol[i];
    }
    int count=1;
    for(int h=0;h<n;h++){
        if(seconds()>=stop)return;
        int size=0;
        for(int b=0;b<count;b++){
            const auto& state=now[b];
            int due[N]={};
            for(int i:smith)if(!state.used[i])due[R[i]]++;
            int cut=h,slack=0;
            while((slack+=1-due[cut])>0)++cut;
            int o=0,p=0;
            for(int i:smith)if(!state.used[i]){
                if(L[i]<=h&&R[i]<=cut&&(before[i]&~state.used).none()){
                    i64 val=state.bound+i64(vol[i])*p-i64(price[i])*o;
                    u64 key=state.hash^tag[i];
                    int& entry=slots[key>>47];
                    if(entry<0||choices[entry].hash!=key)entry=size++;
                    else if(choices[entry].bound<=val){
                        p+=price[i];o+=vol[i];continue;
                    }
                    choices[entry]={val,key,b,i};
                }
                p+=price[i];o+=vol[i];
            }
        }
        for(int i=0;i<size;i++)slots[choices[i].hash>>47]=-1;
        if(!size)return;
        count=min(size,W);
        if(count<size)nth_element(choices.begin(),choices.begin()+count,choices.begin()+size,
            [](const auto& x,const auto& y){return x.bound<y.bound;});
        for(int i=0;i<count;i++){
            auto [c,key,b,j]=choices[i];
            trace[h][i]={b,j};
            next[i]={now[b].used,c,key};next[i].used.set(j);
        }
        now.swap(next);
    }
    int at=0;
    for(int i=1;i<count;i++)if(now[i].bound<now[at].bound)at=i;
    [[maybe_unused]] const auto low=now[at].bound;
    Path a{};
    for(int h=n-1;h>=0;h--){
        auto [b,j]=trace[h][at];
        a[h]=j;at=b;
    }
    Value v=evaluate(a,true);
    assert(v.c==low);
#ifdef LOCAL
    fprintf(stderr,"price %.4f C=%lld ratio=%.8f\n",seconds(),v.c,double(v.c)/B);
#endif
    best.update(v,a);
}

struct Search {
    Path a;
    int pos[N],V[N],P[N],tail[N];
    u32 old[N];
    Value v;
    int cap;
    u64 tries=0,ok=0,changed=0;
    double scale,gamma,temp,pen;
    bool costOnly;
    float light[N][N],lightOld[N];
    double lightScale=0;
    void refresh(){
        lightScale=scale;
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)
            light[i][j]=float(.001*gain(E[i][j])-.000002*lightScale*risk(E[i][j]));
        for(int i=0;i<=n;i++)lightOld[i]=light[tail[i]][a[i]];
    }

    void set(int l,int r){
        for(int i=l;i<r;i++){
            int x=a[i];
            pos[x]=i;
            V[i+1]=V[i]+vol[x];P[i+1]=P[i]+price[x];
            tail[i+1]=x;
            old[i]=E[tail[i]][x];
        }
        old[r]=E[tail[r]][a[r]];
        for(int i=l;i<=r;i++)lightOld[i]=light[tail[i]][a[i]];
    }
    void reset(){
        a=best.a;v=best.v;
        V[0]=P[0]=tail[0]=0;
        set(0,n);
        cap=clamp(int(avgW*1.2+5),2,n);
    }
    int reach(){
        double mean=0;
        for(int h=0;h<n;h++){
            int i=a[h],lower=L[i],upper=R[i];
            for(int j:pred[i])lower=max(lower,pos[j]+1);
            for(int j:succ[i])upper=min(upper,pos[j]-1);
            int l=h,r=h;
            while(l>lower&&R[a[l-1]]>=l)--l;
            while(r<upper&&L[a[r+1]]<=r)++r;
            mean+=r-l;
        }
        return clamp(int(6+2.*mean/n),min(n,12),n);
    }
    inline void tune(){
        scale=costOnly?140.*n:max(1.,v.T());
        gamma=scale/B;
    }
    // Move [l,r) to the right by d slots, crossing [r,r+d).
    inline bool right(int l,int r,int d)const{
        for(int h=l;h<r;h++){
            int i=a[h];
            if(h+d>R[i])return false;
            for(int j:succ[i])if((unsigned)(pos[j]-r)<(unsigned)d)return false;
        }
        return true;
    }
    inline bool left(int l,int r,int d)const{
        for(int h=l;h<r;h++){
            int i=a[h];
            if(h-d<L[i])return false;
            for(int j:pred[i])if((unsigned)(l-1-pos[j])<(unsigned)d)return false;
        }
        return true;
    }
    inline bool windows(int l,int r,int d)const{
        if(d>0){
            for(int i=l;i<r;i++)if(i+d>R[a[i]])return false;
        }else if(d<0){
            for(int i=l;i<r;i++)if(i+d<L[a[i]])return false;
        }
        return true;
    }
    bool valid(int i,int j,int k,int l)const{
        if(k==j){
            if(j-i<=l-j)return right(i,j,l-j)&&windows(j,l,i-j);
            return left(j,l,j-i)&&windows(i,j,l-j);
        }
        return right(i,j,l-j)&&left(k,l,k-i)&&windows(j,k,l-k-j+i);
    }
    inline i64 inv(int i,int j,int k,int l)const{
        return i64(V[l]-V[k])*(P[j]-P[i])-i64(V[j]-V[i])*(P[l]-P[k]);
    }
    inline u32 link(int i,int j)const{return E[tail[i]][a[j]];}
    template<bool gap,bool legality=false> inline bool move(int i,int j,int k,int l,double offered=-1){
        i64 dc=inv(i,j,j,l);
        u32 ne,oe;
        if constexpr(gap){
            dc+=inv(j,k,k,l);
            oe=old[i]+old[j]+old[k]+old[l];
            ne=link(i,k)+link(k,i)+link(j,l)+link(l,j);
        }else{
            oe=old[i]+old[j]+old[l];
            ne=link(i,j)+link(j,l)+link(l,i);
        }
        int dg=gain(ne)-gain(oe),dr=risk(ne)-risk(oe);
        double val=-dc*gamma;
        if(!costOnly){
            val+=0.001*dg-0.000002*scale*dr;
            if(v.c+dc>B||v.c>B)
                val-=gamma*pen*(max<i64>(0,v.c+dc-B)-max<i64>(0,v.c-B));
        }
        if(val+(offered>=0?offered:temp*exponential())<0)return false;
        if constexpr(!legality){
            if(!valid(i,j,k,l))return false;
        }else{
#ifdef AUDIT
            assert(valid(i,j,k,l));
#endif
        }
        int tmp[N];
        int x=j-i,y=k-j,z=l-k;
        memcpy(tmp,a.data()+i,sizeof(int)*x);
        if(!gap)memmove(a.data()+i,a.data()+j,sizeof(int)*z);
        else{
            memcpy(tmp+x,a.data()+k,sizeof(int)*z);
            memmove(a.data()+i+z,a.data()+j,sizeof(int)*y);
            memcpy(a.data()+i,tmp+x,sizeof(int)*z);
        }
        memcpy(a.data()+l-x,tmp,sizeof(int)*x);
        set(i,l);
        v.g+=dg;v.r+=dr;v.c+=dc;tune();
        ++ok;changed+=l-i;
        best.update(v,a);
#ifdef AUDIT
        Value chk=evaluate(a,true);
        assert(chk.c==v.c&&chk.g==v.g&&chk.r==v.r);
#endif
        return true;
    }
    inline void rotate(int i,int j,int k){
        move<false>(i,j,j,k);
    }
    inline void local(){
        u32 t=rng.next();
        int w=cap;
        if(t&1)w=min(w,11+(cap>>4));
        if((t&7)==0)w=n;
        int d=2+rng(w-1),i=rng(n+1-d),l=i+d;
        int sel=(t>>3)&15;
        if(d==2||sel<10){
            int x=sel==0?1:sel==1?d-1:1+rng(d-1);
            rotate(i,i+x,l);
        }else{
            int x=1,z=1;
            if(sel==12||sel==13)x=z=1+rng((d-1)/2);
            if(sel>=14){
                x=1+rng(min(d-2,7));z=1+rng(min(d-x-1,7));
            }
            move<true>(i,i+x,l-z,l);
        }
    }
    // For fixed middle cut, the legal (left length, right length) points
    // form a Ferrers diagram. Enumerate it without testing rejected pairs.
    // Fast reject using a cached linearized edge matrix. A uniform bound
    // covers drift of the multiplier on all three removed/added risks.
    void pivot(int j,int span){
        double guard=(v.c>B||costOnly)?1.e100:.001+.006*abs(scale-lightScale);
        int far=min(n,j+span);
        for(int i=j-1;i>=0;--i){
            int u=a[i];
            far=min(far,min(j+R[u]-i,i+span));
            for(int h:succ[u])if(pos[h]>=j)far=min(far,pos[h]);
            if(far<=j)break;
            float base=light[tail[i]][a[j]]-lightOld[i]-lightOld[j];
            for(int l=j+1;l<=far;l++){
                if(l-1+i-j<L[a[l-1]]){far=l-1;break;}
                ++tries;
                double tau=temp*exponential();
                float dg=base+light[tail[j]][a[l]]+light[tail[l]][a[i]]-lightOld[l];
                if(dg+tau+guard>=gamma*inv(i,j,j,l)&&move<false,true>(i,j,j,l,tau))return;
            }
        }
    }
    inline void splinter(int i,int span){
        int e=n;
        int far=min(e,i+span);
        int h=1+rng(min((e-i-1)/2,1+rng(9)));
        if(i+2*h>=far)return;
        for(int z=i;z<i+h;z++){
            int u=a[z];
            far=min(far,i+h+R[u]-z);
            for(int q:succ[u])if(pos[q]>=i+h)far=min(far,pos[q]);
        }
        for(int l=i+2*h+1;l<=far;l++){
            if(L[a[l-h]]>i)continue;
            ++tries;
            if(move<true>(i,i+h,l-h,l))return;
        }
    }
    void round(){
        if(abs(scale-lightScale)>.028*scale)refresh();
        int span=cap;
        if((rng.next()&3)!=0)span=min(56,span);
        for(int s=0;s<16;s++){
            int j=1+rng(n-1);
            pivot(j,span);
            splinter(j-1,span);
            local();
            ++tries;
        }
    }
    void report(){
#ifdef LOCAL
        fprintf(stderr,"%7.4f T=%5.2f it=%.3fM a=%lld d=%.2f cur=%.6f best=%.6f C=%.6f G=%.3f R=%.3f\n",
            seconds(),temp,tries*1.e-6,(long long)ok,changed*1./max<u64>(ok,1),v.points(),best.v.points(),best.v.c/double(B),best.v.g*.001,best.v.r*.001);
#endif
    }
    void anneal(double end,double t1,double t2,bool cost){
        reset();costOnly=cost;tune();
        cap=reach();
#ifdef LOCAL
        fprintf(stderr,"init cap=%d\n",cap);
#endif
        double begin=seconds(),now=begin,trace=0;
        while(now<end){
            double f=(now-begin)/(end-begin);
            temp=t1*exp(log(t2/t1)*f);
            pen=5+f*30;
            round();
            if(cost&&best.v.c<=B)break;
            if(f>=trace){report();trace+=.1;}
            now=seconds();
        }
        report();
    }
    // Circulate removed edges along an alternating cycle. Only odd cycles
    // can leave a single directed path; 5 and 7 cuts complement the sweeps.
    struct Arc { int at; float profit; };
    static constexpr int A=12;
    Arc reachTo[N][A+1];
    int root[N],seq[12],width,maxDepth;
    double debt,linkPenalty,costBias;
    i64 visits=0,closed=0,legal=0;
    int accepted[12]={};
    float reward(int i,int j)const{
        u32 w=link(i,j);
        return float((2*gain(w)-gain(old[i])-gain(old[j]))*.0005
              -(2*risk(w)-risk(old[i])-risk(old[j]))*.000001*scale);
    }
    void arcs(int i){
        int k=0;
        auto* b=reachTo[i];
        for(int j=max(0,i-width);j<=min(n,i+width);j++)if(j!=i){
            float z=reward(i,j);
            if(z<-edgeSD*1.4)continue;
            if(i&&j<n&&(tail[i]==a[j]||before[tail[i]][a[j]]||L[tail[i]]+1>R[a[j]]||R[tail[i]]+1<L[a[j]]))continue;
            z-=linkPenalty*abs(i-j);
            if(costBias){
                int x=tail[i],y=a[j];
                i64 dc=i64(V[j]-V[i])*(price[x]-price[y])-i64(P[j]-P[i])*(vol[x]-vol[y]);
                z-=float(costBias*clamp(gamma*dc,-edgeSD,edgeSD));
            }
            if(k>=A&&b[A-1].profit>=z)continue;
            int t=min(k,A-1);
            while(t&&b[t-1].profit<z){b[t]=b[t-1];--t;}
            b[t]={j,z};k+=k<A;
        }
        b[k]={-1,-1.e20f};
    }
    int orderCuts[12],sortedCuts[12];
    bool cycle(int d,double threshold){
        int idx[12];
        for(int i=0;i<d;i++){
            int j=i;
            while(j&&seq[idx[j-1]]>seq[i]){idx[j]=idx[j-1];--j;}
            idx[j]=i;
        }
        int rank[12]={};
        for(int i=0;i<d;i++){
            rank[idx[i]]=i;
            sortedCuts[i]=seq[idx[i]];
        }
        rank[d]=rank[0];
        int start=sortedCuts[0],end=sortedCuts[d-1],q=0,volume=V[start];
        i64 dc=0;
        for(int i=0;i<d-1;i++){
            int z=rank[idx[q]+1];
            if(z==d-1)return false;
            int b=sortedCuts[z],e=sortedCuts[z+1];
            dc+=i64(volume-V[b])*(P[e]-P[b]);volume+=V[e]-V[b];
            orderCuts[i]=z;q=z+1;
        }
        if(rank[idx[q]+1]!=d-1)return false;
        ++closed;
        if(threshold<dc*gamma||v.c+dc>B)return false;
        Path b;
        int pp[N],t=start;
        for(int i=0;i<d-1;i++){
            int z=orderCuts[i];
            for(int j=sortedCuts[z];j<sortedCuts[z+1];j++){
                int u=a[j];
                if(t<L[u]||t>R[u])return false;
                pp[u]=t;b[t++]=u;
            }
        }
        for(int h=start;h<end;h++)for(int j:succ[b[h]])
            if(pos[j]<end&&pp[j]<=h)return false;
        ++legal;
        for(int i=0;i<d;i++){
            u32 ne=link(seq[i],seq[i+1==d?0:i+1]),oe=old[seq[i]];
            v.g+=gain(ne)-gain(oe);v.r+=risk(ne)-risk(oe);
        }
        v.c+=dc;
        copy(b.begin()+start,b.begin()+end,a.begin()+start);
        set(start,end);tune();best.update(v,a);
#ifdef AUDIT
        Value z=evaluate(a,true);
        assert(z.g==v.g&&z.r==v.r&&z.c==v.c);
#endif
        accepted[d]++;
        for(int i=max(0,start-width);i<=min(n,end+width);i++)arcs(i);
        return true;
    }
    int fuel;
    bool extend(int d,int l,int r,double profit,double net){
        --fuel;++visits;
        int u=seq[d-1];
        if(d>=3&&(d&1)){
            double val=profit+reward(u,seq[0])+temp*exponential();
            if(val>=-debt*(costBias?2.25:1.)&&cycle(d,val))return true;
        }
        if(d>=maxDepth||d>=11||fuel<=0)return false;
        for(int i=0;i<(d<=2?A:6)&&fuel>0;i++){
            auto [j,z]=reachTo[u][i];
            if(net+z < -debt)break;
            if(j<r-width||j>l+width)continue;
            bool taken=false;
            for(int t=0;t<d;t++)taken|=seq[t]==j;
            if(taken)continue;
            seq[d]=j;
            if(extend(d+1,min(l,j),max(r,j),profit+reward(u,j),net+z))return true;
        }
        return false;
    }
    void ringpass(double end){
        debt=(.11+.44*rng.uniform())*edgeSD;
        width=min(n,12+rng(min(88,cap)));
        linkPenalty=edgeSD*(.06+.33*rng.uniform())/width;
        maxDepth=5+2*rng(4);
        costBias=rng(4)?rng.uniform()*.56:0.;
        if(rng(5)==0)width=min(n,width+15+rng(50));
        for(int i=0;i<=n;i++)arcs(i);
        iota(root,root+n+1,0);
        for(int i=0;i<=n;i++){
            swap(root[i],root[i+rng(n+1-i)]);
            seq[0]=root[i];fuel=360;
            extend(1,seq[0],seq[0],0,0);
            if((i&15)==15&&seconds()>=end)break;
        }
    }
    void rings(double end){
        reset();costOnly=false;tune();
        int lim=reach(),pass=0;cap=lim;
        double begin=seconds(),now=begin;
        while(now<end){
            double f=(now-begin)/(end-begin);
            temp=(.042+.097*(1.-f))*(.80+.42*rng.uniform())*edgeSD;
            ringpass(end);
            if((++pass&7)==0){reset();cap=lim;tune();}
            now=seconds();
        }
#ifdef LOCAL
        fprintf(stderr,"%.4f cycles passes=%d visit=%lld close=%lld kept=%d/%d/%d/%d/%d best=%.7f\n",seconds(),
            pass,visits,closed,accepted[3],accepted[5],accepted[7],accepted[9],accepted[11],best.v.points());
#endif
    }
} searcher;

// Recompile a window of packets. A relaxation matches the end of each packet
// (+the source) to the start of a packet (+the destination). Subtract
// a Hungarian dual and Smith's pairwise bound to express all regret as
// nonnegative tolls, then search the subset DAG in order of increasing toll.
struct Compiler {
    static constexpr int K=64;
    static constexpr double INF=1e12;
    int k,cut[K],len[K],lo[K],hi[K],o[K],p[K],head[K],tail[K],byDue[K];
    u64 needs[K],later[K],can[N],over[N];
    double w[K][K],toll[K][K];
    double paircost[K][K];
    u64 expensive[K];
    int res[K],nodes;
    double spentCap;
    bool improved,backward;
    bool checkDue;
    // Sorted lists support cheapest/second-cheapest residual arcs of either side.
    struct Bound {
        double v[K][K+1];
        int id[K][K+1];
        void build(const double mat[K][K],int k,bool rev){
            for(int i=0;i<=k;i++){
                int* a=id[i];
                iota(a,a+k+1,0);
                auto val=[&](int j){return rev?mat[j][i]:mat[i][j];};
                sort(a,a+k+1,[&](int x,int y){return val(x)<val(y);});
                for(int j=0;j<=k;j++)v[i][j]=val(a[j]);
                v[i][k+1]=INF;
            }
        }
    } row,col;

    void assignment(){
        double u[K]={},v[K]={},d[K];
        int match[K],via[K];
        fill(match,match+k+1,-1);
        for(int start=0;start<=k;start++){
            int j=k+1;
            match[j]=start;
            fill(d,d+k+1,INF*10);
            bool used[K]={};
            do{
                int i=match[j],t=-1;
                used[j]=true;
                double delta=INF*10;
                for(int h=0;h<=k;h++)if(!used[h]){
                    double z=w[i][h]-u[i]-v[h];
                    if(z<d[h]){d[h]=z;via[h]=j;}
                    if(d[h]<delta){delta=d[h];t=h;}
                }
                for(int h=0;h<=k+1;h++){
                    if(used[h]){u[match[h]]+=delta;v[h]-=delta;}
                    else d[h]-=delta;
                }
                j=t;
            }while(match[j]!=-1);
            while(j!=k+1){
                int t=via[j];match[j]=match[t];j=t;
            }
        }
        for(int i=0;i<=k;i++)for(int j=0;j<=k;j++)
            toll[i][j]=max(0.,w[i][j]-u[i]-v[j]);
        row.build(toll,k,false);
        col.build(toll,k,true);
    }

    void setup(const Path& a,Value value){
        int b=cut[0],e=cut[k];
        double scale=max(1.,value.T()),gamma=scale/B;
        for(int j=0;j<k;j++){
            len[j]=cut[j+1]-cut[j];
            head[j]=a[cut[j]];tail[j]=a[cut[j+1]-1];
            o[j]=p[j]=0;
            int l=b,r=e-len[j];
            for(int z=0;z<len[j];z++){
                int t=a[cut[j]+z];o[j]+=vol[t];p[j]+=price[t];
                l=max(l,L[t]-z);r=min(r,R[t]-z);
            }
            lo[j]=l;hi[j]=r;
            needs[j]=later[j]=0;
            for(int i=0;i<j;i++){
                bool first=hi[i]<lo[j]+len[j];
                if(!first){
                    for(int x=cut[i];x<cut[i+1]&&!first;x++)
                        for(int y=cut[j];y<cut[j+1];y++)if(after[a[x]][a[y]]){first=true;break;}
                }
                if(first)needs[j]|=needs[i]|(1ull<<i);
            }
            int early=b;
            for(u64 z=needs[j];z;z&=z-1){
                int i=countr_zero(z);later[i]|=1ull<<j;
                early+=len[i];
                l=max(l,lo[i]+len[i]);
            }
            lo[j]=max(early,l);
        }
        tail[k]=b?a[b-1]:0;head[k]=a[e];
        lo[k]=hi[k]=b;
        for(int i=k-1;i>=0;i--){
            int latest=e-len[i];
            for(u64 z=later[i];z;z&=z-1){
                int j=countr_zero(z);
                latest-=len[j];
                hi[i]=min(hi[i],hi[j]-len[i]);
            }
            hi[i]=min(hi[i],latest);
            expensive[i]=0;
            for(int j=0;j<k;j++){
                i64 cost=i64(o[i])*p[j]-i64(o[j])*p[i];
                if(cost>0&&!(later[i]>>j&1)){
                    expensive[i]|=1ull<<j;paircost[i][j]=cost*gamma;
                }
            }
        }
        for(int i=0;i<=k;i++)for(int j=0;j<=k;j++){
            bool possible=i!=j;
            if(i==k)possible=possible&&needs[j]==0&&lo[j]==b;
            else if(j==k)possible=!later[i]&&hi[i]+len[i]==e;
            else possible=possible&&!(needs[i]>>j&1)&&!(later[i]&needs[j])
                      &&lo[i]+len[i]<=hi[j]&&hi[i]+len[i]>=lo[j];
            u32 ed=E[tail[i]][head[j]];
            w[i][j]=possible?risk(ed)*scale*.000002-gain(ed)*.001:INF;
        }
        // Reverse the local direction (including both arc and pair costs)
        // to expose branches that are difficult to distinguish in a forward beam.
        if(backward){
            auto rev=[&](int x){return x==k?k:k-1-x;};
            int ll[K],hh[K],zz[K];
            u64 nn[K]={},ee[K]={};
            for(int i=0;i<=k;i++)for(int j=0;j<=k;j++){
                int x=rev(j),y=rev(i);
                if(i*K+j<x*K+y){
                    swap(w[i][j],w[x][y]);
                    swap(paircost[i][j],paircost[x][y]);
                }
                if(i<k&&j<k){
                    if(later[i]>>j&1)nn[y]|=1ull<<x;
                    if(expensive[i]>>j&1)ee[x]|=1ull<<y;
                }
            }
            for(int i=0;i<k;i++){
                int j=rev(i);
                ll[j]=b+e-hi[i]-len[i];
                hh[j]=b+e-lo[i]-len[i];
                zz[j]=len[i];
            }
            for(int i=0;i<k;i++){
                needs[i]=nn[i];expensive[i]=ee[i];
                lo[i]=ll[i];hi[i]=hh[i];len[i]=zz[i];
            }
        }
        u64 mask=(1ull<<k)-1;
        if(checkDue){
            iota(byDue,byDue+k,0);
            sort(byDue,byDue+k,[&](int i,int j){return hi[i]+len[i]<hi[j]+len[j];});
        }
        for(int t=b;t<e;t++){
            u64 u=0,d=0;
            for(int i=0;i<k;i++){
                if(lo[i]<=t&&hi[i]>=t)u|=1ull<<i;
                if(hi[i]<=t)d|=1ull<<i;
            }
            can[t]=u;over[t]=d;
        }
        assignment();
        spentCap=toll[k][0]+toll[k-1][k];
        for(int i=0;i<k;i++){
            mask^=1ull<<i;
            for(u64 f=expensive[i]&mask;f;f&=f-1)spentCap+=paircost[i][countr_zero(f)];
            if(i)spentCap+=toll[i-1][i];
            assert(w[i?i-1:k][i]<INF/2);
        }
    }
    // Larger neighborhoods: expand the same state DAG by layers. Rebuilding
    // both assignment bounds once per parent evaluates all of its children.
    struct BeamNode {
        u64 un;
        double loss;
        float rank;
        int last,parent,t;
    };
    static constexpr int BW=192;
    BeamNode beam[K][BW],offer[K*BW];
    struct Entry {u32 gen; int at;} slot[1<<16];
    u32 serial;
    void layered(int breadth){
        double fixed[K]={},history[K]={};
        u64 full=(1ull<<k)-1;
        for(int i=k-1;i>=0;i--){
            fixed[i]=fixed[i+1]+toll[i][i+1];
            for(u64 h=expensive[i]&(full<<i);h;h&=h-1)
                fixed[i]+=paircost[i][countr_zero(h)];
            history[i]=fixed[i]-fixed[i+1]+.5*(toll[i?i-1:k][i]-toll[i][i+1]);
        }
        beam[0][0]={full,0,0,k,-1,cut[0]};
        int cnt=1;
        double bias=pow(rng.uniform(),2)*edgeSD*.72;
        double mix=.15+.45*rng.uniform();
        double keep=rng.uniform()*.86;
        for(int d=0;d<k;d++){
            if((d&15)==15&&seconds()>=deadline)break;
            int size=0; ++serial;
            for(int i=0;i<cnt;i++){
                const auto [un,loss,prior,last,parent,t]=beam[d][i];
                ++nodes;
                u64 legal=un&can[t],urgent=un&over[t];
                if(urgent)legal&=urgent;
                if(checkDue){
                    // Jobs due by h must fit before h. A job due later
                    // cannot go first if its length exceeds that slack.
                    int m=t,slack=N;
                    for(int z=0;z<k;z++){
                        int j=byDue[z];
                        if(!(un>>j&1))continue;
                        if(m>hi[j]){legal=0;break;}
                        if(len[j]>slack)legal&=~(1ull<<j);
                        slack=min(slack,hi[j]-m);m+=len[j];
                    }
                }
                if(!legal)continue;
                u64 cols=un|(1ull<<k);
                double rb=0,cb=0,rem=0,delta[K]={},cm[K];
                for(u64 f=un;f;f&=f-1){
                    int u=countr_zero(f),z=0;
                    rem+=history[u];
                    int* a=row.id[u];
                    while(!(cols>>a[z]&1))++z;
                    int j=a[z];double mincost=row.v[u][z];
                    rb+=mincost;
                    do ++z;while(!(cols>>a[z]&1));
                    delta[j]+=row.v[u][z]-mincost;
                }
                if(loss+rb>=spentCap-1.e-7)continue;
                for(u64 f=cols;f;f&=f-1){
                    int u=countr_zero(f),z=0;
                    while(!(un>>col.id[u][z]&1))++z;
                    cb+=(cm[u]=col.v[u][z]);
                }
                for(u64 f=legal;f;f&=f-1){
                    int j=countr_zero(f);
                    if(needs[j]&un)continue;
                    double nr=rb+delta[j],nc=cb-cm[j];
                    double cost=loss+toll[last][j];
                    double lower=max(nr,nc);
                    if(cost+lower>=spentCap-1.e-7)continue;
                    u64 rest=un^(1ull<<j);
                    for(u64 h=expensive[j]&rest;h;h&=h-1)cost+=paircost[j][countr_zero(h)];
                    if(cost+lower>=spentCap-1.e-7)continue;
                    int shift=popcount(rest&((1ull<<(d+1))-1));
                    if(!shift){
                        double val=cost+toll[j][d+1]+fixed[d+1];
                        if(val<spentCap-1.e-7){
                            improved=true;spentCap=val;
                            res[d]=j;
                            for(int z=d,r=i;z;z--){
                                res[z-1]=beam[z][r].last;r=beam[z][r].parent;
                            }
                            for(int z=d+1;z<k;z++)res[z]=z;
                        }
                    }
                    if(cost+lower>=spentCap-1.e-7)continue;
                    Entry& s=slot[(rest*0xc2b2ae3d27d4eb4full+j*0x9e3779b97377b15full)>>48];
                    if(s.gen==serial&&offer[s.at].un==rest&&offer[s.at].last==j){
                        if(offer[s.at].loss<=cost)continue;
                    }else s={serial,size++};
                    double estimate=(1.-keep)*(lower+mix*min(nr,nc))+keep*(rem-history[j]);
                    float score=float(cost+max(lower,estimate)+bias*shift);
                    if(!shift&&j==d)score=-1;
                    offer[s.at]={rest,cost,score,j,i,t+len[j]};
                }
            }
            if(!size||d+1==k)break;
            cnt=min(size,breadth);
            if(size>cnt)nth_element(offer,offer+cnt,offer+size,[](auto& a,auto& b){return a.rank<b.rank;});
            copy_n(offer,cnt,beam[d+1]);
        }
    }
    bool run(){
        improved=false;nodes=0;
        backward=rng.next()&1;
        setup(best.a,best.v);
        layered(48+rng(114));
        if(improved){
            Path b=best.a;
            int h=cut[0];
            for(int j=0;j<k;j++){
                int i=backward?k-1-res[k-1-j]:res[j];
                for(int a=cut[i];a<cut[i+1];a++)b[h++]=best.a[a];
            }
            return best.update(evaluate(b,true),b);
        }
        return false;
    }
    void planCuts(int l,int w,bool weighted){
        cut[0]=l;cut[k]=l+w;
        if(weighted){
            double scale=max(1.,best.v.T());
            double tau=(.15+.65*rng.uniform())*edgeSD;
            pair<double,int> q[N];
            for(int j=1;j<w;j++){
                int h=l+j;
                u32 e=E[best.a[h-1]][best.a[h]];
                double utility=gain(e)*.001-risk(e)*scale*.000002;
                q[j-1]={utility-tau*gumbel[rng.next()>>19],h};
            }
            nth_element(q,q+k-1,q+w-1);
            for(int j=1;j<k;j++)cut[j]=q[j-1].second;
            sort(cut+1,cut+k);
        }else{
            iota(cut+1,cut+k,l+1);
        }
    }
    void phase(double end){
        checkDue=avgW<100||m>3*n;
        int taken[2]={},wins[2]={};
        double pts[2]={};
        i64 visited=0;
        double now=seconds(),step=(end-now)*.25,trace=now+step;
        while(now<end){
            int wide=rng(2);
            k=min(n,32+rng(31));
            int w=wide?min(n,k+1+rng(min(165,capWidth()))):k;
            int l=rng(n-w+1);
            if(rng(12)==0)l=(rng.next()&1)?0:n-w;
            planCuts(l,w,wide);
            double old=best.v.points();
            taken[wide]++;
            if(run()){
                wins[wide]++;pts[wide]+=best.v.points()-old;
            }
            visited+=nodes;
            now=seconds();
            if(now>=trace||now>=end){
#ifdef LOCAL
                fprintf(stderr,"%.4f BB %.3fM [%d/%d +%.6f, %d/%d +%.6f] best=%.7f\n",
                    now,1.e-6*visited,wins[0],taken[0],pts[0],wins[1],taken[1],pts[1],best.v.points());
#endif
                trace+=step;
            }
        }
    }
    int capWidth(){return min(180,max(24,(int)avgW/2));}
} compiler;

int main([[maybe_unused]] int argc,[[maybe_unused]] char** argv){
#ifdef LOCAL
    if(argc>1)deadline=atof(argv[1]);
    if(argc>2)ablate=atoi(argv[2]);
    if(argc>3)rng.state+=strtoull(argv[3],nullptr,10);
#endif
    read();prepare();
    for(int k=0;k<=1;k++){
        Path a=seed(k);
        Value v=evaluate(a,true);
        best.update(v,a);
#ifdef LOCAL
        fprintf(stderr,"%.4f seed %d W=%.1f sd=%.2f C=%.6f score=%.7f\n",seconds(),k,avgW,edgeSD,v.c/double(B),v.points());
#endif
        if(uniquePath)break;
    }
    if(n<=10&&!uniquePath&&deadline>0){
        Path b{};
        tiny(b,0,0,0,0,Value{basecost});
    }else if(!uniquePath&&deadline>0){
        bool needCost=best.v.c>B;
        bool extra=needCost;
#ifdef AUDIT
        extra=true;
#endif
        if(extra){
            for(int j=2;j<=6;j++){
                Path a=j==6?groupedPrice():seed(j);
                Value v=evaluate(a,true);
                if(needCost)best.update(v,a);
            }
        }
        if(ablate&4)best=Record{};
        if(best.v.c>B){
            if(n<=21)exactPrice();
            else priceBeam(min(deadline,seconds()+.85));
        }
        if((ablate&4)&&best.v.c>(1LL<<60))return 2;
        if(best.v.c>B)searcher.anneal(deadline,10,0.005,true);
        if(best.v.c<=B&&!(ablate&4)){
            searcher.reset();
            double span=searcher.reach();
            double heat=pow(48./span,.18)*min(sqrt(edgeSD/34.),edgeSD/21.);
            // Use actual mobility, not just the declared width: precedence
            // chains can leave very few moves despite seemingly wide windows.
            double broad=clamp((span-75)/120.,0.,1.);
            double tight=clamp((34-span)/19.,0.,1.);
            double wall=max(tight,clamp((double(m)/n-3.)/5.,0.,1.));
            double chain=clamp((avgW/(span+1)-2.8)/3.,0.,1.);
            double refine=(.26+.13*tight+.08*wall)*(1.-.85*broad)*(.94-.45*chain);
            double circs=(.075+.60*broad/(1.+double(m)/n*1.55))*(1.-.8*wall)*(1.-.70*chain);
            if(ablate&1)circs=0;
            if(ablate&2)refine=0;
            double remaining=max(0.,deadline-seconds());
            searcher.anneal(deadline-remaining*(refine+circs),13.6*heat,4.6*heat,false);
            if(circs>0)searcher.rings(deadline-remaining*refine);
            if(refine>0)compiler.phase(deadline);
        }
    }
    [[maybe_unused]] Value check=evaluate(best.a,true);
    assert(check.g==best.v.g&&check.r==best.v.r&&check.c==best.v.c);
    for(int i=0;i<n;i++)printf("%d%c",best.a[i],i+1==n?'\n':' ');
}
