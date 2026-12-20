// Independent forward proof of one reverse trace row at a time.
// Inputs are certificate parameters only. No instance or route is read.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

constexpr int MAX=126, INF=1000000000;
int fee[MAX][MAX][MAX], marked[MAX][MAX], demand[MAX][MAX], stamp;
long long transitions=0;
int formula(int t,int d){
    auto tri=[](int x){return x*(x+1)/2;};
    return tri(t)+min({tri(d),(t+1)/2+tri((d+1)/2),t+1});
}
struct Entry { int v,P,W,paid; };

int check(int n,int N,int t,int delta,int K,int lo,int hi,int A,int s,int after){
    assert(4<=n&&n<=N&&N<=125&&1<=t&&t+2<=n&&0<delta&&delta<n);
    assert(0<=lo&&lo<=hi&&hi<=t&&lo<=A&&A<=K/2&&s>0&&s<=125);
    assert(K==formula(t,delta)-1&&-1<=after&&after<A);
    // Keep the full K domain, so a negative result certifies that the
    // admissible set is empty, not only that a proposed bound is safe.
    const int limit=K;
    int U[MAX]{},px[MAX]{},qy[MAX]{},cap[MAX]{};
    for(int j=1;j<=t;j++){
        cap[j]=K-formula(t-j,delta);
        int allowed=min(A,cap[j]);
        if(allowed<lo) return -1;
        // Largest possible constant j-prefix, with its first entry >= lo.
        if(j<=hi) {
            U[j]=min(hi,allowed/j);
            while(max(lo,U[j])+(j-1)*U[j]>allowed) --U[j];
            if(j>1) U[j]=min(U[j],U[j-1]);
        }
    }
    cap[t+1]=limit;
    for(int h=0;h<=t;h++){
        for(int f=1;f<=t;f++)
            px[h]=max(px[h],s*min(h,U[f])-(n-f));
        for(int f=1;f<=h;f++)
            qy[h]=max(qy[h],s*f-(n-U[f]));
    }
    vector<Entry> layer{{t,0,0,0}};
    for(int i=1;i<=t+1 && !layer.empty();i++){
        stamp++;
        // With fixed v and P the unknown is the future suffix value Z.
        auto required=[&](int v,int P){
            if(marked[v][P]==stamp) return demand[v][P];
            marked[v][P]=stamp;
            int x=t+1-i-v, E=n*x+delta;
            if(x<0)return demand[v][P]=0;
            int bad=-1,good=n-i+1;
            // Z=wait+1. Test the envelope separately at n and N.
            while(good-bad>1){
                int wait=(bad+good)/2,z=wait+1;
                int used=0,y=0;
                for(int r=min(t,(E-1)/z);r>=0;r--){
                    if(!r)y=max(y,lo);
                    const int right=s*r*z+qy[r]*(n-i+1-z);
                    const int tilt=s*(max(0,r-v)-x)+qy[r];
                    while(y<=U[r+1]){
                        int base=s*y*(n-v-P)+px[y]*P+right;
                        int extra=tilt+s*max(0,y-i+1)+px[y];
                        if(base>=s*E || base+(N-n)*extra>=s*E)break;
                        ++y;
                    }
                    if(y>U[r+1]) {used=A+1;break;}
                    used+=y;
                    if(used>A)break;
                }
                if(used>A)bad=wait;
                else good=wait;
            }
            return demand[v][P]=good;
        };
        vector<vector<int>> todo(t+1);
        for(auto e:layer){
            int top=min({e.v,cap[i]-e.paid,limit-e.paid,i>t?0:t});
            for(int v=top;v>=0;v--){
                ++transitions;
                int w=e.W ? e.W-1+s*(e.v-v) : 0;
                if(w>n-i)break;
                w=max(w,required(v,e.P));
                if(w>n-i)continue;
                int payment=e.paid+v;
                // Any open demand must be met before the zero tail if it
                // cannot be met by the final entry. Such a prefix costs extra.
                if(w+s*v>n-i && w){
                    int r=t-i;
                    if(w>r)continue;
                    int lower=min(s*w*v,r*(w+s*v-r));
                    if(s*(limit-payment)<lower)continue;
                }
                int P=min(n-v,e.P+s);
                int &best=fee[v][P][w];
                if(best==INF)todo[v].push_back(P*MAX+w);
                best=min(best,payment);
            }
        }
        layer.clear();
        for(int v=0;v<=t;v++){
            if(todo[v].empty())continue;
            sort(todo[v].begin(),todo[v].end());
            int fen[MAX+1];
            fill(begin(fen),end(fen),INF);
            for(int key:todo[v]){
                int P=key/MAX,w=key%MAX;
                int &payment=fee[v][P][w];
                int old=INF;
                for(int u=w+1;u;u-=u&-u)old=min(old,fen[u]);
                if(old>payment) {
                    layer.push_back({v,P,w,payment});
                    for(int u=w+1;u<=MAX;u+=u&-u)fen[u]=min(fen[u],payment);
                }
                payment=INF;
            }
        }
    }
    int best=K+1;
    for(auto e:layer)best=min(best,e.paid);
    return K-best;
}

int main(){
    for(auto &v:fee)for(auto &p:v)fill(begin(p),end(p),INF);
    int n,N,t,d,K,lo,hi,before,s,after;
    while(cin>>n>>N>>t>>d>>K>>lo>>hi>>before>>s>>after){
        transitions=0;
        int bound=check(n,N,t,d,K,lo,hi,before,s,after);
        cout<<bound<<' '<<transitions<<'\n';
        if(bound>after)return 1;
    }
}
