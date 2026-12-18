#define main C2testMain
#include "test.cpp"
#undef main
namespace C {
struct Scan{
    int calls=0,nodes=0,hits=0,clipped=0,checked=0;
    double gain=0.;
    void sample(const Plan&p,const vector<int>&cuts,int width,int cap){
        int k=min(width,int(cuts.size()));
        for(int i=0;i+k<=(int)cuts.size();){
            Plan q;++calls;
            bool g=r.solve(p,q,k,cuts.data()+i,cap);
            clipped+=r.halt;nodes+=r.nodes;
            if(g)assert(q.valid()),++hits,gain=max(gain,q.points()-p.points());
            if(i+k==(int)cuts.size())break;
            i=min(i+(k+1)/2,int(cuts.size())-k);
        }
    }
};
void few(int argc,char**argv){
    int cap=atoi(argv[1]);FILE*log=fopen(argv[2],"w");assert(log);
    fprintf(log,"case,j,mode,size,k,d,overlap,gain,calls,nodes,clipped,hit,time\n");
    mt19937 gen(431773);
    for(int a=3;a<argc;a++){
        string file=argv[a],tag=file.substr(file.find_last_of("/\\")+1);tag.resize(tag.size()-4);
        auto rec=load(file);
        vector<vector<int>>freq(n+1,vector<int>(n+1));
        for(int j=1;j<(int)rec.size();j++){
            Plan&p=rec[j-1].p;Plan&q=rec[j].p;
            auto truth=hints(p,q);int d=truth.size();
            for(int i=1;i<n;i++)++freq[p.a[i]][p.a[i+1]];
            if(d<4)continue;
            for(int mode=0;mode<=7;mode++){
                auto t0=Clock::now();
                vector<int>ids(n-1);iota(ids.begin(),ids.end(),1);
                auto weak=[&](int i){
                    auto e=E[p.a[i]][p.a[i+1]];
                    return e.g-2.e-6*p.g*e.e;
                };
                auto recent=[&](int i){
                    return freq[p.a[i]][p.a[i+1]];
                };
                int k=mode<=3?d:(mode==4?n-1:(n-1)/3);
                if(mode==0)ids=truth;
                if(mode==1||mode==7)shuffle(ids.begin(),ids.end(),gen);
                if(mode==2||mode==5)stable_sort(ids.begin(),ids.end(),[&](int i,int j){return weak(i)<weak(j);});
                if(mode==3||mode==6)stable_sort(ids.begin(),ids.end(),[&](int i,int j){return recent(i)!=recent(j)?recent(i)<recent(j):weak(i)<weak(j);});
                ids.resize(k);sort(ids.begin(),ids.end());
                long long base=us(t0);
                int share=0;for(int i:ids)share+=binary_search(truth.begin(),truth.end(),i);
                for(int width:{12,18}){
                    auto t=Clock::now();
                    Scan s;s.sample(p,ids,width,cap);
                    long long ns=base+us(t);
                    fprintf(log,"%s,%d,%d,%d,%d,%d,%d,%.12f,%d,%d,%d,%d,%lld\n",tag.c_str(),j-1,mode,width,k,d,share,s.gain,s.calls,s.nodes,s.clipped,s.hits,ns);
                }
            }
        }
    }
    fclose(log);
}
}
#ifndef C7_HEADER
int main(int argc,char**argv){C::few(argc,argv);}
#endif
