// Independent suffix certificate. The witness can be produced by the prefix algorithm;
// verification uses only descending cuts, successor and window tests on the given original DAG.
#include "mosaic.hpp"
using I=__int128_t;
const I unreachable=-(I(1)<<126);
struct Pair {I value[2];};
Pair optimum[505][505];
vector<int> positions[505],out[505];
int rel[505],span0[505],where0[505];
template<bool exclude> I verify(int price,const vector<int>& blocked){
    for(int i=0;i<=n+1;i++){positions[i].clear();out[i].clear();}
    for(int i=1;i<=n;i++){
        int x=a[i];where0[x]=i;
        for(int p:v[x].pre)out[where0[p]].push_back(i);
    }
    if(exclude)for(int i=n;i>=1;i--){
        rel[i]=where0[blocked[i]];span0[i]=1;
        if(i<n&&rel[i]+1==rel[i+1])span0[i]+=span0[i+1];
    }
    constexpr int reps=exclude?2:1;
    for(int i=1;i<=n+1;i++)for(int j=0;j<=n;j++)optimum[i][j]={{unreachable,unreachable}};
    positions[n+1].push_back(0);optimum[n+1][0].value[0]=0;
    auto reward=[&](int x,int y){
        Edge u=h[a[x]][a[y]];
        return I(B)*(500000LL*u.g-1LL*price*u.e);
    };
    auto submit=[&](int i,int x,Pair head,I fee,bool different){
        auto &o=optimum[i][x];
        if(o.value[0]==unreachable&&o.value[1]==unreachable)positions[i].push_back(x);
        for(int t=0;t<reps;t++)if(head.value[t]!=unreachable)
            o.value[t|different]=max(o.value[t|different],head.value[t]+fee);
    };
    for(int d=n;d>=1;d--){
        I loss=reward(d,d+1);
        auto suffix=[&](int endpoint){
            Pair most={{unreachable,unreachable}};
            for(int s:positions[d+1]){
                auto delta=reward(endpoint,s)-loss;
                for(int j=0;j<reps;j++)if(optimum[d+1][s].value[j]!=unreachable)
                    most.value[j]=max(most.value[j],optimum[d+1][s].value[j]+delta);
            }
            return most;
        };
        submit(d,d,suffix(d),0,exclude&&rel[d]!=d);
        int len=n;
        for(int b=d-1;b>=1;b--){
            int w=d-b;
            len=min(len,b+1-v[a[b+1]].l);
            if(!len)break;
            Pair prior{};
            for(int i=b;i>=max(1,b-len+1);i--){
                if(v[a[i]].r-i<w)break;
                bool bad=false;
                for(int e:out[i])if(e>b&&e<=d){bad=true;break;}
                if(bad)break;
                if(i==b)prior=suffix(b);
                long long dc=1LL*(po[d]-po[b])*(pp[b]-pp[i-1])-1LL*(po[b]-po[i-1])*(pp[d]-pp[b]);
                I score=reward(d,i)-reward(b,b+1)-I(500000)*price*dc;
                bool different=false;
                if(exclude)different=!(rel[i]==b+1&&span0[i]>=w&&rel[i+w]==i&&span0[i+w]>=b-i+1);
                submit(i,b+1,prior,score,different);
            }
        }
    }
    I best=unreachable;
    for(int j:positions[1])best=max(best,optimum[1][j].value[exclude?1:0]);
    return best;
}
void print128(I x){
    if(x<0){cout<<'-';x=-x;}
    string s;do{s+=char('0'+int(x%10));x/=10;}while(x);reverse(s.begin(),s.end());cout<<s;
}
int main(){
    string c,t;int N,number,price,risk,repl,mask;long long fee;
    rotation_frontier::Table table;
    while(cin>>c>>N>>number){
        read(c);assert(n==N);
        for(int i=0;i<number;i++){
            cin>>t>>price>>risk>>fee>>repl>>mask;for(int j=1;j<=n;j++)cin>>a[j];a[n+1]=0;
            auto root=check();
            vector<int> cand(n+1),alt(n+1);
            if(repl){for(int j=1;j<=n;j++)cin>>cand[j];}
            else{
                table.build(n,a,v);
                auto edge=[&](int x,int y){Edge q=h[a[x]][a[y]];return I(B)*(500000LL*q.g-1LL*root.g*q.e);};
                auto z=rotation_frontier::tile(n,table,po,pp,500000LL*root.g,edge);
                for(int j=1;j<=n;j++)cand[j]=a[z.ranks[j]];
            }
            if(mask)for(int j=1;j<=n;j++)cin>>alt[j];
            auto start=chrono::steady_clock::now();
            I upper=mask?verify<true>(price,alt):verify<false>(price,alt);
            I proposed=I(B)*(500000LL*(price-root.g)-1LL*price*(risk-root.e))-I(500000)*price*(fee-root.c);
            if(upper!=proposed){
                cerr<<"unclosed "<<c<<" "<<t<<" "<<mask<<"\n";
            }
            assert(upper==proposed);
            double us=chrono::duration<double,micro>(chrono::steady_clock::now()-start).count();
            for(int j=1;j<=n;j++)a[j]=cand[j];
            auto end=check();assert(end.g==price&&end.c==fee&&end.e==risk);
            cout<<c<<' '<<t<<' '<<mask<<' ';print128(upper);cout<<' '<<us;
            for(int j=1;j<=n;j++)cout<<' '<<a[j];cout<<'\n';
        }
    }
}
