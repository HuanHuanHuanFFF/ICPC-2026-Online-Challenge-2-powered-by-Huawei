#define C7_HEADER
#include "subsets.cpp"
#undef main
namespace C {
void hist(int argc,char**argv){
    int cap=atoi(argv[1]);string folder=argv[2];FILE*log=fopen(argv[3],"w");assert(log);
    fprintf(log,"case,j,mode,time,index,width,k,gain,calls,nodes,clipped,hit,ns,rem\n");
    for(int a=4;a<argc;a++){
        string file=argv[a],tag=file.substr(file.find_last_of("/\\")+1);tag.resize(tag.size()-4);
        auto rec=load(folder+"/"+tag+".bin");
        FILE*f=fopen(file.c_str(),"rb");assert(f);
        for(int j=0;j<(int)rec.size();j++){
            Plan&p=rec[j].p;
            int index;double expected;read1(f,index);read1(f,expected);assert(abs(expected-rec[j].score)<1.e-8);
            uint16_t total[4][N];
            for(auto&v:total)for(int i=1;i<n;i++)read1(f,v[i]);
            for(int mode=0;mode<11;mode++){
                auto t0=Clock::now();
                vector<int>ids(n-1);iota(ids.begin(),ids.end(),1);
                int w=mode%4;
                auto value=[&](int i){auto e=E[p.a[i]][p.a[i+1]];return e.g-2.e-6*p.g*e.e;};
                int k=mode==9?n-1:mode>=4&&mode<8?(n-1)/6:(n-1)/3;
                if(mode<8)stable_sort(ids.begin(),ids.end(),[&](int x,int y){return total[w][x]!=total[w][y]?total[w][x]<total[w][y]:value(x)<value(y);});
                if(mode==8)stable_sort(ids.begin(),ids.end(),[&](int x,int y){return value(x)<value(y);});
                if(mode==10){mt19937 gen(99549+j);shuffle(ids.begin(),ids.end(),gen);}
                ids.resize(k);sort(ids.begin(),ids.end());
                Scan s;s.sample(p,ids,12,cap);
                long long ns=us(t0);
                fprintf(log,"%s,%d,%d,%.4f,%d,12,%d,%.12f,%d,%d,%d,%d,%lld,%.12f\n",tag.c_str(),j,mode,rec[j].time,index,k,s.gain,s.calls,s.nodes,s.clipped,s.hits,ns,rec.back().score-rec[j].score);
            }
        }
        assert(fgetc(f)==EOF);fclose(f);
    }
    fclose(log);
}
}
int main(int argc,char**argv){C::hist(argc,argv);}
