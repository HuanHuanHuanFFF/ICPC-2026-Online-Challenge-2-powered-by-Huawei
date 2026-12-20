// Finite lower certificate for the explicit four-block family.
// No contest input. Trace rows record strict decreases in the cap on A.
// Here m,M are n,N from cuts.md, the ends of a tested size interval.
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;
constexpr int N=130,INF=1000000;
int T(int z){return z*(z+1)/2;}
int price(int t,int d){return T(t)+min({T(d),(t+1)/2+T((d+1)/2),t+1});}
struct Record {int v,z,cap,paid;};
static int cost[N][N][N],memo[N][N],when[N][N],tag;
struct Gate {
    int m,M,t,d,K,lam,avail;
    int low,high,U[N]{},P[N]{},Q[N]{};
    // Return n-v+1 when the column is impossible even at maximal D.
    int need(int i,int v,int z){
        int x=t+1-i-v;
        if(x<0)return 0;
        int E=m*x+d;
        int R=t;
        auto valid=[&](int D){
            int debt=0,level=0;
            for(int r=min(R,E/z);r>=0;r--){
              if(!r)level=max(level,low);
              int due=lam*(E-r*z)-Q[r]*(m-i+1-z);
              while(level<=U[r+1]){
                int slope=lam*(max(0,level-i+1)+max(0,r-v)-x)+P[level]+Q[r];
                if(lam*level*D+P[level]*(m-v-D)+(M-m)*max(0,slope)>=due)break;
                level++;
              }
              if(level>U[r+1])return false;
              debt+=level;
              if(debt>avail)return false;
            }
            return true;
        };
        int lo=-1,hi=m-v+1;
        while(lo+1<hi){
            int a=(lo+hi)/2;
            if(valid(a))hi=a;
            else lo=a;
        }
        return hi;
    }
    int run(){
        // Cumulative bounds from stripping r marks, then the two prices.
        for(int j=1;j<=t;j++){
            int cap=min(avail,K-price(t-j,d));
            if(cap<low)return -1;
            U[j]=j>high?0:min(high,cap/j);
            if(j>1)U[j]=min({U[j],(cap-low)/(j-1),U[j-1]});
        }
        for(int j=1;j<=t;j++){
            int f=0;
            for(int i=1;i<=t;i++)f+=(U[i]>=j);
            P[j]=max(P[j-1],lam*j-m+f);
            Q[j]=max(Q[j-1],lam*j-m+U[j]);
        }
        vector<Record> layer={{0,m-t-1,m,0}};
        array<vector<int>,N> keys;
        for(int i=t+1;i>=1 && !layer.empty();i--){
            int prefix=i>t?K:K-price(t-i,d);
            tag++;
            for(auto [old,znext,cap,sum]:layer){
                int vmax=i>t?0:min((K-sum)/i,prefix/i);
                for(int v=old;v<=vmax;v++){
                    // Propagate the right-hand maximum and the largest
                    // admissible prefix potential through one more column.
                    int b=m-v,z=max(1,1+znext-lam*(v-old));
                    int C=min({b,lam*(i-1),b<=cap ? b : cap-lam});
                    if(C<min(lam*(i-1),m-t))continue;
                    if(when[v][z]!=tag){
                        memo[v][z]=need(i,v,z);
                        when[v][z]=tag;
                    }
                    C=min(C,b-memo[v][z]);
                    int limit=min(K-sum,prefix);
                    if(C<min(b,lam*(i-1))){
                        if(C<m-t)continue;
                        int first=i-1-(C-(m-t))/lam;
                        int extra=min((i-1)*(b-C),first*(b-C+lam*(i-1-first)));
                        if(i*v+extra>limit)continue;
                    }
                    int &val=cost[v][C][z];
                    if(val==INF)keys[v].push_back(C*N+z);
                    val=min(val,sum+v);
                }
            }
            layer.clear();
            for(int v=0;v<=t;v++){
                auto &ids=keys[v];
                if(ids.empty())continue;
                sort(ids.rbegin(),ids.rend());
                array<int,N> cheap;
                cheap.fill(INF);
                for(int id:ids){
                    int cap=id/N,z=id%N;
                    int &value=cost[v][cap][z];
                    if(value<cheap[z]){
                        layer.push_back({v,z,cap,value});
                        for(int h=z;h>=1 && cheap[h]>value;h--)cheap[h]=value;
                    }
                    value=INF;
                }
                ids.clear();
            }
        }
        int best=K+1;
        for(auto r:layer)best=min(best,r.paid);
        return K-best;
    }
};
// The verified bound can be used with any tighter cap, so every branch
// needs only the rows on which that cap has actually decreased.
int proof[N][N];
int branches,filters,rows,splits;

int initial(int K,int t,int d,int size){
    long long slack=1LL*size*size*K-T(size*t+d);
    int a=K/2;
    while(a>=0 && 1LL*a*(K-a)>slack)a--;
    return a;
}

void branch(int t,int d,int m,int M,int a,int l,int h){
    int K=price(t,d)-1;
    if(l>a || l>h)return;
    h=min(h,a);
    branches++;
    for(int s:{2,4,7,10,14,3,5,1,20,30,45,60}){
        if(t>4 && s>14)break;
        while(a>=l){
            Gate test{m,M,t,d,K,s,a,l,h};
            int next=test.run();
            filters++;
            if(next>=a)break;
            // A separate ledger tracks every size and possible first value.
            for(int size=m;size<=M;size++)for(int first=l;first<=h;first++){
                int &bound=proof[size][first];
                assert(bound<=a);
                bound=min(bound,next);
            }
            cout<<m<<'\t'<<M<<'\t'<<t<<'\t'<<d<<'\t'<<K<<'\t'
                <<l<<'\t'<<h<<'\t'<<a<<'\t'<<s<<'\t'<<next<<'\n';
            rows++;
            a=next;
        }
    }
    if(a<l)return;
    h=min(h,a);
    if(l<h){
        int mid=(l+h)/2;
        branch(t,d,m,M,a,l,mid);
        branch(t,d,m,M,a,mid+1,h);
    }else if(m<M){
        int mid=(m+M)/2;
        splits++;
        branch(t,d,m,mid,a,l,h);
        branch(t,d,mid+1,M,a,l,h);
    }else{
        cerr<<"Unresolved "<<t<<" "<<d<<" "<<m<<" "<<a<<" "<<l<<endl;
    }
}

int main(){
    for(auto &x:cost)for(auto &y:x)fill(begin(y),end(y),INF);
    cout<<"n\tN\tt\tdelta\tK\tlo\thi\tbefore\tslope\tafter\n";
    int targets=0,sizes=0;
    for(int t=1;t<=124;t++)for(int d=1;d<=124;d++){
        if(price(t,d)==price(t,d-1))continue;
        int m=max({t+2,4,d+1});
        while(m*(m-t)<T(t))m++;
        if(m>125)continue;
        int K=price(t,d)-1,a=-1;
        for(int z=m;z<=125;z++){
            int upper=initial(K,t,d,z);
            a=max(a,upper);
            fill(proof[z],proof[z]+t+1,upper);
            sizes++;
        }
        branch(t,d,m,125,a,0,t);
        for(int z=m;z<=125;z++)for(int f=0;f<=t;f++){
            if(proof[z][f]>=f){
                cerr<<"Coverage failed: "<<t<<" "<<d<<" "<<z<<" "<<f<<endl;
                return 1;
            }
        }
        targets++;
    }
    cerr<<"thresholds="<<targets<<" sizes_with_threshold="<<sizes
        <<" nodes="<<branches<<" size_splits="<<splits
        <<" gates="<<filters<<" strict_reductions="<<rows<<endl;
    if(targets!=925)return 1;
}
