#define C36_HEADER
#include "portfolio.cpp"
#include "multi.hpp"
#include <bitset>
namespace C{
Weave::Builder mb;
bitset<N> initial[N],seen[N];
void collect(const vector<Plan>&all,int a,int b,bitset<N> arcs[]){
    for(int i=a;i<b;i++)for(int j=1;j<n;j++)arcs[all[i].a[j]][all[i].a[j+1]]=true;
}
int unusual(const Plan&z,bitset<N> arcs[]){
    int count=0;for(int i=1;i<n;i++)count+=!arcs[z.a[i]][z.a[i+1]];
    return count;
}
void traces(char**argv){
    auto base=load(argv[1]);auto orders=readall(argv[2]);
    FILE*f=fopen(argv[3],"rb");assert(f);
    int groups,records;read1(f,groups);read1(f,records);
    assert(groups==int(orders.size())-1&&records<80000);
    vector<Plan> bank;bank.reserve(records+1);bank.push_back(orders[0]);
    for(int t=1;t<=groups;t++){
        Plan p;int len;read1(f,len);assert(len>0);
        for(int i=1;i<=n;i++){uint16_t x;read1(f,x);p.a[i]=x;}
        p.assess();assert(p.valid()&&equal(p.a+1,p.a+n+1,orders[t].a+1));bank.push_back(p);
    }
    collect(bank,0,bank.size(),initial);collect(bank,0,bank.size(),seen);
    string out=argv[4];FILE*log=fopen((out+".csv").c_str(),"w");assert(log);
    fprintf(log,"mode,parents,complete,sets,maxsets,labels,maxlabels,checks,ns,valid,origin,score,delta,novel,added,changed,tangent\n");
    ofstream wins(out+".orders");double previous=-1.e100;
    for(int mode:{1,8,64,1000,2000}){
        int h;read1(f,h);assert(h==mode);
        int k;read1(f,k);
        int start=bank.size();
        for(int j=0;j<k;j++){
            Plan p;for(int i=1;i<=n;i++){uint16_t x;read1(f,x);p.a[i]=x;}
            p.assess();assert(p.valid());assert(p.points()<orders[0].points()+1.e-8);bank.push_back(p);
        }
        collect(bank,start,bank.size(),seen);
        Plan z;
        auto begin=Clock::now();bool ok=mb.solve(bank,0,z);auto ns=us(begin);
        int novel=0,extra=0,change=0;double high=0.,sc=orders[0].points();
        if(ok){
            assert(structok(z)&&abs(tval(z,orders[0].g)-mb.optimum)<1.e-4&&mb.optimum>=previous-1.e-4);
            previous=mb.optimum;high=(mb.optimum-tval(orders[0],orders[0].g))/max(1,orders[0].g);
            if(z.valid())sc=z.points();
            novel=unusual(z,initial);extra=unusual(z,seen);
            change=hints(orders[0],z).size();
            if(sc>orders[0].points()+1.e-9){
                wins<<mode;for(int i=1;i<=n;i++)wins<<' '<<z.a[i];wins<<'\n';
            }
        }
        fprintf(log,"%d,%d,%d,%lld,%d,%lld,%d,%lld,%lld,%d,%.12f,%.12f,%.12f,%d,%d,%d,%.12f\n",
            mode,int(bank.size())-1,int(ok),mb.used,mb.maxsets,mb.joins,mb.maxlabels,mb.checked,ns,int(ok&&z.valid()),orders[0].points(),sc,sc-orders[0].points(),novel,extra,change,high);
        fflush(log);
    }
    assert(int(bank.size())==records+1&&fgetc(f)==EOF);fclose(log);fclose(f);
}
}
int main(int argc,char**argv){C::traces(argv);}
