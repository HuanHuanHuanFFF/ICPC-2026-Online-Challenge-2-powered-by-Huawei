#define C15_HEADER
#include "project.cpp"
#undef C15_HEADER
namespace C{
void counter(int argc,char**argv){
    string root=argv[1];
    FILE*f=fopen(argv[2],"w");assert(f);
    fprintf(f,"case,j,arm,depth,accepted,progress,edge,temp,lead,d,width,volume,ns,alt,raise,root,peak,prior,raw1,raw2,side\n");
    const int pairs[][2]={{0,1},{0,2},{1,2},{3,1},{3,2},{3,0},{0,4},{1,4},{4,2}};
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
            assert(p[1].points()+1e-8>=p[2].points());
            for(int k=0;k<(have?9:6);k++){
                const auto&q=p[pairs[k][0]],&r=p[pairs[k][1]];
                auto cuts=hints(q,r);
                Plan z,h;
                auto start=Clock::now();
                td.solve(q,r,z);td.solve(r,q,h);
                auto ns=us(start);
                assert(structok(z)&&structok(h));
                double a=z.valid()?z.points():0.,b=h.valid()?h.points():0.;
                double value=max(a,b);
                double alt=max(0.,value-max(high,max(q.points(),r.points())));
                double gain=max(0.,value-record);
                fprintf(f,"%s,%d,%d,%d,%d,%.7f,%.9f,%.9f,%.10f,%d,%d,%d,%lld,%.10f,%.10f,%.10f,%.10f,%.10f,%.10f,%.10f,%d\n",tag.c_str(),j,k,depth,accepted,progress,edge,temp,
                    p[1].points()-p[3].points(),int(cuts.size()),td.sweep.width,td.sweep.volume,ns,alt,gain,p[0].points(),p[1].points(),p[3].points(),a,b,int(a>b));
            }
        }
        fclose(in);
    }
    fclose(f);
}
}
#ifndef C20_HEADER
int main(int argc,char**argv){C::counter(argc,argv);}
#endif
