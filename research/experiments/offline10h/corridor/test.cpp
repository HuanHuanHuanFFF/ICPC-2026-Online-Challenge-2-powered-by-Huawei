#include <algorithm>
#include <numeric>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <chrono>
#include <random>
#include <string>
#include <cassert>
#include <cstdlib>
#include <iostream>
using namespace std;
using ll=long long;
constexpr int N=508;
struct Edge{int g,e;};inline Edge operator-(Edge a,Edge b){return {a.g-b.g,a.e-b.e};}
struct Node{int l,r,o,p;vector<int>pre,suc;};
int n,Q;ll B,Cbase;double invB;Edge E[N][N];Node V[N];
struct Plan{
    int a[N]={};ll c=0;int g=0,e=0;
    void assess(){
        c=Cbase;g=Q;e=0;ll o=0;
        for(int i=1;i<=n;i++){
            int x=a[i];c+=o*V[x].p;o+=V[x].o;
            g+=E[a[i-1]][x].g;e+=E[a[i-1]][x].e;
        }
    }
    double value()const{return log(max(1,g))-c*invB-.000002*e;}
    double points()const{
        double upper=Q+100000.*(n-1);
        return 100.*(upper>0?g/upper:1.)*exp(-c*invB-.000002*e);
    }
    bool valid()const{
        int pos[N]={};
        for(int i=1;i<=n;i++){
            int x=a[i];
            if(x<1||x>n||pos[x]||i<V[x].l||i>V[x].r)return false;
            pos[x]=i;
            for(int y:V[x].pre)if(!pos[y])return false;
        }
        return c<=B;
    }
};
#include "ribbon.hpp"
namespace C {
using Clock=std::chrono::steady_clock;
long long us(Clock::time_point a){return chrono::duration_cast<chrono::nanoseconds>(Clock::now()-a).count();}
template<class T>void read1(FILE*f,T&x){if(fread(&x,sizeof(x),1,f)!=1)abort();}
struct Record{Plan p;double time,score;};
vector<Record> load(string file){
    FILE*f=fopen(file.c_str(),"rb");if(!f){cerr<<file<<": missing\n";abort();}
    read1(f,n);read1(f,Q);read1(f,B);read1(f,Cbase);invB=1./B;
    for(int i=1;i<=n;i++)V[i]={},read1(f,V[i].o);
    for(int i=1;i<=n;i++)read1(f,V[i].p);
    for(int i=1;i<=n;i++)read1(f,V[i].l),read1(f,V[i].r);
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)read1(f,E[i][j]);
    int edges;read1(f,edges);
    for(int j=0;j<edges;j++){
        int x,y;read1(f,x);read1(f,y);
        V[y].pre.push_back(x);V[x].suc.push_back(y);
    }
    int r;read1(f,r);vector<Record>v(r);
    for(auto&t:v){
        int g,e;ll c;read1(f,t.time);read1(f,t.score);read1(f,c);read1(f,g);read1(f,e);
        for(int i=1;i<=n;i++){uint16_t x;read1(f,x);t.p.a[i]=x;}
        t.p.assess();
        assert(t.p.g==g&&t.p.e==e&&t.p.c==c&&t.p.valid()&&abs(t.score-t.p.points())<1.e-8);
    }
    assert(fgetc(f)==EOF);
    fclose(f);return v;
}
Ribbon::Solver r;
void tiny(){
    mt19937 gen(73499);
    long long all=0,hits=0,val=0;
    for(int trial=0;trial<600;trial++){
        n=2+gen()%8;
        Q=5000+gen()%(50000*n);Cbase=gen()%100000;
        Plan p;iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,gen);
        for(int i=1;i<=n;i++)V[i]={};
        for(int i=1;i<=n;i++){
            int x=p.a[i];auto&v=V[x];
            v.l=trial%3?1:i-gen()%i;v.r=trial%3?n:i+gen()%(n-i+1);
            v.p=1+gen()%10000;v.o=gen()%50001;
            for(int j=1;j<i;j++)if(gen()%11==0)v.pre.push_back(p.a[j]);
            for(int y=1;y<=n;y++)E[x][y]={int(gen()%100001),int(gen()%1001)};
        }
        p.assess();
        B=p.c+gen()%(1+p.c/4);invB=1./B;
        vector<int>cuts={0};
        for(int i=1;i<n;i++)if(trial%3||gen()%3)cuts.push_back(i);
        if(cuts.size()==1)cuts.push_back(1);
        cuts.push_back(n);
        int k=cuts.size()-1;
        vector<int>seq(k);iota(seq.begin(),seq.end(),0);
        double best[2]={p.value(),p.value()};
        do{
            ++all;Plan q;int w=0;bool breaks=true;
            for(int i=0;i<k;i++){
                int b=seq[i];if(i&&seq[i-1]+1==b)breaks=false;
                for(int j=cuts[b]+1;j<=cuts[b+1];j++)q.a[++w]=p.a[j];
            }
            q.assess();
            if(!q.valid())continue;
            ++val;best[0]=max(best[0],q.value());
            if(breaks)best[1]=max(best[1],q.value());
        }while(next_permutation(seq.begin(),seq.end()));
        for(int h=0;h<2;h++){
            Plan z;bool b=r.solve(p,z,k-1,cuts.data()+1,10000000,h);
            assert(!r.halt&&(!b||z.valid()));hits+=b;
            if(abs((b?z.value():p.value())-best[h])>1.e-10){
                cerr<<"FAIL "<<trial<<" "<<h<<" "<<best[h]<<" "<<z.value()<<"\n";abort();
            }
        }
    }
    cout<<"tiny all "<<all<<" valid "<<val<<" improved "<<hits<<"\n";
}
vector<int> hints(const Plan& p,const Plan&q){
    int inv[N];for(int i=1;i<=n;i++)inv[q.a[i]]=i;
    vector<int>v;
    for(int i=1;i<n;i++)if(inv[p.a[i+1]]!=inv[p.a[i]]+1)v.push_back(i);
    return v;
}
void trials(int argc,char** argv){
    int cap=atoi(argv[2]);FILE* log=fopen(argv[3],"w");assert(log);
    fprintf(log,"case,j,force,cap,d,root,delta,gain,nodes,clipped,tests,leaves,ns,upper\n");
    for(int a=4;a<argc;a++){
        string f=argv[a],tag=f.substr(f.find_last_of("\\/")+1);tag.resize(tag.size()-4);
        auto rec=load(f);
        for(int j=1;j<(int)rec.size();j++){
            Plan &p=rec[j-1].p,&q=rec[j].p;
            vector<int>cuts=hints(p,q);
            if(cuts.empty()||cuts.size()>=Ribbon::K)continue;
            for(bool force:{false,true}){
                Plan z;auto start=Clock::now();
                bool b=r.solve(p,z,cuts.size(),cuts.data(),cap,force);
                auto ns=us(start);
                assert(!b||z.valid());
                double g=b?z.points()-p.points():0.;
                if(!r.halt)assert(g+1.e-8>=q.points()-p.points());
                fprintf(log,"%s,%d,%d,%d,%d,%.10f,%.10f,%.10f,%d,%d,%lld,%lld,%lld,%.10f\n",tag.c_str(),j-1,int(force),cap,int(cuts.size()),p.points(),q.points()-p.points(),g,r.nodes,int(r.halt),r.tests,r.goals,ns,r.u0);
            }
        }
    }
    fclose(log);
}
}
int main(int argc,char**argv){
    if(argc<2||string(argv[1])=="tiny")C::tiny();
    else C::trials(argc,argv);
    return 0;
}
