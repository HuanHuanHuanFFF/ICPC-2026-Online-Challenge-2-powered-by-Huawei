#define C36_HEADER
#include "portfolio.cpp"
#include "multi.hpp"
namespace C{
Weave::Builder mb;
void solve(FILE*f,string tag,int run,double cutoff,const vector<Plan>&bank,double genuine){
    int size=bank.size();
    for(int k:{8,32,64,128,256,0}){
        auto start=Clock::now();
        vector<Plan>rev;
        int root=size-1;
        for(int i=root;i>=0&&(!k||int(rev.size())<k);i--)rev.push_back(bank[i]);
        Plan z;
        bool ok=mb.solve(rev,0,z);
        auto ns=us(start);
        if(ok)assert(structok(z));
        double origin=rev[0].points(),after=ok&&z.valid()?max(origin,z.points()):origin;
        fprintf(f,"%s,%d,%.3f,%d,%d,%d,%lld,%lld,%lld,%d,%.12f,%.12f,%.12f,%.12f,%.12f\n",
            tag.c_str(),run,cutoff,k,int(rev.size()),size,mb.used,mb.joins,ns,int(ok&&z.valid()),
            origin,genuine,after,after-origin,(ns<=20000000?after:origin)-genuine);
    }
}
void batch(char**argv){
    auto z=load(argv[1]);string tag=argv[3];
    FILE*in=fopen(argv[2],"rb"),*log=fopen(argv[4],"w");assert(in&&log);
    fprintf(log,"case,run,cutoff,limit,len,records,sets,labels,ns,valid,base,actual,score,gross,replay\n");
    int reps;read1(in,reps);
    for(int i=0;i<reps;i++){
        int m;read1(in,m);
        vector<Plan> bank;
        vector<double> times;
        for(int j=0;j<m;j++){
            double t;read1(in,t);
            Plan p;
            for(int h=1;h<=n;h++){uint16_t x;read1(in,x);p.a[h]=x;}
            p.assess();assert(p.valid());
            bank.push_back(p);times.push_back(t);
        }
        double goal=bank.back().points();
        solve(log,tag,i,5.,bank,goal);
        while(times.back()>4.98){bank.pop_back();times.pop_back();}
        solve(log,tag,i,4.98,bank,goal);
    }
    assert(fgetc(in)==EOF);fclose(in);fclose(log);
}
}
int main(int argc,char**argv){C::batch(argv);}
