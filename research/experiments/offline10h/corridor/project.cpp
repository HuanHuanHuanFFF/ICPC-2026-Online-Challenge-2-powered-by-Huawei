#define C14_HEADER
#include "geodesic.cpp"
#include <fstream>
namespace C {
void textinput(string path){
    ifstream f(path,ios::binary);if(!f)abort();
    string data((istreambuf_iterator<char>(f)),istreambuf_iterator<char>());
    const char*a=data.c_str();
    auto val=[&](bool dec=false)->ll{
        while(*a&&*a<=32)++a;
        assert(*a>='0'&&*a<='9');
        ll u=0;
        while(*a>='0'&&*a<='9')u=u*10+*a++-'0';
        if(dec){
            u*=1000;
            if(*a=='.'){
                ++a;int d=100;
                while(*a>='0'&&*a<='9'){u+=d*(*a++-'0');d/=10;}
            }
        }
        return u;
    };
    n=val();ll L=val();B=val();invB=1./B;Q=Cbase=0;
    for(int i=1;i<=n;i++){
        V[i]={};Q+=val(true);V[i].o=val();V[i].p=val();
        Cbase+=L*V[i].p+V[i].o*val();
    }
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)E[i][j].g=val(true);
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)E[i][j].e=val(true);
    int m=val();
    for(int i=0;i<m;i++){
        int x=val(),y=val();
        V[y].pre.push_back(x);V[x].suc.push_back(y);
    }
    for(int i=1;i<=n;i++){V[i].l=val();V[i].r=val();}
}
bool structok(const Plan&p){
    int pos[N]={};
    for(int i=1;i<=n;i++){
        int x=p.a[i];
        if(x<1||x>n||pos[x]||i<V[x].l||i>V[x].r)return false;
        pos[x]=i;for(int y:V[x].pre)if(!pos[y])return false;
    }
    return true;
}
void logrow(FILE*f,const string&tag,int mode,int j,const Plan&p,const Plan&q,int reverse){
    auto t=Clock::now();
    Plan z;
    td.solve(p,q,z);
    auto ns=us(t);assert(structok(z));
    assert(abs(tval(z,p.g)-td.optimum)<1.e-4);
    t=Clock::now();auto path=radial(p,q);auto tick=us(t);
    assert(path.size()==size_t(td.sweep.width+1));
    double best=max(p.points(),q.points()),simple=best;
    ll mincost=min(p.c,q.c),maxcost=max(p.c,q.c);
    int bad=0,gains=0;
    for(auto&v:path){
        assert(structok(v));assert(tval(v,p.g)<=td.optimum+1.e-4);
        if(v.c>B)++bad;
        else{
            simple=max(simple,v.points());
            if(v.points()>best+1.e-8)++gains;
        }
        mincost=min(mincost,v.c);maxcost=max(maxcost,v.c);
    }
    double delta=z.c<=B?max(0.,z.points()-best):0.;
    fprintf(f,"%s,%d,%d,%d,%.11f,%.11f,%d,%d,%d,%d,%lld,%lld,%lld,%lld,%lld,%lld,%d,%d,%.11f,%.11f,%d\n",tag.c_str(),mode,j,reverse,p.points(),q.points(),td.sweep.width,td.sweep.volume,td.states,td.labels,ns,tick,B,mincost,maxcost,z.c,bad,gains,simple-best,delta,int(z.c<=B));
}
void batches(int argc,char**argv){
    FILE*f=fopen(argv[1],"w");assert(f);
    fprintf(f,"case,mode,j,rev,a,b,width,volume,states,labels,ns,radial_ns,B,minC,maxC,dpC,over,improve,simple,dp,valid\n");
    ifstream input(argv[2]);
    string tag,last,path;int mode,j;
    while(input>>tag>>mode>>j>>path){
        if(last!=path)textinput(path);last=path;
        Plan p,q;
        for(auto*v:{&p,&q}){
            double score;input>>score;
            for(int i=1;i<=n;i++)input>>v->a[i];
            v->assess();assert(v->valid()&&abs(v->points()-score)<1.e-7);
        }
        logrow(f,tag,mode,j,p,q,0);
        logrow(f,tag,mode,j,q,p,1);
    }
    for(int i=3;i<argc;i++){
        string file=argv[i],name=file.substr(file.find_last_of("/\\")+1);name.resize(name.size()-4);
        auto a=load(file);
        for(int t=0;t+1<(int)a.size();t++)for(int look:{-1,1,4,16})if(t>=look){
            auto&p=a[t].p;auto&q=a[t-look].p;
            logrow(f,name,look,t,p,q,0);logrow(f,name,look,t,q,p,1);
        }
    }
    fclose(f);
}
}
#ifndef C15_HEADER
int main(int argc,char**argv){C::batches(argc,argv);}
#endif
