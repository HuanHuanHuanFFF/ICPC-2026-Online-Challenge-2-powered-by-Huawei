// CF2291A: independent exhaustive checks for offline move generators.
#define main frozen_main
#include "../../solvers/CF2291A-Direct-ProReview-Codex-V22.cpp"
#undef main
#include "cut.hpp"
#include "star.hpp"
#include "clip.hpp"
#include "swaps.hpp"
#include "domino.hpp"
#include "hall.hpp"

namespace tests {
mt19937 rng(192837);
int pick(int k){return int(rng()%k);}
int checks=0;
void expect(bool ok, const char *what){
    if (!ok) {
        cerr<<"FAIL "<<what<<" after "<<checks<<" checks, n="<<n<<"\n";
        exit(1);
    }
    ++checks;
}
// Reconstruct token propagation from the original order, independently of deltas.
ll l0; int pout[N];
Route score(Route x){
    vector<int> where(n+1);
    x.cost=0; x.quality=qsum; x.risk=0;
    ll tokens=l0;
    for(int t=1;t<=n;++t){
        int u=x.a[t];
        if(u<1||u>n||where[u]||lo[u]>t||hi[u]<t) {x.cost=-1;return x;}
        for(int v:pred[u])if(!where[v]){x.cost=-1;return x;}
        where[u]=t;
        x.cost+=tokens*price[u]+len[u]*pout[u];
        tokens+=len[u];
        if(t>1){
            Edge e=edge[x.a[t-1]][u];
            x.quality+=e.gain;x.risk+=e.risk;
        }
    }
    return x;
}
void valid(const Route &s){
    Route v=score(s);
    expect(v.cost>=0&&v.cost==s.cost&&v.quality==s.quality&&v.risk==s.risk,"invalid order or totals");
}
Route sample(int size,int mode){
    n=size; qsum=0; fixedCost=0; l0=1+pick(200000);
    Route s;
    for(int i=1;i<=n;++i)s.a[i]=i;
    shuffle(s.a.begin()+1,s.a.begin()+n+1,rng);
    for(int i=1;i<=n;++i){
        int x=s.a[i];
        pred[x].clear();succ[x].clear();
        before[x].reset();after[x].reset();
        qsum+=pick(100001);
        len[x]=mode%7==0?0:(mode%7==1?pick(4):pick(50001));
        price[x]=mode%7==1?1:1+pick(10000);pout[x]=1+pick(10000);
        fixedCost+=price[x]*l0+len[x]*pout[x];
        lo[x]=mode%3?i-pick(i):1;
        hi[x]=mode%3?i+pick(n+1-i):n;
        for(int j=1;j<=n;++j)edge[i][j]=i==j?Edge{}:Edge{pick(100001),pick(1001)};
    }
    for(int i=1;i<n;++i)for(int j=i+1;j<=n;++j)if(pick(8)<mode%4){
        int u=s.a[i],v=s.a[j];
        pred[v].push_back(u);succ[u].push_back(v);
    }
    s=score(s);budget=s.cost+(mode%2==0?s.cost/2:0);
    valid(s);
    return s;
}
void partition(){
    for(int it=0;it<550;++it){
        auto s=sample(3+pick(8),it);
        int l=1+pick(n/2),r=n-pick(n/2);
        ll a=1+pick(12),b=1+pick(12);
        ll opt=0;
        for(int bits=0;bits<(1<<(r-l+1));++bits){
            bool ok=true;
            ll z=0;
            Route p=s;
            int t=l;
            for(int k:{1,0})for(int i=l;i<=r;++i)if((bits>>(i-l)&1)==k){
                int u=s.a[i];
                p.a[t++]=u;
                if(k)z+=price[u]*b-len[u]*a;
                for(int j=l;j<i;++j)if(k&&!(bits>>(j-l)&1)){
                    int v=s.a[j];
                    if(j<lo[u]||i>hi[v]||find(pred[u].begin(),pred[u].end(),v)!=pred[u].end())ok=false;
                }
            }
            if(ok&&score(p).cost>=0)opt=max(opt,z);
        }
        ll result=0; Route candidate=s;
        auto cut=part13::divide(s,l,r,a,b);
        candidate=cut.route;
        int t=l;
        for(int k:{1,0})for(int i=l;i<=r;++i)if(cut.take[i]==k){
            int u=s.a[i];
            expect(candidate.a[t++]==u,"stable order");
            if(k)result+=price[u]*b-len[u]*a;
        }
        valid(candidate);
        expect(candidate.cost<=s.cost,"closure increased cost");
        expect(result==opt,"not a maximum weight closed set");
    }
    cout<<"closure cases 550\n";
}
void repair(){
    int seen=0;
    for(int it=0;it<240;++it){
        Route s=sample(4+pick(6),it);
        for(int l=1;l<n;++l)for(int r=l+1;r<=n;++r){
            Route x=s;swap(x.a[l],x.a[r]);
            int mate[N]{};
            ll opt=LLONG_MAX;
            auto go=[&](auto &&self,int i)->void{
                if(i>n){
                    auto v=score(x);
                    if(v.cost>=0)opt=min(opt,v.cost);
                    return;
                }
                self(self,i+1);
                if(i==l||i==r||mate[i])return;
                for(int j=i+1;j<=n;++j){
                    if(!((i<l&&l<j&&j<r)||(l<i&&i<r&&r<j))||mate[j])continue;
                    bool free=true;
                    for(int k=1;k<i;++k)if(i<mate[k]&&mate[k]<j)free=false;
                    if(!free)continue;
                    mate[i]=j;mate[j]=i;swap(x.a[i],x.a[j]);self(self,i+1);
                    mate[i]=mate[j]=0;swap(x.a[i],x.a[j]);
                }
            };
            go(go,1);
            Route z=star13::repair(s,l,r);
            expect(z.cost==opt,"wrong star minimum or feasibility");
            if(opt!=LLONG_MAX){
                valid(z);
                expect(z.a[l]==s.a[r]&&z.a[r]==s.a[l],"not using center");
            }
            ++seen;
        }
    }
    cout<<"star centers "<<seen<<"\n";
}
bool prefer(const Route &a,const Route &b,bool costs){
    if(a.cost<0)return false;
    if(costs)return a.cost<b.cost;
    return a.cost<=budget&&a.value()>b.value();
}
void clip(){
    int seen=0;
    for(int it=0;it<360;++it){
        auto s=sample(5+pick(5),it);
        int l=1+pick(n/2),r=n-pick(n/2);
        auto seed=part13::divide(s,l,r,1+pick(8),1+pick(22));
        for(bool costs:{false,true}){
            Route opt=s,got=s;
            for(int a=l;a<r;++a)for(int b=a+1;b<=r;++b){
                Route p=s;int t=a;
                for(int k:{1,0})for(int i=a;i<=b;++i)if(seed.take[i]==k)p.a[t++]=s.a[i];
                p=score(p);expect(p.cost>=0,"illegal crop");
                if(prefer(p,opt,costs))opt=p;
                ++seen;
            }
            got=part13::crop(s,l,r,seed.take,costs);
            valid(got);
            expect(costs?got.cost==opt.cost:(got.cost<=budget&&abs(got.value()-opt.value())<1e-10),"missed best crop");
        }
    }
    cout<<"partition intervals "<<seen<<"\n";
}
void swaps(){
    int seen=0;
    for(int it=0;it<370;++it){
        Route s=sample(4+pick(10),it);
        for(bool costs:{true,false}){
            Route opt=s,got=s;
            for(int a=1;a<n;++a)for(int b=a+1;b<=n;++b){
                Route p=s;
                swap(p.a[a],p.a[b]);
                p=score(p);
                if(prefer(p,opt,costs))opt=p;
                ++seen;
            }
            got=pair13::swapBest(s,costs);
            valid(got);
            expect(costs?got.cost==opt.cost:(got.cost<=budget&&abs(got.value()-opt.value())<1e-10),"missed legal swap");
        }
    }
    cout<<"two-point exchanges "<<seen<<"\n";
}
using Z=__int128_t;
Z tangent(const Route &s,const Route &p){
    return Z(500000)*budget*(p.quality-s.quality)-Z(s.quality)*budget*(p.risk-s.risk)
           -Z(500000)*s.quality*(p.cost-s.cost);
}
void domino(){
    int seen=0;
    for(int it=0;it<128;++it){
        int h=2+pick(2);
        auto s=sample(3*h+1,it);
        vector<int> slots;vector<int> ids;
        for(int t=0;t<h;++t){
            int i=1+t*3+it%2;
            slots.push_back(i);
            ids.push_back(s.a[i]);ids.push_back(s.a[i+1]);
        }
        sort(ids.begin(),ids.end());Z opt=0;
        do{
            Route p=s;
            for(int j=0;j<2*h;++j)p.a[slots[j/2]+j%2]=ids[j];
            p=score(p);if(p.cost>=0)opt=max(opt,tangent(s,p));
            ++seen;
        }while(next_permutation(ids.begin(),ids.end()));
        Route t=s,out=s;
        auto v=domino13::solve(s,slots);
        t=v.linear;out=v.feasible;
        valid(t);valid(out);
        expect(tangent(s,t)==opt,"missed tangent pair assignment");
        Route top=s;
        for(int m=0;m<(1<<h);++m){
            Route p=t;
            for(int j=0;j<h;++j)if(m>>j&1)swap(p.a[slots[j]],p.a[slots[j]+1]);
            p=score(p);
            if(prefer(p,top,false))top=p;
        }
        expect(out.cost<=budget&&abs(out.value()-top.value())<1e-10,"direction or budget mismatch");
    }
    cout<<"double slot permutations "<<seen<<"\n";
}
void front(){
    long long seen=0;
    for(int it=0;it<125;it++){
        auto s=sample(5+pick(5),it);
        vector<int> slots,ids;
        for(int i=1;i<=n&&slots.size()<8;++i)if(it%2==0||pick(4)>0){
            slots.push_back(i);ids.push_back(s.a[i]);
        }
        if(slots.size()<2)continue;
        sort(ids.begin(),ids.end());
        ll opt=s.cost;
        do{
            Route p=s;
            for(int i=0;i<(int)slots.size();++i)p.a[slots[i]]=ids[i];
            p=score(p);if(p.cost>=0)opt=min(opt,p.cost);
            ++seen;
        }while(next_permutation(ids.begin(),ids.end()));
        for(int rev=0;rev<2;++rev){
            Route z=s;
            z=front13::solve(s,slots,128,rev);
            valid(z);
            expect(z.cost==opt,"sparse slot min-cost DP");
        }
    }
    cout<<"free slot permutations "<<seen<<"\n";
}
void hall(){
    for(int it=0;it<500;++it){
        sample(5+pick(8),it);
        if(!(it%5)){
            for(int i=1;i<=n;++i){
                lo[i]=(i>=2&&i<=n-1)?2:1;
                hi[i]=(i>=2&&i<=n-1)?n-1:n;
            }
        }
        bool opt=false;
        for(int a=2;a<n;++a)for(int b=a+1;b<n;++b){
            int cnt=0;
            for(int i=1;i<=n;++i)cnt+=lo[i]>=a&&hi[i]<=b;
            if(cnt==b-a+1)opt=true;
        }
        bool found=internalHall();
        expect(found==opt,"hidden saturated interval");
    }
    cout<<"internal Hall cases 500\n";
}
}
int main(){
    tests::partition();
    tests::repair();
    tests::clip();
    tests::swaps();
    tests::domino();
    tests::front();
    tests::hall();
    cout<<"checks "<<tests::checks<<"\n";
}
