#define C36_HEADER
#include "portfolio.cpp"
#include "islands.hpp"
namespace C{
using Z=__int128_t;
Z tangent(const Plan&z,int h){
    return Z(500000)*B*(z.g-Q)-Z(h)*B*z.e-Z(h)*500000*(z.c-Cbase);
}
Islands::Builder mb;
void verify(int count){
    mt19937 g(518777);ll checked=0,scanned=0;
    for(int rep=0;rep<count;rep++){
        n=2+g()%8;init();Q=1+g()%400000;Cbase=975;
        vector<Plan> v(2+g()%5);B=1000000000000000LL-1;
        int rank[N][7],seen[512]={};
        for(int j=0;j<(int)v.size();j++){
            auto&p=v[j];iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,g);
            int mask=0;for(int i=1;i<=n;i++){rank[p.a[i]][j]=i;mask|=1<<(p.a[i]-1);++seen[mask];}
        }
        for(int i=1;i<=n;i++){
            V[i].o=g()%50001;V[i].p=1+g()%10000;
            V[i].l=*min_element(rank[i],rank[i]+v.size());V[i].r=*max_element(rank[i],rank[i]+v.size());
            for(int j=1;j<=n;j++){
                E[i][j]={int(g()%100001),int(g()%1001)};
                bool before=true;
                for(int h=0;h<(int)v.size();h++)before&=rank[j][h]<rank[i][h];
                if(before)V[i].pre.push_back(j);
            }
        }
        for(auto&p:v)p.assess();
        Plan z;Z optimum=-(Z(1)<<120);iota(z.a+1,z.a+n+1,1);
        do{
            ++scanned;if(!structok(z))continue;
            int mask=0;bool ok=true,active=false;
            for(int t=1;t<=n;t++){
                mask|=1<<(z.a[t]-1);
                if(active&&!seen[mask]){ok=false;break;}
                active=!seen[mask];
            }
            if(ok){z.assess();optimum=max(optimum,tangent(z,v[0].g));++checked;}
        }while(next_permutation(z.a+1,z.a+n+1));
        assert(mb.solve(v,v[0].g,z,true));
        assert(structok(z)&&tangent(z,v[0].g)==mb.optimum&&optimum==mb.optimum);
    }
    cout<<"tests "<<count<<" permutations "<<scanned<<" eligible "<<checked<<"\n";
}
void batch(char**argv){
    auto data=load(argv[1]);auto raw=readall(argv[2]);
    FILE*f=fopen(argv[3],"rb");assert(f);
    int groups,m;read1(f,groups);read1(f,m);assert(groups+1==(int)raw.size()&&m<80000);
    vector<Plan> v;v.reserve(m+1);
    auto ingest=[&](){
        Plan p;
        for(int i=1;i<=n;i++){uint16_t x;read1(f,x);p.a[i]=x;}
        p.assess();assert(p.valid());v.push_back(p);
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
    fprintf(log,"case,attempt,m,done,certified,ns,root,score,cost,budget,difference,labels,sets,H,jumps,newcuts\n");
    for(int turn=0;turn<4;turn++){
        Plan z;auto start=Clock::now();
        assert(mb.solve(v,root.g,z));
        auto ns=us(start);
        assert(structok(z)&&mb.optimum==tangent(z,root.g));
        Z diff=mb.optimum-tangent(root,root.g);assert(diff>=0);
        string decimal;
        for(Z u=diff;u;u/=10)decimal=char('0'+u%10)+decimal;
        if(decimal.empty())decimal="0";
        int rank[N],newcuts=0;bool covered[N]={};
        for(int t=1;t<=n;t++)rank[z.a[t]]=t;
        for(auto&p:v){
            int h=0;
            for(int t=1;t<=n;t++)h=max(h,rank[p.a[t]]),covered[t]|=h==t;
        }
        for(int t=1;t<=n;t++)if(!covered[t]){++newcuts;assert(t==1||covered[t-1]);}
        fprintf(log,"%s,%d,%d,1,%d,%lld,%.13f,%.13f,%lld,%lld,%s,%lld,%lld,%d,%lld,%d\n",
            tag.c_str(),turn,m,int(!diff),ns,root.points(),z.points(),z.c,B,decimal.c_str(),mb.labels,mb.used,root.g,mb.extra,newcuts);
        if(!diff||!z.valid()||z.points()<=root.points()+1.e-11)break;
        root=z;solution<<turn;
        for(int j=1;j<=n;j++)solution<<' '<<z.a[j];solution<<'\n';
    }
    fclose(log);
}
}
int main(int argc,char**argv){if(argc==2)C::verify(atoi(argv[1]));else C::batch(argv);}
