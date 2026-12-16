#define C20_HEADER
#include "context.cpp"
#include "gaps.hpp"
#include "runs.hpp"
#include "movers.hpp"
namespace C{
Movers::Provider mv;
void testcases(int argc,char**argv){
    string root=argv[1];
    FILE*f=fopen(argv[2],"w");assert(f);
    fprintf(f,"case,j,arm,k,block,depth,accepted,progress,lead,vs1,vs2,pieces,covered,ns,ok,alt,record,original,continuation\n");
    const int pairs[][2]={{0,1},{0,2},{0,4},{1,0},{1,2},{3,0},{3,1},{0,3},{1,3},{3,2}};
    for(int i=3;i<argc;i++){
        string file=argv[i],tag=file.substr(file.find_last_of("/\\")+1);tag.resize(tag.size()-4);
        auto records=load(root+"/"+tag+".bin");
        FILE*in=fopen(file.c_str(),"rb");assert(in);
        while(true){
            int j,depth,accepted,have;double progress,temp,edge;
            read1(in,j);if(j<0)break;
            read1(in,depth);read1(in,accepted);read1(in,have);
            read1(in,progress);read1(in,temp);read1(in,edge);
            Plan p[5];
            for(int a=0;a<4+have;a++){
                double v;read1(in,v);
                for(int k=1;k<=n;k++){uint16_t x;read1(in,x);p[a].a[k]=x;}
                p[a].assess();
                assert(p[a].valid()&&abs(p[a].value()-v)<1.e-10);
            }
            double high=max(p[0].points(),p[1].points()),record=max(high,p[3].points());
            for(int h=0;h<10;h++){
                if(!have&&h==2)continue;
                auto&a=p[pairs[h][0]],&b=p[pairs[h][1]];
                for(int k:{4,6})for(int block:{0,1}){
                    Plan z;
                    auto st=Clock::now();
                    bool ok=mv.optimize(a,b,z,k,block);
                    auto ns=us(st);
                    if(ok)assert(structok(z));
                    double v=ok&&z.c<=B?z.points():0.;
                    double ref=max(high,max(a.points(),b.points()));
                    double alt=max(0.,v-ref),score=max(0.,v-record);
                    fprintf(f,"%s,%d,%d,%d,%d,%d,%d,%.6f,%.8f,%.8f,%.8f,%d,%d,%lld,%d,%.11f,%.11f,%.11f,%.11f\n",
                        tag.c_str(),j,h,k,block,depth,accepted,progress,p[1].points()-p[3].points(),
                        (p[1].value()-p[0].value())/edge,(p[1].value()-p[0].value())/temp,
                        mv.seen,mv.seen?mv.var:0,ns,int(ok),alt,score,p[0].points(),v);
                }
            }
        }
        fclose(in);
    }
    fclose(f);
}
}
int main(int argc,char**argv){C::testcases(argc,argv);}
