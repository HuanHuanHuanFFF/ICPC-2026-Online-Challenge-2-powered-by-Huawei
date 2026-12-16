#include "twolayer.hpp"
#include <numeric>
#include <random>
bool single(int n,const int* p,const int* q){
    int pos[505];for(int i=1;i<=n;i++)pos[p[i]]=i;
    for(int i=1;i<=n;){
        if(p[i]==q[i]){++i;continue;}
        int j=pos[q[i]];
        if(j<=i)return false;
        int l=1;
        while(i+l<=n&&j+l<=n&&p[j+l]==q[i+l])l++;
        for(int r=0;r<j-i;r++)if(q[i+l+r]!=p[i+r])return false;
        i=j+l;
    }
    return true;
}
void tiny(){
    int tries=0,ok=0;mt19937 rng(73316449);
    for(int n=1;n<=9;n++){
        int p[12]={},q[12]={},a[12]={},at[12];
        iota(p,p+n+1,0);iota(q,q+n+1,0);iota(a,a+n+1,0);
        vector<vector<int>> cand;
        do{
            if(single(n,p,a))cand.emplace_back(a,a+n+1);
        }while(next_permutation(a+1,a+n+1));
        auto valid=[&](const int* x){
            bool seen[12]={};
            for(int i=1;i<=n;i++){
                int y=x[i];if(i<v[y].l||i>v[y].r)return false;
                for(int j:v[y].pre)if(!seen[j])return false;
                assert(y>=1&&y<=n&&!seen[y]);seen[y]=true;
            }
            return true;
        };
        auto test=[&](bool structure){
            for(int i=1;i<=n;i++)at[q[i]]=i;
            for(int i=1;i<=n;i++){
                v[i]={1,n,1,1,{}};
                if(!structure)continue;
                v[i].l+=rng()%min(i,at[i]);v[i].r-=rng()%(n-max(i,at[i])+1);
                for(int x=1;x<i;x++)if(at[x]<at[i]&&rng()%6==0)v[i].pre.push_back(x);
            }
            assert(valid(p)&&valid(q));
            bool exists=false;
            for(auto& u:cand)if(valid(u.data())&&single(n,q,u.data())){exists=true;break;}
            auto r=twolayer::bridge(n,p,q,v);
            assert(r.ok==exists);
            if(r.ok){
                const int* x=r.middle.data();
                assert(valid(x)&&single(n,p,x)&&single(n,x,q)&&single(n,q,x));
                ok++;
            }
            tries++;
        };
        if(n<=7)do{test(false);}while(next_permutation(q+1,q+n+1));
        for(int z=0;z<400;z++){shuffle(q+1,q+n+1,rng);test(true);}
    }
    cerr<<"tiny "<<tries<<" yes "<<ok<<"\n";
}
int main(){
    tiny();
    cout<<"case,group,index,r,one,dec,largest,parts,expanded,branches,two,budget,delta,goal,us,feegap\n"<<setprecision(13);
    string c,g;int N,k;
    while(cin>>c>>N>>k){
        read(c);assert(N==n);
        for(int t=0;t<k;t++){
            int id,one;cin>>g>>id>>one;
            int p[505]={},q[505]={};
            for(int i=1;i<=n;i++)cin>>p[i];
            for(int i=1;i<=n;i++)cin>>q[i];
            if(g!="wait"&&g!="burst")continue;
            auto old=inspect(p),goal=inspect(q);
            assert(old.c<=B&&goal.c<=B&&one==single(n,p,q)&&one==single(n,q,p));
            auto before=chrono::steady_clock::now();
            auto b=twolayer::bridge(n,p,q,v);
            auto us=chrono::duration<double,micro>(chrono::steady_clock::now()-before).count();
            bool budget=false;long double delta=0;long long gap=0;
            if(b.ok){
                auto x=b.middle.data();
                assert(single(n,p,x)&&single(n,x,q)&&single(n,q,x));
                auto score=inspect(x);
                budget=score.c<=B;delta=score.score()-old.score();gap=score.c-old.c;
                if(!one){
                    cerr<<"mid "<<c<<' '<<id;
                    for(int i=1;i<=n;i++)cerr<<' '<<x[i];
                    cerr<<'\n';
                }
            }else assert(!one);
            cout<<c<<','<<g<<','<<id<<','<<mask(p,q).size()<<','<<one<<','<<b.longest<<','<<b.largest<<','<<b.parts<<','<<b.visited<<','<<b.branches<<','<<b.ok<<','<<budget<<','<<delta<<','<<goal.score()-old.score()<<','<<us<<','<<gap<<'\n';
        }
    }
}
