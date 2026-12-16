#define C15_HEADER
#include "project.cpp"
#include "pareto.hpp"
namespace C {
Tide::Archive opt;
void smalltest(int ntest){
    mt19937 g(114781709);
    ll paths=0,legal=0,cases=0,prices=0,dom=0,uncert=0;
    for(int rep=0;rep<ntest;rep++){
        n=2+g()%9;init();
        Cbase=1;Q=g()%(n*100000);
        for(int i=1;i<=n;i++){
            V[i].p=1+g()%10000;V[i].o=g()%50001;
            Cbase+=V[i].p+V[i].o;
            for(int j=1;j<=n;j++)E[i][j]={int(g()%100001),int(g()%1001)};
        }
        Plan p,q,z;double best=-1.;
        iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,g);q=p;
        shuffle(q.a+1,q.a+n+1,g);
        p.assess();q.assess();B=rep%3==0?min(p.c,q.c):rep%3==1?max(p.c,q.c):Cbase+1;
        invB=1./B;
        auto proj=radial(p,q);
        bool okprefix[1024]={};okprefix[0]=true;
        for(auto&z:proj){
            int mask=0;
            for(int t=1;t<=n;t++){mask|=1<<(z.a[t]-1);okprefix[mask]=true;}
        }
        Plan u;
        auto walk=[&](auto&&self,int t,int mask)->void{
            if(t>n){
                ++paths;u.assess();
                if(u.c<=B){++legal;best=max(best,u.points());}
                return;
            }
            for(int j=1;j<=n;j++){
                int m=1<<(j-1);
                if(!(mask&m)&&okprefix[mask|m]){u.a[t]=j;self(self,t+1,mask|m);}
            }
        };
        walk(walk,1,0);
        bool ok=opt.solve(p,q,z);
        assert(ok==(best>=0.));
        if(ok){assert(z.valid()&&abs(z.points()-best)<1.e-8);++cases;}
        prices+=opt.priceCut;dom+=opt.dominated;uncert+=opt.uncertain;
    }
    cout<<"tiny "<<ntest<<" feasible "<<cases<<" paths "<<paths<<" legal "<<legal<<" budget "<<prices<<" dominated "<<dom<<" unresolved "<<uncert<<'\n';
}
void paired(string filename,string output){
    FILE*f=fopen(output.c_str(),"w");assert(f);
    fprintf(f,"case,mode,rev,ok,labels,tests,price,dominated,largest,leaves,unresolved,ns,base,score,gain,cost,budget\n");
    ofstream choices(output+".orders"),checks(output+".leaves");
    ifstream input(filename);
    string tag,last,path;int mode,j;
    while(input>>tag>>mode>>j>>path){
        if(last!=path)textinput(path);last=path;
        Plan p,q,z;
        for(auto*v:{&p,&q}){
            double score;input>>score;
            for(int i=1;i<=n;i++)input>>v->a[i];
            v->assess();assert(v->valid()&&abs(v->points()-score)<1.e-7);
        }
        for(int rev=0;rev<2;rev++){
            auto start=Clock::now();
            bool ok=opt.solve(p,q,z);auto ns=us(start);
            double ref=max(p.points(),q.points()),score=ok?z.points():ref;
            if(ok){
                assert(z.valid()&&score+1.e-8>=ref);
                choices<<tag<<' '<<mode<<' '<<rev;for(int i=1;i<=n;i++)choices<<' '<<z.a[i];choices<<'\n';
                auto&end=opt.states[n][0];
                Tide::Partial winner={z.c,z.g,z.e,-1,0};
                for(int h=0;h<end.count;h++)for(int k=end.start[h];k<end.end[h];k++){
                    auto&r=opt.path[k];
                    if(!Tide::certify(winner,r,0,0))
                        checks<<tag<<' '<<mode<<' '<<rev<<' '<<z.c<<' '<<z.g<<' '<<z.e<<' '<<r.c<<' '<<r.g<<' '<<r.e<<' '<<B<<'\n';
                }
            }
            fprintf(f,"%s,%d,%d,%d,%d,%lld,%lld,%lld,%d,%d,%d,%lld,%.12f,%.12f,%.12f,%lld,%lld\n",tag.c_str(),mode,rev,int(ok),int(opt.path.size()),opt.tested,opt.priceCut,opt.dominated,opt.largest,opt.leaves,opt.uncertain,ns,ref,score,score-ref,ok?z.c:0LL,B);
            swap(p,q);
        }
    }
    fclose(f);
}
}
int main(int argc,char**argv){
    if(argc>=2&&string(argv[1])=="wide"){C::opt.expand=true;--argc;++argv;}
    if(argc==2)C::smalltest(atoi(argv[1]));else C::paired(argv[1],argv[2]);
}
