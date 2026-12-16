#include "mosaic.hpp"
constexpr int N=505;
auto& V=v;
auto& E=h;
struct Plan {
    int a[N]={};int g,e;long long c;
    void assess(){
        long long carry=0;c=C0;g=Q;e=0;bool seen[N]={};
        for(int i=1;i<=n;i++){
            int u=a[i];assert(u>=1&&u<=n&&!seen[u]&&i>=V[u].l&&i<=V[u].r);
            for(int t:V[u].pre)assert(seen[t]);seen[u]=true;
            c+=V[u].p*carry;carry+=V[u].o;g+=E[a[i-1]][u].g;e+=E[a[i-1]][u].e;
        }
    }
    long double score()const{return Value(c,g,e).score();}
};
#include "strip.hpp"
int main(){
    using namespace rotation_frontier;
    string name,key;int N0,stages;
    Table t,f;
    cout<<setprecision(12)<<fixed<<"case,stage,k,rows,rotations,same_order,feasible,delta,us\n";
    while(cin>>name>>N0>>stages){
        read(name);assert(n==N0);
        for(int phase=0;phase<stages;phase++){
            cin>>key;
            for(int i=1;i<=n;i++)cin>>a[i];
            a[n+1]=0;
            auto old=check();
            t.build(n,a,v);
            Plan root;copy_n(a,n+1,root.a);root.assess();
            for(int k:{8,16,24,32,64}){
              f.rows.clear();f.total=f.first=0;
              for(auto r:t.rows)if(r.h<=k){
                  r.w=min(k,r.w);f.total+=r.w;r.end=f.total;f.rows.push_back(r);
                  if(r.h==1)f.first+=r.w;
              }
              auto edge=[&](int x,int y){
                  auto u=h[a[x]][a[y]];
                  return Wide(B)*(500000LL*u.g-1LL*old.g*u.e);
              };
              auto best=tile(n,f,po,pp,500000LL*old.g,edge);
              int rep=3;
              auto t0=chrono::steady_clock::now();Plan dest;bool legal=false;
              for(int j=0;j<rep;j++){dest=root;legal=Strip::apply(dest,k);}
              double usec=chrono::duration<double,micro>(chrono::steady_clock::now()-t0).count()/rep;
              auto num=Wide(B)*(500000LL*(dest.g-old.g)-1LL*old.g*(dest.e-old.e))-Wide(500000)*old.g*(dest.c-old.c);
              assert(num==best.value);
              int equal=1;for(int i=1;i<=n;i++)equal&=dest.a[i]==a[best.ranks[i]];
              cout<<name<<","<<key<<","<<k<<","<<f.rows.size()<<","<<f.total<<","<<equal<<","<<legal<<","<<(legal?dest.score()-old.score():0.)<<","<<usec<<"\n";
            }
        }
    }
}
