// Independent reverse checks of specific necessary inequalities, never reads routes.
// With "curves": each line gives (m,0,0,A,lambda,0,0,K,mu,L_1..L_m,U_1..U_m).
// Otherwise: (m,q,p,free,lambda,t,R) for one of the two fixed proof targets.
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

constexpr int N = 126;
constexpr int inf = 20000;
static int cache[N*N][N], generation[N*N][N];
static int cost[N][N][N];
struct Node { int b, z, cap, paid; };

int main(int argc,char**) {
    int m,q,p,free,lam,t,R,stamp=0;
    for (auto &row:cost) for (auto &col:row) fill(begin(col),end(col),inf);
    while(cin>>m>>q>>p>>free>>lam>>t>>R) {
        assert(1<=m&&m<=125);
        int K = m==125 ? 4175 : 1026, H = m==125 ? 4358 : 1026;
        if(argc>1) {
            cin>>K;
            H=K;
            assert(K>=0&&K<=m*m);
        } else assert(m==125 || m==61);
        assert(0<=q && 0<=R && q+R<=t && t<m && lam>0 && free>=0 && p>=0);
        stamp++;
        const int cutoff=(m-t)/lam+1;
        const bool curves = argc>1;
        int mu=lam;
        int U[N],L[N],prefixQ[N];
        int prices[N][N];
        if(curves) {
            cin>>mu;
            for(int i=1;i<=m;i++)cin>>L[i];
            for(int i=1;i<=m;i++)cin>>U[i];
            assert(mu>0&&mu<=m+10 && lam<=m+10 && q==0 && p==0);
            for(int i=1;i<=m;i++) {
                assert(0<=L[i]&&L[i]<=U[i]&&U[i]<=m);
                if(i>1)assert(L[i]<=L[i-1]&&U[i]<=U[i-1]);
            }
            int low=0;
            for(int j=1;j<=m;j++) {
                prefixQ[j]=low;
                low=max(low,j-(m-U[j])/mu);
                for(int v=0;v<=U[j];v++) {
                    int top=0;
                    for(int f=j;f<=m;f++)
                        top=max(top,lam*min(v,U[f])-(m-f));
                    prices[j][v]=top;
                }
            }
        }
        int column = 0;
        auto minD = [&](int E,int z,int b) {
            if (E<=0) return 0;
            int key=curves ? b : E;
            if (generation[key][z]==stamp) return cache[key][z];
            int lines=min((E+z-1)/z,R+1);
            int l=0,h=m+1;
            if(curves) {
                l=-1;
                h=b+1;
                while(l+1<h) {
                    int d=(l+h)/2,need=0;
                    int v=0;
                    for(int j=m;j>=1 && need<=free;j--) {
                        int due=E-(j-1)*z-prefixQ[j]*max(0,m-column+1-z);
                        v=max(v,L[j]);
                        if(due>0) {
                            while(v<=U[j] && lam*v*d+prices[j][v]*(b-d)<lam*due)v++;
                            if(v>U[j]) {need=free+1;break;}
                        }
                        need+=v;
                    }
                    if(need>free)l=d;
                    else h=d;
                }
            } else if (cutoff*lines<=free) h=0;
            else if (lines<=free) {
                while (l+1<h) {
                    int d=(l+h)/2, need=0;
                    for (int r=0;r<lines;++r) need+=min(cutoff,(E-r*z+d-1)/d);
                    if (need<=free) h=d;
                    else l=d;
                }
            }
            generation[key][z]=stamp;
            return cache[key][z]=h;
        };
        vector<Node> layer{{m,0,m,0}};
        array<vector<int>,N> seen;
        long long visits=0;
        for (int i=m;i>=1 && !layer.empty();--i) {
            if(curves)stamp++;
            column=i;
            for(auto [old,znext,cap,sum]:layer) {
                int low=max(0,m-(K-sum)/i);
                for (int b=low;b<=old;++b) {
                    int z=max(1,1+znext-mu*(old-b));
                    int allowed=min({b,lam*(i-1),b<=cap ? b : cap-lam});
                    if(allowed<0) continue;
                    int E=m*(b-i+1)-H-p*b-q*(m-i+1);
                    allowed=min(allowed,b-minD(E,z,b));
                    if(allowed<0) continue;
                    int paid=sum+m-b;
                    if (allowed<min(b,lam*(i-1))) {
                        int j=i-1-allowed/lam;
                        int slack=min((i-1)*(b-allowed),j*(b-allowed%lam));
                        if(paid+(i-1)*(m-b)+slack>K) continue;
                    }
                    int &v=cost[b][allowed][z];
                    if(v==inf) seen[b].push_back(allowed*N+z);
                    v=min(v,paid);
                }
            }
            layer.clear();
            for(int b=0;b<=m;b++) {
                auto &pool=seen[b];
                sort(pool.rbegin(),pool.rend());
                array<int,N> cheapest;
                cheapest.fill(inf);
                for(int key:pool) {
                    int cap=key/N, z=key%N;
                    int &paid=cost[b][cap][z];
                    if(paid<cheapest[z]) {
                        layer.push_back({b,z,cap,paid});
                        for(int u=z;u>=1 && paid<cheapest[u];--u) cheapest[u]=paid;
                    }
                    paid=inf;
                }
                pool.clear();
            }
            visits+=layer.size();
        }
        int best=K+1;
        for(auto v:layer)best=min(best,v.paid);
        cout<<K-best<<" "<<visits<<endl;
    }
}
