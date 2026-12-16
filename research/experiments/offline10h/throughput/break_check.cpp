#include "breaks.hpp"
#include <functional>
#include <random>
using namespace exact_breaks;
vector<int> mask(const int* p,const int *q) {
    int pos[505];for(int i=1;i<=n;++i)pos[q[i]]=i;
    vector<int> x;for(int i=1;i<n;i++)if(pos[p[i]]+1!=pos[p[i+1]])x.push_back(i);
    return x;
}
Value inspect(const int* p){
    Value x;bool seen[505]={};long long total=0;
    for(int i=1;i<=n;i++){
        auto y=p[i];assert(y>=1&&y<=n&&!seen[y]&&i>=v[y].l&&i<=v[y].r);
        for(int z:v[y].pre)assert(seen[z]);seen[y]=true;
        x.c+=total*v[y].p;total+=v[y].o;
        if(i>1){x.g+=h[p[i-1]][y].g;x.e+=h[p[i-1]][y].e;}
    }
    return x;
}
void tiny(){
    mt19937 rng(937145);int all=0,feasible=0,leaves=0;
    int pad[]={1,1,2,2,3,4,5,7,9};
    for(int z=0;z<450;z++){
        n=z%9+1;
        int p[12]={},q[12]={};
        for(int i=1;i<=n;i++){
            p[i]=i;v[i]={1,n,int(rng()%25),int(1+rng()%64),{}};
            if(z/9%3){v[i].l+=rng()%i;v[i].r-=rng()%(n-i+1);}
            for(int j=1;j<i;j++)if(z/9%3&&rng()%13==0)v[i].pre.push_back(j);
            for(int j=1;j<=n;j++)h[i][j]={int(rng()%449),int(rng()%17)};
        }
        auto edge=[](int x,int y){auto r=h[x][y];return r.g-r.e*9;};
        long long price=rng()%5;
        Value old=inspect(p);
        auto score=[&](Value r){return r.g-old.g-9LL*(r.e-old.e)-price*(r.c-old.c);};
        int m=1<<(n-1);
        vector<long long> fees(m,1LL<<60),gain(m,-(1LL<<60));vector<int> count(m);
        function<void(int)> visit=[&](int t){
            if(t==n){
                bool seen[12]={};
                for(int i=1;i<=n;i++){
                    int y=q[i];if(v[y].l>i||i>v[y].r)return;
                    for(int j:v[y].pre)if(!seen[j])return;
                    seen[y]=true;
                }
                int id=0;for(int c:mask(p,q))id|=1<<(c-1);
                Value r=inspect(q);
                fees[id]=min(fees[id],r.c-old.c);gain[id]=max(gain[id],score(r));count[id]++;leaves++;
                return;
            }
            q[t+1]=t+1;visit(t+1);
            for(int b=t+1;b<n;b++)for(int d=b+1;d<=n;d++){
                int k=t;
                for(int j=b+1;j<=d;j++)q[++k]=j;
                for(int j=t+1;j<=b;j++)q[++k]=j;
                visit(d);
            }
        };
        visit(0);
        for(int i=0;i<m;i++){
            vector<int> b;for(int k=1;k<n;k++)if((i>>(k-1))&1)b.push_back(k);
            auto x=solve(n,p,v,b,price,edge);
            auto c=solve(n,p,v,b,1,[](int,int){return 0;});
            assert(x.ok==c.ok&&x.ok==(count[i]>0)&&x.ways==count[i]);all++;
            if(!(z/9%3))assert(count[i]==pad[b.size()]);
            if(!x.ok)continue;
            feasible++;
            assert(x.gain==gain[i]&&score(inspect(x.order.data()))==gain[i]&&mask(p,x.order.data())==b);
            assert(c.delta==fees[i]&&inspect(c.order.data()).c-old.c==fees[i]&&mask(p,c.order.data())==b);
        }
    }
    cerr<<"tiny "<<all<<" masks "<<feasible<<" struct "<<leaves<<" outputs\n";
}
int main(){
    tiny();string name,group;int m,N;int id=0;
    cout<<"case,group,index,mode,r,asked,covered,struct,feasible,notzero,match,beats,good,base,goal,delta,us\n"<<setprecision(13);
    while(cin>>name>>N>>m){
        read(name);assert(N==n);
        while(m--){
            int index,covered;cin>>group>>index>>covered;
            int target[505];
            for(int j=1;j<=n;j++)cin>>a[j];
            for(int j=1;j<=n;j++)cin>>target[j];
            auto old=inspect(a),goal=inspect(target);
            assert(old.c<=B&&goal.c<=B);
            auto cuts=mask(a,target);unsigned z=unsigned(++id)*2654435761u;int width=cuts.size();
            for(int mode=0;mode<4;mode++){
                auto b=cuts;
                if(mode==1){if(!width)continue;b.erase(b.begin()+z%width);}
                if(mode==2){
                    if(width==n-1)continue;
                    int t=1+z%(n-1);while(binary_search(b.begin(),b.end(),t))t=t%(n-1)+1;
                    b.insert(lower_bound(b.begin(),b.end(),t),t);
                }
                if(mode==3){
                    if(!width)continue;b.clear();int h=z%min(4,width);
                    for(int i=0;i<width;i++)if(i%4!=h)b.push_back(cuts[i]);
                }
                auto begin=chrono::steady_clock::now();
                auto edge=[&](int i,int j){auto e=h[i][j];return Wide(B)*(500000LL*e.g-1LL*old.g*e.e);};
                auto q=solve(n,a,v,b,500000LL*old.g,edge);
                bool pos=q.ok&&q.gain>0;
                auto line=[&](Value t){return Wide(B)*(500000LL*(t.g-old.g)-1LL*old.g*(t.e-old.e))-Wide(500000)*old.g*(t.c-old.c);};
                if(mode==0&&covered)assert(q.ok&&q.gain>=line(goal));
                bool real=true;
                if(q.ok&&old.c+q.delta>B){q=solve(n,a,v,b,1,[](int,int){return 0;});real=false;}
                auto t1=chrono::steady_clock::now();
                bool valid=q.ok&&old.c+q.delta<=B,match=false,beats=false;long double diff=0;
                if(valid){
                    Value next=inspect(q.order.data());assert(next.c==old.c+q.delta&&mask(a,q.order.data())==b);
                    if(real)assert(q.gain==line(next));
                    diff=next.score()-old.score();match=equal(q.order.begin()+1,q.order.end(),target+1);beats=next.score()>=goal.score();
                }
                if(!mode&&covered)assert(valid);
                cout<<name<<','<<group<<','<<index<<','<<mode<<','<<width<<','<<b.size()<<','<<covered<<','<<q.ok<<','<<valid<<','<<pos<<','<<match<<','<<beats<<','<<(diff>0)<<','<<old.score()<<','<<goal.score()-old.score()<<','<<max(0.L,diff)<<','<<chrono::duration<double,micro>(t1-begin).count()<<"\n";
            }
        }
    }
}
