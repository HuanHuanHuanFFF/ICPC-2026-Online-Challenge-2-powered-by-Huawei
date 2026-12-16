#define C36_HEADER
#include "portfolio.cpp"
#include "integer.hpp"
namespace C{
using Z=__int128_t;
Z tangent(const Plan&z,int h){
    return Z(500000)*B*(z.g-Q)-Z(h)*B*z.e-Z(h)*500000*(z.c-Cbase);
}
void verify(int count){
    mt19937 g(191861);
    Weave::Builder mb;
    long long checked=0;
    for(int rep=0;rep<count;rep++){
        n=2+g()%8;init();Q=1+g()%400000;Cbase=975;
        vector<Plan> v(2+g()%5);B=1000000000000000LL-1;
        for(int i=1;i<=n;i++){
            V[i].o=g()%50001;V[i].p=1+g()%10000;
            for(int j=1;j<=n;j++)E[i][j]={int(g()%100001),int(g()%1001)};
        }
        int count[512]={};
        for(auto&p:v){
            iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,g);
            int mask=0;
            for(int j=1;j<=n;j++){mask|=1<<(p.a[j]-1);++count[mask];}
            p.assess();
        }
        Plan z;Z optimum=-(Z(1)<<120);
        auto dfs=[&](auto&&self,int t,int mask)->void{
            if(t>n){z.assess();optimum=max(optimum,tangent(z,v[0].g));++checked;return;}
            for(int j=1;j<=n;j++){
                int w=1<<(j-1);if(!(mask&w)&&count[mask|w]){z.a[t]=j;self(self,t+1,mask|w);}
            }
        };
        dfs(dfs,1,0);
        assert(mb.solve(v,0,z,true));
        assert(tangent(z,v[0].g)==mb.optimum&&optimum==mb.optimum);
    }
    cout<<"integer tests "<<count<<" paths "<<checked<<"\n";
}
void batch(char**argv){
    auto data=load(argv[1]);auto raw=readall(argv[2]);
    FILE*f=fopen(argv[3],"rb");assert(f);
    int groups,m;read1(f,groups);read1(f,m);
    assert(groups+1==(int)raw.size()&&m<80000);
    vector<Plan> v;v.reserve(m+1);
    auto ingest=[&](){
        Plan p;
        for(int i=1;i<=n;i++){uint16_t x;read1(f,x);p.a[i]=x;}
        p.assess();assert(p.valid());
        v.push_back(p);
    };
    for(int j=0;j<groups;j++){int n;read1(f,n);ingest();}
    for(int tag:{1,8,64,1000,2000}){
        int val,k;read1(f,val);read1(f,k);assert(tag==val);
        for(int j=0;j<k;j++)ingest();
    }
    assert(v.size()==size_t(m)&&fgetc(f)==EOF);fclose(f);
    string out=argv[4],tag=out.substr(out.find_last_of("/\\")+1);
    string source=argv[5];
    Plan root=raw[0];
    ifstream opt(source+"/"+tag+".orders");
    int gen;
    while(opt>>gen){
        Plan alt;
        for(int j=1;j<=n;j++)opt>>alt.a[j];
        alt.assess();assert(alt.valid());
        if(alt.points()>root.points())root=alt;
    }
    ofstream solution(out+".orders");FILE*log=fopen((out+".csv").c_str(),"w");assert(log);
    fprintf(log,"case,attempt,m,done,certified,ns,root,score,cost,budget,difference,labels,sets,H\n");
    Weave::Builder mb;
    for(int turn=0;turn<4;turn++){
        Plan z;
        auto start=Clock::now();v.front().g=root.g;
        bool ok=mb.solve(v,0,z);
        auto ns=us(start);Z diff=0;
        if(ok){
            assert(structok(z)&&mb.optimum==tangent(z,root.g));
            diff=mb.optimum-tangent(root,root.g);
            // root came from a complete prefix path in this same domain.
            assert(diff>=0);
        }
        string decimal;
        for(Z u=diff;u;u/=10)decimal=char('0'+u%10)+decimal;
        if(decimal.empty())decimal="0";
        fprintf(log,"%s,%d,%d,%d,%d,%lld,%.13f,%.13f,%lld,%lld,%s,%lld,%lld,%d\n",
            tag.c_str(),turn,m,int(ok),int(ok&&!diff),ns,root.points(),ok?z.points():0.,ok?z.c:0LL,B,decimal.c_str(),mb.joins,mb.used,root.g);
        if(!ok||!diff||!z.valid()||z.points()<=root.points()+1.e-11)break;
        root=z;solution<<turn;
        for(int j=1;j<=n;j++)solution<<' '<<z.a[j];solution<<'\n';
    }
    fclose(log);
}
}
int main(int argc,char**argv){if(argc==2)C::verify(atoi(argv[1]));else C::batch(argv);}
