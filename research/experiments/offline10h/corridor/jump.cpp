#define C36_HEADER
#include "portfolio.cpp"
#include "jump.hpp"
namespace C{
Jump::Solver jump;
void verify(int reps){
    mt19937 gen(118624699);ll all=0,covered=0;
    for(int z=0;z<reps;z++){
        n=2+gen()%8;init();Cbase=1;Q=n*49000;B=1LL<<45;invB=1./B;
        int m=2+gen()%5;
        vector<Plan> pool(m);
        int rank[N][8];
        bool found[512]={};found[0]=true;
        for(int i=0;i<m;i++){
            auto&p=pool[i];iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,gen);
            int h=0;
            for(int t=1;t<=n;t++){rank[p.a[t]][i]=t;h|=1<<(p.a[t]-1);found[h]=true;}
        }
        for(int x=1;x<=n;x++){
            V[x].l=*min_element(rank[x],rank[x]+m);V[x].r=*max_element(rank[x],rank[x]+m);
            V[x].o=gen()%50001;V[x].p=1+gen()%10000;
            for(int y=1;y<=n;y++){
                E[x][y]={int(gen()%100001),int(gen()%1001)};
                bool ok=true;for(int h=0;h<m;h++)ok&=rank[y][h]<rank[x][h];
                if(ok)V[x].pre.push_back(y);
            }
        }
        jump.setup();
        for(auto&p:pool)p.assess();
        double high[5];fill_n(high,5,-1.e100);
        Plan p;iota(p.a+1,p.a+n+1,1);
        do{
            ++all;if(!structok(p))continue;
            int mask=0,unseen=0,k=0;
            for(int i=1;i<=n;i++){
                mask|=1<<(p.a[i]-1);unseen=found[mask]?0:unseen+1;k=max(k,unseen);
            }
            if(k>=4)continue;
            ++covered;p.assess();
            for(int d=k+1;d<=4;d++)high[d]=max(high[d],tval(p,pool[0].g));
        }while(next_permutation(p.a+1,p.a+n+1));
        for(int d=1;d<=4;d++){
            Plan w;assert(jump.solve(pool,d,w));
            assert(structok(w)&&abs(jump.optimum-high[d])<1.e-4&&abs(tval(w,pool[0].g)-high[d])<1.e-4);
        }
    }
    cout<<"tiny "<<reps<<" total "<<all<<" considered "<<covered<<"\n";
}
void test(FILE*f,string tag,int j,const vector<Plan>&pool,ofstream&orders,int ceiling){
    auto&p=pool[0];double optimum=-1.e100;
    for(int k=1;k<=ceiling;k++){
        Plan z;
        auto start=Clock::now();jump.setup();
        bool ok=jump.solve(pool,k,z);
        auto ns=us(start);
        assert(ok&&structok(z)&&abs(tval(z,p.g)-jump.optimum)<1.e-4&&jump.optimum>=optimum-1.e-4);
        optimum=jump.optimum;
        double gain=z.valid()?max(0.,z.points()-p.points()):0.;
        fprintf(f,"%s,%d,%d,%d,%d,%d,%lld,%lld,%lld,%d,%.12f,%.12f\n",tag.c_str(),j,k,int(pool.size()),jump.nodes,jump.arcs,jump.checks,jump.options,ns,int(z.valid()),p.points(),gain);
        if(gain>1e-9){
            orders<<tag<<' '<<j<<' '<<k;
            for(int i=1;i<=n;i++)orders<<' '<<z.a[i];orders<<'\n';
        }
    }
}
void batch(int argc,char**argv){
    int k=atoi(argv[1]);string root=argv[2],prefix=argv[3],path=argv[4];
    FILE*log=fopen((path+".csv").c_str(),"w");assert(log);
    ofstream orders(path+".orders");
    fprintf(log,"case,j,k,donors,sets,arcs,checks,options,ns,valid,base,gain\n");
    for(int i=5;i<argc;i++){
        string file=argv[i],tag=file.substr(file.find_last_of("/\\")+1);tag.resize(tag.size()-4);
        auto z=load(root+"/"+tag+".bin");auto pool=readall(file);
        test(log,tag,-1,pool,orders,k);
        FILE*in=fopen((prefix+"/"+tag+".bin").c_str(),"rb");assert(in);
        for(int j=0;j<5;j++){
            int count;read1(in,count);
            vector<Plan> r;
            for(int t=0;t<count;t++){
                Plan q;
                for(int x=1;x<=n;x++){uint16_t e;read1(in,e);q.a[x]=e;}
                if(t>=count-32){q.assess();assert(q.valid());r.push_back(q);}
            }
            reverse(r.begin(),r.end());test(log,tag,j,r,orders,k);
        }
        fclose(in);fflush(log);
    }
}
}
int main(int argc,char**argv){if(argc==2)C::verify(atoi(argv[1]));else C::batch(argc,argv);}
