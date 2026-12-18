// Prepended with the fast input and ordinary legality check from whole.cpp by mosaic.py.
#include "mosaic.hpp"
#include <random>
#include <functional>
using rotation_frontier::Wide;
static Wide weights[505][505];
void tiny(){
    mt19937 rnd(55712468);rotation_frontier::Table table;int leaves=0,ok=0;
    for(int z=0;z<448;z++){
        n=1+z%8;int k[10][10]={},q[10]={},p[10]={},o[10]={};int rate=rnd()%7;
        for(int i=1;i<=n;i++){
            a[i]=i;v[i].pre.clear();v[i].l=z%3?1:1+rnd()%i;v[i].r=z%3?n:i+rnd()%(n-i+1);
            o[i]=o[i-1]+rnd()%31;p[i]=p[i-1]+1+rnd()%10;
            for(int j=1;j<=n;j++)k[j][i]=int(rnd()%809)-320;
            for(int j=1;j<i;j++)if(rnd()%11==0)v[i].pre.push_back(j);
        }
        table.build(n,a,v);
        auto sol=rotation_frontier::tile(n,table,o,p,rate,[&](int x,int y){return k[x][y];});
        auto score=[&](int* ord){
            int r=0,x=0,seen=0;
            for(int i=1;i<=n;i++){
                int y=ord[i];if(i<v[y].l||i>v[y].r||(seen&(1<<y)))return -1000000000;
                for(int h:v[y].pre)if(!(seen&(1<<h)))return -1000000000;
                seen|=1<<y;
                r+=k[ord[i-1]][y]-rate*x*(p[y]-p[y-1]);x+=o[y]-o[y-1];
            }
            return r;
        };
        int optimum=score(a);
        function<void(int)> walk=[&](int u){
            if(u==n){
                leaves++;int obj=score(q);ok+=obj>-1000000000;optimum=max(optimum,obj);return;
            }
            q[u+1]=u+1;walk(u+1);
            for(int b=u+1;b<n;b++)for(int d=b+1;d<=n;d++){
                int i=u;
                for(int j=b+1;j<=d;j++)q[++i]=j;
                for(int j=u+1;j<=b;j++)q[++i]=j;
                walk(d);
            }
        };
        walk(0);
        assert(score(sol.ranks.data())==optimum&&optimum-score(a)==sol.value);
    }
    cerr<<"tiny 448 leaves "<<leaves<<" legal "<<ok<<"\n";
}
int main(){
    tiny();
    string s,key;int N;
    rotation_frontier::Table t;
    cout<<"case,stage,rows,rotations,parts,contacts,tangent,legal,delta,dg,de,dc,whole_us\n"<<setprecision(13);
    while(cin>>s>>N){
        read(s);assert(n==N);
        for(int iter=0;iter<3;iter++){
            cin>>key;for(int i=1;i<=n;i++)cin>>a[i];a[n+1]=0;
            Value before=check();
            auto start=chrono::steady_clock::now();
            t.build(n,a,v);
            auto edge=[&](int x,int y){
                auto k=h[a[x]][a[y]];
                return Wide(B)*(500000LL*k.g-1LL*before.g*k.e);
            };
            auto ans=rotation_frontier::tile(n,t,po,pp,500000LL*before.g,edge);
            double us=chrono::duration<double,micro>(chrono::steady_clock::now()-start).count();
            int perm[505];for(int i=1;i<=n;i++)perm[i]=a[ans.ranks[i]];
            copy_n(perm+1,n,a+1);Value after=check();
            int dg=after.g-before.g,de=after.e-before.e;long long dc=after.c-before.c;
            Wide top=Wide(B)*(500000LL*dg-1LL*before.g*de)-Wide(500000)*before.g*dc;
            assert(top==ans.value&&top>=0);
            long double val=(long double)top/(500000.L*before.g*B);
            cout<<s<<','<<key<<','<<t.rows.size()<<','<<t.total<<','<<ans.moved<<','<<ans.touching<<','<<val<<','<<(after.c<=B)<<','<<after.score()-before.score()<<','<<dg<<','<<de<<','<<dc<<','<<us<<'\n';
            if(ans.value>0){cerr<<s<<' '<<key;for(int j=1;j<=n;j++)cerr<<' '<<a[j];cerr<<'\n';}
        }
    }
}
