#define C36_HEADER
#include "portfolio.cpp"
#include "multi.hpp"
namespace C{
Weave::Builder mb;
void unit(int count){
    mt19937 gen(681143);long long tested=0,paths=0;
    for(int trial=0;trial<count;trial++){
        n=2+gen()%8;init();Q=10000;Cbase=10;
        for(int i=1;i<=n;i++){
            V[i].p=1+gen()%10000;V[i].o=gen()%50001;
            for(int j=1;j<=n;j++)E[i][j]={int(gen()%100000),int(gen()%1000)};
        }
        vector<Plan> p(2+gen()%5);
        B=1;
        for(auto&z:p){
            iota(z.a+1,z.a+n+1,1);shuffle(z.a+1,z.a+n+1,gen);z.assess();B=max(B,z.c);
        }
        invB=1./B;
        for(int mode=0;mode<=2;mode++){
            bool masks[512]={};masks[0]=true;
            for(int i=0;i<(int)p.size();i++)for(int j=0;j<(int)p.size();j++){
                if(i!=j&&(!mode||(mode==1&&i&&j)))continue;
                int left=0,right=0;
                for(int t=1;t<=n;t++){
                    left|=1<<(p[i].a[t]-1);right|=1<<(p[j].a[t]-1);
                    int w=__builtin_popcount(left&~right);
                    for(int d=0;d<=w;d++){
                        int state=0,k=t-d,r=d;
                        for(int h=1;h<=n;h++){
                            int b=1<<(p[j].a[h]-1);
                            int&quota=(left&b)?k:r;
                            if(quota)--quota,state|=b;
                        }
                        masks[state]=true;
                    }
                }
            }
            double top=-1.e90;Plan a;
            auto dfs=[&](auto&&self,int t,int mask)->void{
                if(t>n){a.assess();top=max(top,tval(a,p[0].g));++paths;return;}
                for(int j=1;j<=n;j++){
                    int h=1<<(j-1);if(!(mask&h)&&masks[mask|h]){a.a[t]=j;self(self,t+1,mask|h);}
                }
            };
            dfs(dfs,1,0);
            Plan z;assert(mb.solve(p,mode,z,true)&&structok(z));
            assert(abs(top-tval(z,p[0].g))<1.e-4&&abs(top-mb.optimum)<1.e-4);
            ++tested;
        }
    }
    cout<<"worlds "<<count<<" instances "<<tested<<" verified paths "<<paths<<"\n";
}
void test(int argc,char**argv){
    string root=argv[1],file=argv[2];int ceiling=atoi(argv[3]);
    FILE*log=fopen((file+".csv").c_str(),"w");assert(log);
    fprintf(log,"case,n,donors,mode,complete,offered,sets,maxsets,labels,maxlabels,checks,ns,ok,origin,score,delta,novel,changed,upper\n");
    ofstream orders(file+".orders");
    for(int i=4;i<argc;i++){
        string name=argv[i],tag=name.substr(name.find_last_of("/\\")+1);tag.resize(tag.size()-4);
        auto previous=load(root+"/"+tag+".bin");auto raw=readall(name);
        vector<Plan> bank;
        for(auto&candidate:raw){
            bool dup=false;
            for(auto&q:bank)if(equal(q.a+1,q.a+n+1,candidate.a+1)){dup=true;break;}
            if(!dup)bank.push_back(candidate);
        }
        stable_sort(bank.begin(),bank.end(),[](const Plan&a,const Plan&b){return a.points()>b.points();});
        if(ceiling>0&&ceiling<(int)bank.size())bank.resize(ceiling);
        auto&p=bank[0];bool support[N][N]={};
        for(auto&v:bank)for(int j=1;j<n;j++)support[v.a[j]][v.a[j+1]]=true;
        double best=-1.e100;
        for(int mode=0;mode<=2;mode++){
            Plan z;auto start=Clock::now();bool ok=mb.solve(bank,mode,z);auto ns=us(start);
            int novel=0,changed=0;double gain=0.,high=0.;
            if(ok){
                assert(structok(z)&&abs(mb.optimum-tval(z,p.g))<1.e-4);
                assert(mb.optimum>=best-1.e-4);best=mb.optimum;
                high=(mb.optimum-tval(p,p.g))/max(p.g,1);
                for(int j=1;j<n;j++)novel+=!support[z.a[j]][z.a[j+1]];
                changed=hints(p,z).size();
                gain=z.valid()?z.points()-p.points():0.;
                if(gain>1.e-9){
                    orders<<tag<<' '<<mode;
                    for(int j=1;j<=n;j++)orders<<' '<<z.a[j];orders<<'\n';
                }
            }
            fprintf(log,"%s,%d,%d,%d,%d,%lld,%lld,%d,%lld,%d,%lld,%lld,%d,%.12f,%.12f,%.12f,%d,%d,%.14f\n",
                tag.c_str(),n,int(bank.size()),mode,int(ok),mb.offered,mb.used,mb.maxsets,mb.joins,mb.maxlabels,mb.checked,ns,int(ok&&z.valid()),p.points(),p.points()+gain,gain,novel,changed,high);
            fflush(log);
        }
    }
    fclose(log);
}
}
int main(int argc,char**argv){if(argc==2)C::unit(atoi(argv[1]));else C::test(argc,argv);}
