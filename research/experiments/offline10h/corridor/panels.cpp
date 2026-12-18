#define C15_HEADER
#include "project.cpp"
#undef C15_HEADER
#include "panels.hpp"
namespace C {
Panels::Solver panel;
void test(int count){
    mt19937 g(838821);
    ll worlds=0,all=0,cert=0,miss=0,wider=0,both=0;
    for(int i=0;i<count;i++){
        n=2+g()%8;init();Q=1+g()%500000;
        Plan p,q,z;iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,g);q=p;
        shuffle(q.a+1,q.a+n+1,g);
        int a[N]={},b[N]={};
        for(int j=1;j<=n;j++){a[p.a[j]]=j;b[q.a[j]]=j;}
        for(int x=1;x<=n;x++){
            V[x]={min(a[x],b[x]),max(a[x],b[x]),int(g()%50001),1+int(g()%10000)};
            for(int y=1;y<=n;y++){
                E[x][y]={int(g()%100001),int(g()%1001)};
                if(a[y]<a[x]&&b[y]<b[x])V[x].pre.push_back(y);
            }
        }
        p.assess();q.assess();B=max(1LL,max(p.c,q.c));invB=1./B;
        ll candidates=0;double high=-1.e100;Plan r;
        auto walk=[&](auto&&self,int t,int mask)->void{
            if(t>n){
                r.assess();high=max(high,tval(r,p.g));++candidates;return;
            }
            for(int x=1;x<=n;x++)if(!(mask>>x&1)&&V[x].l<=t&&t<=V[x].r){
                bool ok=true;for(int y:V[x].pre)if(!(mask>>y&1))ok=false;
                if(ok){r.a[t]=x;self(self,t+1,mask|(1<<x));}
            }
        };
        walk(walk,1,0);all+=candidates;
        int w=width(p,q);
        double opt[]={-1.e100,-1.e100,-1.e100,-1.e100};
        int patterns[]={1,8,9,15};
        for(int m=0;m<4;m++){
            panel.solve(p,q,z,patterns[m]);
            assert(structok(z)&&abs(tval(z,p.g)-panel.optimum)<1.e-5);
            opt[m]=panel.optimum;
            if(m<2){
                Plan u=m?q:p,v=m?p:q;u.g=p.g;
                td.solve(u,v,r);
                assert(abs(td.optimum-opt[m])<1.e-5);
            }
        }
        assert(opt[2]+1.e-5>=max(opt[0],opt[1])&&opt[3]+1.e-5>=opt[2]&&opt[3]<=high+1.e-5);
        wider+=opt[3]>opt[2]+1.e-5;both+=opt[2]>max(opt[0],opt[1])+1.e-5;
        if(w<=2){++cert;assert(abs(opt[3]-high)<1.e-5);}
        miss+=opt[3]<high-1.e-5;
        ++worlds;
    }
    cout<<"worlds "<<worlds<<" legal linear extensions "<<all<<" narrow certified "<<cert<<" wider miss "<<miss<<" switch "<<both<<" hybrid "<<wider<<'\n';
}
void sample(FILE*f,string name,int j,int look,const Plan&p,const Plan&q){
    Plan z;
    for(int pattern:{1,8,9,15}){
        auto start=Clock::now();
        panel.solve(p,q,z,pattern);
        auto ns=us(start);
        assert(structok(z));
        int valid=z.c<=B;
        fprintf(f,"%s,%d,%d,%d,%d,%d,%d,%d,%lld,%.11f,%.11f,%.11f\n",name.c_str(),j,look,pattern,panel.w.width,valid,panel.expanded,panel.labels,ns,p.points(),q.points(),valid?max(0.,z.points()-max(p.points(),q.points())):0.);
    }
}
void cases(int argc,char**argv){
    FILE*f=fopen(argv[1],"w");assert(f);
    fprintf(f,"case,j,look,pattern,width,valid,groups,labels,ns,a,b,delta\n");
    ifstream input(argv[2]);string tag,path,last;int m,j;
    while(input>>tag>>m>>j>>path){
        if(path!=last)textinput(path);last=path;
        Plan p,q;
        for(auto*v:{&p,&q}){
            double sc;input>>sc;
            for(int i=1;i<=n;i++)input>>v->a[i];
            v->assess();assert(v->valid()&&abs(v->points()-sc)<1.e-7);
        }
        sample(f,tag,0,m,p,q);
    }
    for(int i=3;i<argc;i++){
        string file=argv[i],name=file.substr(file.find_last_of("/\\")+1);name.resize(name.size()-4);
        auto v=load(file);
        for(int t=1;t+1<(int)v.size();t++)for(int j:{1,4,16})if(t>=j)sample(f,name,t,j,v[t].p,v[t-j].p);
    }
    fclose(f);
}
}
int main(int argc,char**argv){if(argc==2)C::test(atoi(argv[1]));else C::cases(argc,argv);}
