#define C36_HEADER
#include "portfolio.cpp"
#include "discharge.hpp"
namespace C{
using Z=__int128_t;
Z tangent(const Plan&z,int h){
    return Z(500000)*B*(z.g-Q)-Z(h)*B*z.e-Z(h)*500000*(z.c-Cbase);
}
void check(char**argv){
    auto data=load(argv[1]);auto raw=readall(argv[2]);
    FILE*f=fopen(argv[3],"rb");assert(f);
    int groups,m;read1(f,groups);read1(f,m);assert(groups+1==(int)raw.size()&&m<80000);
    vector<Plan> v;v.reserve(m+1);
    auto ingest=[&](){
        Plan p;
        for(int i=1;i<=n;i++){uint16_t x;read1(f,x);p.a[i]=x;}
        p.assess();assert(p.valid());v.push_back(p);
    };
    for(int j=0;j<groups;j++){int length;read1(f,length);ingest();}
    for(int tag:{1,8,64,1000,2000}){
        int val,k;read1(f,val);read1(f,k);assert(tag==val);
        for(int j=0;j<k;j++)ingest();
    }
    assert(v.size()==size_t(m)&&fgetc(f)==EOF);fclose(f);
    string out=argv[4],tag=out.substr(out.find_last_of("/\\")+1);
    string source=argv[5];
    Plan root=raw[0];
    ifstream opt(source+"/"+tag+".orders");
    int gen;
    while(opt>>gen){
        Plan alt;
        for(int j=1;j<=n;j++)opt>>alt.a[j];
        alt.assess();assert(alt.valid());
        if(alt.points()>root.points())root=alt;
    }
    Weave::Builder mb;string bound;
    ifstream conf(out+".gap");conf>>bound;mb.maxloss=0;
    for(char c:bound)mb.maxloss=10*mb.maxloss+c-'0';
    assert(mb.maxloss>0);
    v.front().g=root.g;Plan z;
    auto start=Clock::now();
    assert(mb.solve(v,0,z));
    assert(mb.optimum==tangent(z,root.g));
    assert(mb.maxloss==mb.optimum-tangent(root,root.g));
    assert(mb.start.size()==mb.trace.size()+1);
    int terms=0,legal=0,better=0;ll visited=0;
    bool clipped=false;
    ofstream record(out+".proof");
    record<<B<<' '<<root.g<<' '<<root.e<<' '<<root.c<<'\n';
    auto search=[&](auto&&self,int t,int h,Z loss)->void{
        if(loss>=mb.maxloss||clipped)return;
        if(++visited>50000000){clipped=true;return;}
        if(t<0){
            assert(h==0);++terms;
            z.assess();
            assert(structok(z)&&tangent(z,root.g)==mb.optimum-loss);
            if(!z.valid())return;
            ++legal;
            if(z.points()>root.points()+1e-11)++better;
            record<<z.g<<' '<<z.e<<' '<<z.c;
            for(int i=1;i<=n;i++)record<<' '<<z.a[i];record<<'\n';
            return;
        }
        int i=mb.offsets[t]+h;
        auto a=mb.trace[i];
        z.a[t+1]=a&511;
        self(self,t-1,a>>9,loss);
        for(int j=mb.start[i];j<mb.start[i+1];j++){
            auto&step=mb.extras[j];
            self(self,t-1,step.first,loss+step.second);
        }
    };
    const auto&final=mb.rows[n&1].labels;
    for(int i=0;i<(int)final.size();i++)search(search,n-1,i,mb.optimum-final[i].val);
    ofstream stats(out+".csv");
    stats<<"case,labels,extra,visited,leaves,legal,better,clipped,ns\n";
    stats<<tag<<','<<mb.trace.size()<<','<<mb.extras.size()<<','<<visited<<','<<terms<<','<<legal<<','<<better<<','<<int(clipped)<<','<<us(start)<<'\n';
}
}
int main(int argc,char**argv){C::check(argv);}
