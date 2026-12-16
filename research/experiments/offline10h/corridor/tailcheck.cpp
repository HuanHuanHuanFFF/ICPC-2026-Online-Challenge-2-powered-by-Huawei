#define C15_HEADER
#include "project.cpp"
#include <bitset>
double cpu(){return clock()*(1./CLOCKS_PER_SEC);}
double LIMIT=1.e8;
Plan best;
double bestVal;
bool feasible=true;
#include "tail.hpp"
namespace C{
void validate(int count){
    mt19937 g(5110069);
    ll tested=0,legal=0,wins=0;
    for(int c=0;c<count;c++){
        n=2+g()%8;init();Q=1+g()%500000;Cbase=1;
        for(int i=1;i<=n;i++){
            V[i].p=1+g()%10000;V[i].o=g()%50001;
            for(int j=1;j<=n;j++)E[i][j]={int(g()%100001),int(g()%1001)};
        }
        B=1LL<<50;invB=1./B;
        int cnt=2+g()%43;Stitch::r=0;
        vector<Plan>a(cnt);
        for(auto&p:a){
            iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,g);p.assess();
            best=p;bestVal=p.value();Stitch::save();
        }
        auto&last=a.back();
        bool mark[512]={};
        for(int i=max(0,cnt-32);i<cnt;i++){
            int h=0;
            for(int t=1;t<=n;t++){h|=1<<(a[i].a[t]-1);mark[h]=true;}
        }
        double opt=-1.e100;vector<double> maxima;
        Plan z;
        auto dfs=[&](auto&&self,int depth,int mask)->void{
            if(depth>n){
                z.assess();++tested;
                double v=tval(z,last.g);
                if(v>opt+1.e-5){opt=v;maxima.clear();}
                if(abs(v-opt)<1.e-5)maxima.push_back(z.points());
                return;
            }
            for(int i=1;i<=n;i++){
                int s=1<<(i-1);if(!(mask&s)&&mark[mask|s]){z.a[depth]=i;self(self,depth+1,mask|s);}
            }
        };
        dfs(dfs,1,0);Stitch::finish();
        assert(best.valid()&&best.points()+1.e-9>=last.points());
        bool ok=false;
        for(double v:maxima)if(abs(max(v,last.points())-best.points())<1.e-8)ok=true;
        assert(ok);++legal;wins+=best.points()>last.points()+1.e-9;
    }
    cout<<"C43 exhaustive "<<count<<" labels "<<tested<<" ok "<<legal<<" improved "<<wins<<"\n";
}
void reference(int argc,char**argv){
    FILE*log=fopen(argv[2],"w");assert(log);
    fprintf(log,"case,run,records,ns,root,score,delta\n");
    for(int i=3;i<argc;i++){
        string file=argv[i],name=file.substr(file.find_last_of("/\\")+1);name.resize(name.size()-4);
        auto info=load(string(argv[1])+"/"+name+".bin");
        FILE*f=fopen(file.c_str(),"rb");assert(f);
        for(int j=0;j<5;j++){
            int r;read1(f,r);Stitch::r=0;
            for(int k=0;k<r;k++){
                Plan p;
                for(int t=1;t<=n;t++){uint16_t id;read1(f,id);p.a[t]=id;}
                p.assess();assert(p.valid());
                best=p;bestVal=p.value();Stitch::save();
            }
            double root=best.points();
            auto start=Clock::now();Stitch::finish();auto ns=us(start);
            assert(best.valid());
            fprintf(log,"%s,%d,%d,%lld,%.12f,%.12f,%.12f\n",name.c_str(),j,r,ns,root,best.points(),best.points()-root);
        }
        assert(fgetc(f)==EOF);fclose(f);
    }
    fclose(log);
}
}
int main(int argc,char**argv){if(argc==2)C::validate(atoi(argv[1]));else C::reference(argc,argv);}
