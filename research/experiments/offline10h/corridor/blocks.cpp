#define C15_HEADER
#include "project.cpp"
namespace Ledger{constexpr int S=1<<23;}
int W[N][N];
#include "block.hpp"
namespace C{
Pieces::Solver sl;
void test(int reps){
    mt19937 rnd(12030413);
    ll ok=0,none=0,paths=0,invalid=0;
    for(int iter=0;iter<reps;iter++){
        n=2+rnd()%9;init();Q=1+rnd()%500000;
        Plan p,q,z;
        iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,rnd);q=p;
        int start=1+rnd()%(n-1),finish=start+1+rnd()%(n-start);
        if(iter%2)shuffle(q.a+1,q.a+n+1,rnd);
        else rotate(q.a+start,q.a+start+1+rnd()%(finish-start),q.a+finish+1);
        int first[N],second[N],next[N]={};
        for(int i=1;i<=n;i++){
            first[p.a[i]]=i;second[q.a[i]]=i;
            if(i<n)next[p.a[i]]=p.a[i+1];
        }
        for(int x=1;x<=n;x++){
            V[x]={min(first[x],second[x]),max(first[x],second[x]),int(rnd()%50001),int(1+rnd()%10000)};
            if(iter%3==0)V[x].l=1,V[x].r=n;
            for(int y=1;y<=n;y++){
                if(first[y]<first[x]&&second[y]<second[x])V[x].pre.push_back(y);
                E[x][y]={int(rnd()%100001),int(rnd()%1001)};
                W[x][y]=rnd()%7?int(rnd()%200001)-100000:-Ledger::S;
            }
        }
        p.assess();q.assess();B=max({1LL,p.c,q.c});invB=1./B;
        for(int split:{0,1}){
            sl.setup(p,q,split);
            int m=sl.size;
            bool allowed[1024]={};
            for(int t=1;t<=m;t++){
                int x=0,y=0;
                for(int j=1;j<=t;j++){x|=1<<(j-1);y|=1<<(sl.q[j]-1);}
                int w=__builtin_popcount(x&~y);
                for(int d=0;d<=w;d++){
                    int need=t-d,more=d,mask=0;
                    for(int j=1;j<=m;j++){
                        int b=1<<(sl.q[j]-1);
                        int&cnt=(x&b)?need:more;
                        if(cnt){--cnt;mask|=b;}
                    }
                    allowed[mask]=true;
                }
            }
            int decided[11]={};Plan a;
            double fee[2]={-1.e100,-1.e100};
            auto search=[&](auto&&self,int step,int at,int mask)->void{
                if(step>m){
                    if(!structok(a)){++invalid;return;}
                    a.assess();++paths;double h=tval(a,p.g);
                    fee[0]=max(fee[0],h);
                    for(int i=1;i<n;i++){
                        int x=a.a[i],y=a.a[i+1];
                        if(next[x]!=y||second[y]==second[x]+1||W[x][y]>=0||W[x][y]<=-Ledger::S/2)continue;
                        fee[1]=max(fee[1],h-.88*W[x][y]);
                    }
                    return;
                }
                for(int i=1;i<=m;i++){
                    int b=1<<(i-1);
                    if((mask&b)||!allowed[mask|b])continue;
                    int to=at;auto&v=sl.b[i];
                    for(int j=v.start;j<=v.stop;j++)a.a[to++]=p.a[j];
                    self(self,step+1,to,mask|b);
                }
            };
            search(search,1,1,0);
            for(int b=0;b<2;b++){
                int pivot=-1;bool found=sl.solve(p,q,z,p.g,pivot,b,.88,split);
                if(!found){assert(fee[b]<-1.e90);++none;continue;}
                assert(structok(z));
                double trueval=tval(z,p.g);
                if(b){
                    int j=1;while(j<=n&&z.a[j]!=pivot)++j;
                    assert(j<n&&z.a[j+1]==next[pivot]);
                    trueval-=.88*W[pivot][z.a[j+1]];
                }
                assert(abs(fee[b]-trueval)<1.e-5);
                ++ok;
            }
        }
    }
    cout<<"pair count "<<reps<<" feasible "<<ok<<" no debt "<<none<<" feasible paths "<<paths<<" forbidden "<<invalid<<"\n";
}
void sample(int argc,char**argv){
    FILE*f=fopen(argv[1],"w");assert(f);
    fprintf(f,"case,t,arm,size,nodes,ns,over,delta\n");
    for(int i=2;i<argc;i++){
        string file=argv[i],tag=file.substr(file.find_last_of("/\\")+1);tag.resize(tag.size()-4);
        auto v=load(file);
        for(int t=1;t+1<(int)v.size();t++){
            auto&p=v[t].p;auto&q=v[t-1].p;
            Plan a,z;
            for(int k=0;k<=2;k++){
                double best=p.points();int ix=-1,count=0,over=0;
                auto start=Clock::now();
                for(int j=0;j<2;j++){
                    bool b=sl.solve(j?q:p,j?p:q,z,j?q.g:p.g,ix,false,0.,k);
                    assert(b&&structok(z));
                    if(z.c<=B)best=max(best,z.points());
                    else ++over;
                    count+=sl.labels;
                }
                ll ns=us(start);
                fprintf(f,"%s,%d,%d,%d,%d,%lld,%d,%.12f\n",tag.c_str(),t,k,sl.size,count,ns,over,best-p.points());
            }
        }
    }
    fclose(f);
}
}
int main(int argc,char**argv){if(argc==2)C::test(atoi(argv[1]));else C::sample(argc,argv);}
