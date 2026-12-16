#include "near.hpp"
using near_order::Wide;
template<int K> bool covered(int n,const int* p,const int* q){
    int at[505],m=0;
    for(int i=1;i<=n;i++)at[p[i]]=i;
    for(int j=1;j<=n;j++){
        int x=at[q[j]];
        if(x+K<=m)return false;
        m=max(m,x);
    }
    return true;
}
template<int K> void tiny(){
    mt19937 gen(1739831+K);
    int tested=0,tours=0;
    for(int t=0;t<88;t++){
        int n=1+t%8;int p[12],q[12];
        iota(p,p+n+1,0);iota(q,q+n+1,0);
        for(int i=1;i<=n;i++){
            v[i]={1,n,int(gen()%13+1),int(gen()%11+1),{}};
            if(t%3){
                v[i].l+=gen()%i;v[i].r-=gen()%(n-i+1);
                for(int j=1;j<i;j++)if(gen()%11==0)v[i].pre.push_back(j);
            }
            for(int j=1;j<=n;j++)h[i][j]={int(gen()%301),int(gen()%40)};
        }
        auto edge=[](int x,int y){return h[x][y].g-12*h[x][y].e;};
        int rate=gen()%4;
        auto score=[&](const int* x){
            int o=0,g=0;bool seen[12]={};
            for(int i=1;i<=n;i++){
                int y=x[i];if(seen[y]||v[y].l>i||v[y].r<i)return -1000000000;
                for(int a:v[y].pre)if(!seen[a])return -1000000000;
                seen[y]=true;
                g+=edge(x[i-1],y)-rate*o*v[y].p;o+=v[y].o;
            }
            return g;
        };
        int best=-1000000000;
        do{
            if(covered<K>(n,p,q)){tours++;best=max(best,score(q));}
        }while(next_permutation(q+1,q+n+1));
        auto z=near_order::optimize<K>(n,p,v,rate,edge);
        assert(z.value==best&&covered<K>(n,p,z.order.data())&&score(z.order.data())==best);tested++;
    }
    cerr<<K<<" tests "<<tested<<" tours "<<tours<<'\n';
}
int main(){
    tiny<1>();tiny<2>();tiny<4>();tiny<7>();
    string c,prev;int i,N;
    cout<<setprecision(14);
    while(cin>>c>>i>>N){
        if(c!=prev){read(c);prev=c;}
        assert(n==N);int p[505]={},q[505]={};
        for(int j=1;j<=n;j++)cin>>p[j];
        for(int j=1;j<=n;j++)cin>>q[j];
        auto old=inspect(p),goal=inspect(q);
        auto edge=[&](int x,int y){auto r=h[x][y];return Wide(B)*(500000LL*r.g-1LL*old.g*r.e);};
        auto value=[&](Value x){
            return Wide(B)*(500000LL*(x.g-Q)-1LL*old.g*x.e)-Wide(500000)*old.g*(x.c-C0);
        };
        auto start=chrono::steady_clock::now();
        auto r=near_order::optimize<7>(n,p,v,500000LL*old.g,edge);
        auto x=r.order.data();
        auto z=inspect(x);
        auto us=chrono::duration<double,micro>(chrono::steady_clock::now()-start).count();
        assert(covered<7>(n,p,x)&&r.value==value(z)&&r.value>=value(old));
        bool cover=covered<7>(n,p,q);assert(!cover||r.value>=value(goal));
        cout<<c<<' '<<i<<' '<<cover<<' '<<(z.c<=B)<<' '<<(r.value>value(old))<<' '<<us<<' '<<z.score()-old.score()<<' '<<goal.score()-old.score();
        for(int j=1;j<=n;j++)cout<<' '<<x[j];cout<<'\n';
    }
}
