#define C15_HEADER
#include "project.cpp"
#include "pareto.hpp"
#include "panels.hpp"
#include "gaps.hpp"
#include "runs.hpp"
#include "movers.hpp"
namespace C{
Tide::Archive opt;
Panels::Solver panel;
Movers::Provider moveBlock;
vector<Plan> readall(const string&path){
    FILE*f=fopen(path.c_str(),"rb");assert(f);
    int m;read1(f,m);
    vector<Plan> v(m);
    for(auto&p:v){
        double score;read1(f,score);
        for(int i=1;i<=n;i++){uint16_t x;read1(f,x);p.a[i]=x;}
        p.assess();
        assert(p.valid()&&abs(score-p.points())<1.e-8);
        assert(p.points()<=v[0].points()+1.e-8);
    }
    fclose(f);return v;
}
int novel(const Plan&p,const Plan&q,const Plan&z){
    int a[N],b[N],w=0;
    for(int i=1;i<=n;i++){a[p.a[i]]=p.a[i+1];b[q.a[i]]=q.a[i+1];}
    for(int i=1;i<n;i++){
        int x=z.a[i],y=z.a[i+1];w+=a[x]!=y&&b[x]!=y;
    }
    return w;
}
void evaluate(int argc,char**argv){
    string root=argv[1];
    FILE*log=fopen(argv[2],"w");assert(log);
    ofstream hits(string(argv[2])+".hits");
    ofstream proofs(string(argv[2])+".leaves");
    fprintf(log,"case,j,mode,completed,valid,uncertain,ns,score,delta,novel,changed,width,labels\n");
    opt.expand=true;
    for(int i=3;i<argc;i++){
        string file=argv[i],tag=file.substr(file.find_last_of("/\\")+1);tag.resize(tag.size()-4);
        auto obs=load(root+"/"+tag+".bin");
        auto v=readall(file);
        const Plan&p=v.front();
        for(int j=1;j<(int)v.size();j++){
            const Plan&q=v[j];
            for(int m=0;m<=9;m++){
                bool ok=true;int uncertain=0,labels=-1;Plan z;
                auto t=Clock::now();
                if(m==0||m==1){
                    td.solve(m==0?p:q,m==0?q:p,z);labels=td.labels;
                }else if(m==2||m==3){
                    ok=opt.solve(m==2?p:q,m==2?q:p,z);uncertain=opt.uncertain;labels=opt.path.size();
                }else if(m==4){
                    panel.solve(p,q,z,15);labels=panel.labels;
                }else if(m>=5&&m<=7){
                    ok=original.solve(p,q,m-2,z);
                    labels=original.labelsVisited;
                }else{
                    ok=moveBlock.optimize(p,q,z,8,m==8);labels=ok?moveBlock.dp.values:0;
                }
                auto ns=us(t);
                if(ok)assert(structok(z));
                bool valid=ok&&z.c<=B;
                double sc=valid?z.points():p.points(),add=sc-p.points();
                if((m==2||m==3)&&ok)assert(valid&&add>-1.e-8);
                if((m==2||m==3)&&ok&&uncertain){
                    auto&end=opt.states[n][0];
                    Tide::Partial winner={z.c,z.g,z.e,-1,0};
                    for(int h=0;h<end.count;h++)for(int k=end.start[h];k<end.end[h];k++){
                        auto&candidate=opt.path[k];
                        if(!Tide::certify(winner,candidate,0,0))
                            proofs<<tag<<' '<<j<<' '<<m<<' '<<z.c<<' '<<z.g<<' '<<z.e<<' '<<candidate.c<<' '<<candidate.g<<' '<<candidate.e<<' '<<B<<'\n';
                    }
                }
                int diff=-1,d=-1,w=-1;
                if(add>1.e-9){
                    d=novel(p,q,z);diff=hints(p,z).size();w=width(p,z);
                    hits<<tag<<' '<<j<<' '<<m;
                    for(int t=1;t<=n;t++)hits<<' '<<z.a[t];hits<<'\n';
                }
                fprintf(log,"%s,%d,%d,%d,%d,%d,%lld,%.12f,%.12f,%d,%d,%d,%d\n",
                    tag.c_str(),j,m,int(ok),int(valid),uncertain,ns,sc,add,d,diff,w,labels);
            }
        }
    }
    fclose(log);
}
}
#ifndef C36_HEADER
int main(int argc,char**argv){C::evaluate(argc,argv);}
#endif
