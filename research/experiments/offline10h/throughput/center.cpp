#include "center.hpp"
using twolayer::Wide;
void tiny(){
    int tested=0,valid=0;mt19937 rng(9843781);
    for(int n=1;n<=9;n++){
        int p[12]={},q[12]={},a[12]={},at[12],f[12][12]={};
        iota(p,p+n+1,0);iota(q,q+n+1,0);iota(a,a+n+1,0);
        vector<vector<int>> cand;
        do{
            if(single(n,p,a))cand.emplace_back(a,a+n+1);
        }while(next_permutation(a+1,a+n+1));
        auto test=[&](bool structure){
            for(int i=1;i<=n;i++)at[q[i]]=i;
            for(int i=1;i<=n;i++){
                v[i]={1,n,int(rng()%17+1),int(rng()%19+1),{}};
                for(int j=1;j<=n;j++)f[i][j]=int(rng()%3301)-1600;
                if(!structure)continue;
                v[i].l+=rng()%min(i,at[i]);v[i].r-=rng()%(n-max(i,at[i])+1);
                for(int x=1;x<i;x++)if(at[x]<at[i]&&rng()%6==0)v[i].pre.push_back(x);
            }
            int rate=rng()%5;
            auto edge=[&](int x,int y){return f[x][y];};
            const long long neg=-1000000000000LL;
            auto score=[&](const int* x){
                bool seen[12]={};long long total=0,c=0;
                for(int i=1;i<=n;i++){
                    int y=x[i];if(i<v[y].l||i>v[y].r)return neg;
                    for(int u:v[y].pre)if(!seen[u])return neg;
                    assert(y>=1&&y<=n&&!seen[y]);seen[y]=true;
                    total+=edge(x[i-1],y)-rate*c*v[y].p;c+=v[y].o;
                }
                return total;
            };
            long long best=neg;
            for(auto& u:cand)if(single(n,q,u.data()))best=max(best,score(u.data()));
            auto z=twolayer::center(n,p,q,v,rate,edge);
            assert(z.ok==(best!=neg));tested++;
            if(z.ok){
                const int* x=z.order.data();
                assert(x&&single(n,p,x)&&single(n,x,q)&&single(n,q,x));
                assert(z.value==best&&score(x)==best);
                valid++;
            }
        };
        if(n<=7)do{test(false);}while(next_permutation(q+1,q+n+1));
        for(int z=0;z<400;z++){shuffle(q+1,q+n+1,rng);test(true);}
    }
    cerr<<"tiny "<<tested<<" valid "<<valid<<'\n';
}
void write128(Wide x){
    if(x<0){cout<<'-';x=-x;}
    string digits;do{digits+=char('0'+x%10);x/=10;}while(x);
    reverse(digits.begin(),digits.end());cout<<digits;
}
int main(){
    tiny();cout<<"case,group,index,gap,den,states,branches,us,restored,valid,change,goal\n"<<setprecision(13);
    string c,g;int N,k;
    while(cin>>c>>N>>k){
        read(c);assert(N==n);
        for(int t=0;t<k;t++){
            int id,one;cin>>g>>id>>one;
            int p[505]={},q[505]={};
            for(int i=1;i<=n;i++)cin>>p[i];
            for(int i=1;i<=n;i++)cin>>q[i];
            assert(!one&&!single(n,p,q));
            auto old=inspect(p),goal=inspect(q);
            auto edge=[&](int x,int y){
                auto u=h[x][y];return Wide(B)*(500000LL*u.g-1LL*old.g*u.e);
            };
            auto f=[&](Value x){return Wide(B)*(500000LL*(x.g-Q)-1LL*old.g*x.e)-Wide(500000)*old.g*(x.c-C0);};
            auto start=chrono::steady_clock::now();
            auto z=twolayer::center(n,p,q,v,500000LL*old.g,edge);
            auto us=chrono::duration<double,micro>(chrono::steady_clock::now()-start).count();
            assert(z.ok);
            bool valid=false;long double delta=0;
            if(!z.order.empty()){
                auto x=z.order.data();auto val=inspect(x);
                assert(z.value==f(val)&&single(n,p,x)&&single(n,x,q));
                delta=val.score()-old.score();valid=val.c<=B;
                cerr<<c<<' '<<id;for(int i=1;i<=n;i++)cerr<<' '<<x[i];cerr<<'\n';
            }
            cout<<c<<','<<g<<','<<id<<',';
            write128(z.value-f(old));cout<<',';write128(Wide(500000)*old.g*B);
            cout<<','<<z.states<<','<<z.branches<<','<<us<<','<<!z.order.empty()<<','<<valid<<','<<delta<<','<<goal.score()-old.score()<<'\n';
        }
    }
}
