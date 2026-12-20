// Replay a proposed bound from the opposite direction. No routes enter this file.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;
const int N=126, INF=1000000000;
int pending[N][N], epoch[N][N], period;
int charge[N][N], q[N], lo[N], hi[N];
int price[N][N][N];
struct State { int last,prefix,wait,cost; };

int main(){
    int m,K,A,lam,mu,limit;
    for(auto &a:price) for(auto &b:a) fill(begin(b),end(b),INF);
    while(cin>>m>>K>>A>>lam>>mu>>limit){
        assert(1<=m && m<N && lam>0 && mu>0 && K>=0 && limit<=K);
        for(int j=1;j<=m;j++) cin>>lo[j];
        for(int j=1;j<=m;j++) cin>>hi[j];
        // Invert the two supporting lines separately from their corner data.
        for(int j=1;j<=m;j++) {
            assert(0<=lo[j] && lo[j]<=hi[j] && hi[j]<=m);
            if(j>1) assert(lo[j-1]>=lo[j] && hi[j-1]>=hi[j]);
            q[j]=0;
            for(int f=1;f<j;f++)
                while(mu*(f-q[j])>m-hi[f]) ++q[j];
            for(int v=lo[j];v<=hi[j];v++){
                // Split by last f at which U_f>=v.
                int f=j;
                while(f<m && hi[f+1]>=v)++f;
                charge[j][v]=max(0,lam*v-(m-f));
                for(int h=f+1;h<=m;h++)
                    charge[j][v]=max(charge[j][v],lam*hi[h]-(m-h));
            }
        }
        vector<State> states{{0,0,0,0}};
        for(int i=1;i<=m && !states.empty();i++){
            ++period;
            auto need = [&](int b,int prefix){
                if(epoch[b][prefix]==period)return pending[b][prefix];
                epoch[b][prefix]=period;
                int lhs=m*(b-i+1)-K;
                if(lhs<=0)return pending[b][prefix]=0;
                // Requested Z is one plus the required future waiting time.
                int bad=-1,good=m-i+1;
                while(good-bad>1){
                    int mid=(bad+good)/2;
                    int v=0,spent=0;
                    for(int j=m;j>=1 && spent<=A;j--){
                        v=max(v,lo[j]);
                        ll amount=ll(lam)*(lhs-q[j]*(m-i+1)-(j-1-q[j])*(mid+1));
                        while(v<=hi[j] && ll(lam)*v*(b-prefix)+ll(charge[j][v])*prefix<amount)++v;
                        if(v>hi[j]) {spent=A+1;break;}
                        spent+=v;
                    }
                    if(spent>A)bad=mid;
                    else good=mid;
                }
                return pending[b][prefix]=good;
            };
            vector<vector<int>> touched(m+1);
            for(auto st:states){
                for(int b=max(st.last,st.cost+m-limit);b<=m;b++){
                    int w=st.wait ? st.wait+mu*(b-st.last)-1 : 0;
                    if(w>m-i)break;
                    w=max(w,need(b,st.prefix));
                    if(w>m-i)continue;
                    int p=min(b,st.prefix+lam);
                    int &fee=price[b][p][w];
                    if(fee==INF)touched[b].push_back(p*N+w);
                    fee=min(fee,st.cost+m-b);
                }
            }
            states.clear();
            for(int b=0;b<=m;b++){
                auto &keys=touched[b];
                sort(keys.begin(),keys.end());
                // Fenwick prefix minima over earlier, hence no larger, P.
                int fen[N+1];
                fill(fen,fen+N+1,INF);
                for(int key:keys){
                    int p=key/N,w=key%N;
                    int &fee=price[b][p][w];
                    int earlier=INF;
                    for(int u=w+1;u;u-=u&-u)earlier=min(earlier,fen[u]);
                    if(earlier>fee){
                        states.push_back({b,p,w,fee});
                        for(int u=w+1;u<=N;u+=u&-u)fen[u]=min(fen[u],fee);
                    }
                    fee=INF;
                }
            }
        }
        cout<<(states.empty() ? "excluded" : "admitted")<<endl;
    }
}
