#define main C2testMain
#include "test.cpp"
#undef main
#include "corridor.hpp"
namespace C {
Corridor::Engine dp;
bool check(const Plan&p,const Plan&q,int k){
    int u[N],v[N];
    for(int t=1;t<=n;t++){u[p.a[t]]=t;v[q.a[t]]=t;}
    int maximum=0,total=0;
    for(int t=1;t<=n;t++){
        int r=0,l=0,w=0;
        for(int x=1;x<=n;x++){
            if(u[x]<=t&&v[x]>t)++w;
            if(u[x]<=t&&dp.right[x]>t)++r;
            if(u[x]>t&&dp.left[x]<=t)++l;
        }
        if(l!=min(w,k)||r!=l)return false;
        maximum=max(maximum,l);total+=l;
    }
    return dp.maxWidth==maximum*2&&dp.activity==total*2;
}
double tangent(const Plan&z,int g){
    return z.g-Q-g*(.000002*z.e+(z.c-Cbase)*invB);
}
bool feasible(const Plan&p){
    int pos[N]={};
    for(int t=1;t<=n;t++){
        int x=p.a[t];
        if(!(1<=x&&x<=n&&!pos[x]&&V[x].l<=t&&t<=V[x].r&&dp.left[x]<=t&&t<=dp.right[x]))return false;
        for(int a:V[x].pre)if(!pos[a])return false;
        pos[x]=t;
    }
    return true;
}
void verify(){
    mt19937 gen(9175211);
    ll all=0,legal=0,pairs=0,miss=0,sat=0;
    for(int trial=0;trial<450;trial++){
        n=2+gen()%8;
        Q=1+gen()%(50000*n);Cbase=gen()%100000;
        Plan p;iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,gen);Plan q=p;
        shuffle(q.a+1,q.a+n+1,gen);
        for(int i=1;i<=n;i++)V[i]={};
        for(int i=1;i<=n;i++){
            int x=p.a[i];auto&v=V[x];
            v.l=trial%2?1:i-gen()%i;v.r=trial%2?n:i+gen()%(n-i+1);
            v.p=1+gen()%10000;v.o=gen()%50001;
            for(int j=1;j<i;j++)if(gen()%9==0&&trial%3)v.pre.push_back(p.a[j]);
            for(int y=1;y<=n;y++)E[x][y]={int(gen()%100001),int(gen()%1001)};
        }
        p.assess();q.assess();B=p.c+gen()%(p.c/3+1);invB=1./B;
        for(int k:{1,2,3,5}){
            Plan z;assert(dp.solve(p,q,k,z)&&feasible(z)&&check(p,q,k));
            ++pairs;
            Plan a;iota(a.a+1,a.a+n+1,1);
            double best=-1.e100;
            do{
                ++all;
                if(!feasible(a))continue;
                ++legal;a.assess();best=max(best,tangent(a,p.g));
            }while(next_permutation(a.a+1,a.a+n+1));
            assert(abs(tangent(z,p.g)-best)<1.e-5&&abs(dp.optimum-best)<1.e-5);
            miss+=z.c>B;
            sat+=dp.maxWidth==2*k;
        }
    }
    cout<<"tests "<<pairs<<" permutations "<<all<<" legal "<<legal<<" over "<<miss<<" saturated "<<sat<<"\n";
}
void eval(const Plan&p,const Plan&q,int cap,int k,const string&tag,int t,int mode,FILE*f){
    auto start=Clock::now();
    Plan z;
    bool ok=dp.solve(p,q,k,z,cap);
    auto ns=us(start);
    double d=0.,diff=0.;
    int valid=0;
    if(ok){
        assert(feasible(z));
        assert(abs(tangent(z,p.g)-dp.optimum)<1.e-4);
        assert(tangent(z,p.g)+1.e-4>=tangent(p,p.g));
        valid=z.valid();
        if(valid)d=max(0.,z.points()-p.points());
        diff=tangent(z,p.g)-tangent(p,p.g);
        if(dp.maxWidth<2*k&&q.valid()){
            assert(tangent(z,p.g)+1.e-4>=tangent(q,p.g));
        }
    }
    fprintf(f,"%s,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%lld,%.12f,%.12f,%.8f\n",tag.c_str(),t,mode,k,int(ok),valid,cap,dp.maxWidth/2,dp.activity/2,dp.groupsVisited,dp.labelsVisited,ns,q.points()-p.points(),d,diff);
}
void batch(int argc,char**argv){
    int cap=atoi(argv[1]),stride=atoi(argv[2]);
    FILE*f=fopen(argv[3],"w");assert(f);
    fprintf(f,"case,j,mode,k,done,valid,cap,width,area,groups,labels,ns,reference,gain,tangent\n");
    for(int i=4;i<argc;i++){
        string file=argv[i],tag=file.substr(file.find_last_of("/\\")+1);tag.resize(tag.size()-4);
        auto records=load(file);
        for(int t=0;t+1<(int)records.size();t+=stride){
            auto&p=records[t].p;
            for(int k:{1,2,3,4,5}){
                eval(p,records[t+1].p,cap,k,tag,t,-1,f);
                for(int look:{1,4,16})if(t>=look)eval(p,records[t-look].p,cap,k,tag,t,look,f);
            }
        }
    }
    fclose(f);
}
}
int main(int argc,char**argv){
    if(argc==1)C::verify();else C::batch(argc,argv);
}
