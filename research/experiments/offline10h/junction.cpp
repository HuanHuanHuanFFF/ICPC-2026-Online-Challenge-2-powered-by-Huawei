#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstring>
#include <cstdint>
#include <vector>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
using namespace std;
using L=long long;constexpr int N=505;
int n,Q,lo[N],hi[N],P[N],O[N],S[N][N],R[N][N];
L C0,cap;
vector<int> pred[N];
#include "junction.hpp"
using namespace Junction;
long long tick(){return chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now().time_since_epoch()).count();}
int main(){
#ifdef _WIN32
    _setmode(_fileno(stdin),_O_BINARY);
#endif
    auto rd=[](int *x,int count){if(fread(x,4,count,stdin)!=size_t(count))abort();};
    int m,h;rd(&n,1);rd(&m,1);rd(&h,1);rd(&Q,1);
    if(fread(&C0,8,1,stdin)!=1||fread(&cap,8,1,stdin)!=1)abort();
    for(auto x:{P,O,lo,hi})rd(x+1,n);
    for(int t=1;t<=n;t++)rd(S[t]+1,n);
    for(int t=1;t<=n;t++)rd(R[t]+1,n);
    for(int i=1;i<=m;i++){int u,v;rd(&u,1);rd(&v,1);pred[v].push_back(u);}
    vector<vector<int>> order(h,vector<int>(n+1));
    for(auto& a:order)rd(a.data()+1,n);
    int cases;rd(&cases,1);int rec=-1;
    while(cases--){
        int s,k,off,cut[K+1];rd(&s,1);rd(&k,1);rd(&off,1);
        assert(s>=0&&s<h&&k>=3&&k<=K+1);rd(cut,k);
        long long start=tick();if(rec!=s)warm(order[s].data()),rec=s;
        long long mid=tick();iterations=0;
        Solution candidate;
        bool ok=query(cut,k-1,off,candidate);
        long long stop=tick();
        printf("%d %d %d %d %lld %lld %lld",s,k,off,ok,mid-start,stop-mid,iterations);
        if(ok){
            printf(" %d %d %lld %.14f",candidate.g,candidate.e,candidate.cost,candidate.val);
            for(int i=1;i<=n;i++)printf(" %d",candidate.plan[i]);
        }
        puts("");
    }
}
