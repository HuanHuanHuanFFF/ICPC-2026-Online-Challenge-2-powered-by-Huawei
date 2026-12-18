#include "frontier.hpp"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <string>
#include <algorithm>
using namespace std;
struct Agent {int l,r,o,p;vector<int> pre;};
struct Edge {int g,e;};
Agent v[505];Edge h[505][505];
int n,L,Q,a[505],po[505],pp[505];
long long B,C0;
void read(const string& name){
    auto f=fopen(("../../offline5h/cases/"+name+".in").c_str(),"rb");assert(f);
    fseek(f,0,SEEK_END);int len=ftell(f);rewind(f);
    vector<char> raw(len+4);if(fread(raw.data(),1,len,f)!=size_t(len))abort();fclose(f);
    const char *p=raw.data();
    auto get=[&](bool frac=false){
       while(*p&&*p<=32)p++;assert(*p>='0'&&*p<='9');
       long long x=0;while(*p>='0'&&*p<='9')x=x*10+*p++-'0';
       if(frac){x*=1000;int k=1000;if(*p=='.'){p++;while(*p>='0'&&*p<='9')k/=10,x+=k*(*p++-'0');}}
       return x;
    };
    n=get();L=get();B=get();Q=0;C0=0;
    for(int i=1;i<=n;i++){Q+=get(true);v[i].o=get();v[i].p=get();C0+=1LL*L*v[i].p+get()*v[i].o;v[i].pre.clear();}
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)h[i][j].g=get(true);
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)h[i][j].e=get(true);
    int m=get();
    while(m--){int x=get(),y=get();v[y].pre.push_back(x);}
    for(int i=1;i<=n;i++)v[i].l=get(),v[i].r=get();
    while(*p&&*p<=32)p++;assert(!*p);
}
struct Value { long long c=C0;int g=Q,e=0;long double score()const{
    return 100.L*g/(Q+100000*(n-1))*exp(-(long double)c/B-(long double)e/500000);
}};
Value check(){
    Value obj;bool seen[505]={};
    for(int i=1;i<=n;i++){
        int x=a[i];assert(x>=1&&x<=n&&!seen[x]&&i>=v[x].l&&i<=v[x].r);
        for(int u:v[x].pre)assert(seen[u]);
        obj.c+=1LL*po[i-1]*v[x].p;po[i]=po[i-1]+v[x].o;pp[i]=pp[i-1]+v[x].p;
        auto t=h[a[i-1]][x];obj.g+=t.g;obj.e+=t.e;seen[x]=1;
    }
    assert(obj.c<=B&&obj.g>0);return obj;
}
int main(){
    rotation_frontier::Table f;
    string name,stage;int N;
    cout<<"case,stage,n,rows,structural,legal,positive_tangent,improving,near_zero,initial,delta,quality,risk,fee,dg,de,dc,x,b,d,build_us,scan_us\n"<<fixed<<setprecision(11);
    while(cin>>name>>N){
        read(name);assert(n==N);
        for(int t=0;t<3;t++){
            cin>>stage;
            for(int i=1;i<=n;i++)cin>>a[i];
            a[n+1]=0;Value old=check();
            auto now=[](){return chrono::steady_clock::now();};
            auto t0=now();f.build(n,a,v);auto t1=now();
            long long legal=0,pos=0,up=0,near=0;
            int X=0,Y=0,Z=0;Value best=old;
            long double mx=0;
            auto reward=[](int i,int j){return h[a[i]][a[j+1]];};
            for(auto row:f.rows){
                int b=row.b,x=b-row.h;
                long long lo=po[b]-po[x],lp=pp[b]-pp[x];
                auto s=reward(x,b),q=reward(x,x),r=reward(b,b);
                int g=s.g-q.g-r.g,e=s.e-q.e-r.e;
                for(int d=b+1;d<=b+row.w;d++){
                    long long dc=lp*(po[d]-po[b])-lo*(pp[d]-pp[b]);
                    if(dc>B-old.c)continue;
                    legal++;
                    auto u=reward(b,d),j=reward(d,x),l=reward(d,d);
                    int dg=g+u.g+j.g-l.g,de=e+u.e+j.e-l.e;
                    if(__int128_t(B)*(500000LL*dg-1LL*old.g*de)<=__int128_t(500000)*old.g*dc)continue;
                    pos++;
                    cerr<<name<<','<<stage<<','<<x<<','<<b<<','<<d<<','<<dg<<','<<de<<','<<dc<<"\n";
                    long double score=log1p((long double)dg/old.g)-(long double)de/500000-(long double)dc/B;
                    if(fabs(score)<1.e-14L)near++;
                    if(score>0)up++;
                    if(score>mx)mx=score,best={old.c+dc,old.g+dg,old.e+de},X=x,Y=b,Z=d;
                }
            }
            auto t2=now();
            if(mx>0){rotate(a+X+1,a+Y+1,a+Z+1);auto v=check();assert(v.c==best.c&&v.g==best.g&&v.e==best.e);}
            cout<<name<<','<<stage<<','<<n<<','<<f.rows.size()<<','<<f.total<<','<<legal<<','<<pos<<','<<up<<','<<near<<','<<old.score()<<','<<best.score()-old.score()<<','<<old.g<<','<<old.e<<','<<old.c<<','<<best.g-old.g<<','<<best.e-old.e<<','<<best.c-old.c<<','<<X<<','<<Y<<','<<Z<<','<<chrono::duration<double,micro>(t1-t0).count()<<','<<chrono::duration<double,micro>(t2-t1).count()<<'\n';
        }
    }
}
