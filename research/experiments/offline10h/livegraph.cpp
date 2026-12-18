// Exact integer affine objective on the observed directed prefix transitions.
#include <cstdio>
#include <vector>
#include <cassert>
#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
#include <ctime>
#include <chrono>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
using namespace std;
using I=long long;using Wide=__int128_t;
const int N=505;
struct Set {
   array<uint64_t,8> bits;
   uint64_t hash;
   int head,out,produced;
};
struct Link {
   int dest,prev,last,chainOut,chainIn;
   Wide val;
};
struct Path {int prev,last;};
int n,Q,O[N],P[N],S[N][N],R[N][N];I C0,B;
uint64_t code[N];
struct Engine{
  vector<int> table,heads,old,newer;
  vector<Link> X,Y;
  vector<Set> A,Z;
  vector<vector<Path>> back;
  int mask;I scans=0,sets=1,links=0;
  void init(int rows){
    int cap=16;while(cap<rows*3)cap*=2;
    table.resize(cap);mask=cap-1;
    A.reserve(rows);Z.reserve(rows);X.reserve(rows);Y.reserve(rows);
    A.push_back({{},0,0,-1,0});X.push_back({0,-1,0,-1,-1,0});
    old.resize(rows);newer.resize(rows);back.resize(n+1);
  }
  int append(int a,int x,int denom,int tag){
    auto& s=A[a];
    for(int q=s.out;q>=0;q=Y[q].chainOut)if(Y[q].last==x)return Y[q].dest;
    const int seq=Y.size();
    uint64_t h=s.hash^code[x];
    int idx=h&mask;
    array<uint64_t,8> k=s.bits;
    auto bit=1ULL<<(x&63);
    assert(!(k[x>>6]&bit));
    k[x>>6]|=bit;
    while(table[idx]!=-1&& (Z[table[idx]].hash!=h||Z[table[idx]].bits!=k))idx=(idx+1)&mask;
    if(table[idx]==-1){table[idx]=int(Z.size());Z.push_back({k,h,-1,-1,s.produced+O[x]});}
    int z=table[idx],best=-1;Wide val=0;
    for(int j=s.head;j>=0;j=X[j].chainIn){
        scans++;
        int v=X[j].last;
        Wide t=X[j].val+Wide(B)*(I(500000)*S[v][x]-I(denom)*R[v][x]);
        if(best<0||t>val)best=j,val=t;
    }
    assert(best>=0);
    val-=Wide(500000)*denom*s.produced*P[x];
    Y.push_back({z,best,x,s.out,Z[z].head,val});
    s.out=seq;Z[z].head=seq;
    return z;
  }
  void solve(int rows,vector<unsigned short>& orders,int denom){
    init(rows);
    for(int t=1;t<=n;t++){
        fill(table.begin(),table.end(),-1);Z.clear();Y.clear();
        for(int j=0;j<rows;j++)newer[j]=append(old[j],orders[(t-1)*rows+j],denom,t);
        sets+=Z.size();links+=Y.size();
        back[t].resize(Y.size());
        for(int j=0;j<(int)Y.size();j++)back[t][j]={Y[j].prev,Y[j].last};
        A.swap(Z);X.swap(Y);old.swap(newer);
    }
    assert(A.size()==1);
    int best=0;
    for(int i=1;i<(int)X.size();i++)if(X[i].val>X[best].val)best=i;
    vector<int> sol(n+1);
    Wide val=X[best].val;
    for(int i=n;i>0;i--){auto d=back[i][best];sol[i]=d.last;best=d.prev;}
    I o=0,c=0;int g=0,r=0;
    for(int i=1;i<=n;i++){
        int x=sol[i];g+=S[sol[i-1]][x];r+=R[sol[i-1]][x];c+=o*P[x];o+=O[x];
    }
    assert(val==Wide(B)*(I(500000)*g-I(denom)*r)-Wide(500000)*denom*c);
    printf("%lld %lld %lld %d %lld %d %d",sets,links,scans,int(X.size()),c+C0,g,r);
    for(int i=1;i<=n;i++)printf(" %d",sol[i]);
  }
};
int main(){
#ifdef _WIN32
 _setmode(_fileno(stdin),_O_BINARY);
#endif
 auto get=[](void* a,int k,int l){if(fread(a,k,l,stdin)!=size_t(l))abort();};
 int count;get(&n,4,1);get(&Q,4,1);get(&count,4,1);get(&C0,8,1);get(&B,8,1);
 assert(n>=2&&n<501);
 get(O+1,4,n);get(P+1,4,n);
 for(int i=1;i<=n;i++)get(S[i]+1,4,n);
 for(int i=1;i<=n;i++)get(R[i]+1,4,n);
 uint64_t seed=7172873217213ULL;
 for(int i=1;i<=n;i++){seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;code[i]=seed;}
 for(int it=0;it<count;it++){
    int m,denom;get(&m,4,1);get(&denom,4,1);
    vector<unsigned short> orders(m*n);get(orders.data(),2,m*n);
    auto t=chrono::steady_clock::now();
    Engine e;e.solve(m,orders,denom);
    printf(" %.9f\n",chrono::duration<double>(chrono::steady_clock::now()-t).count());fflush(stdout);
 }
 return 0;
}
