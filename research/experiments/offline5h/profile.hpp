#include <chrono>
namespace Meter {
using Clock=std::chrono::steady_clock;
struct Block{
    ll calls,same,moved,up,rec,empty,cycle,excess,repeat,again,over,attempts,back;
    ll steps,swaps,chord,rot,scan,total,scan_ns,cross_ns,swap_ns,motion_ns,cycles_ns;
    double temp,jit,noise,gap,expected,prob,visits,subcost;
} bucket[6],*z;
bool timing,cyclic;
int repeatedBy,kind;
double secondbest;
ll time0,time1;
ll tick(){return std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now().time_since_epoch()).count();}
struct Key{ll c;int g,e;bool operator==(Key a)const{return c==a.c&&g==a.g&&e==a.e;}};
Key key(){return {cur.c,cur.g,cur.e};}
Key prev[128],recent[128],roots[N][N];int num=0,hi=0;
void start(double f,double T,int x){
    int idx=int(f>=.08)+int(f>=.25)+int(f>=.50)+int(f>=.75)+int(f>=.862);
    z=bucket+idx;timing=((chains*31337+17807)&7)==2;
    if(timing)time0=tick();
    z->calls++;z->temp+=T/edgeScale;z->gap+=(bestVal-cur.value())*price/edgeScale;
    int u=cur.a[x],v=cur.a[x+1];
    z->again+=(roots[u][v]==key());roots[u][v]=key();
    num=1;prev[0]=key();cyclic=false;repeatedBy=0;secondbest=-1.e90;
}
void step(double orig,int a,int b,int c,int d,int depth){
    ++z->steps;
    if(b==c)z->rot++;else if(b-a==1&&d-c==1)z->swaps++;else z->chord++;
    auto k=key();bool rep=false;
    for(int i=0;i<num;i++)if(k==prev[i]){rep=true;break;}
    z->repeat+=rep;
    if(k==prev[0])cyclic=true;
    if(cyclic)repeatedBy++;
    if(!rep)secondbest=max(secondbest,cur.value());
    assert(num<128);prev[num++]=k;
}
void finish(const Plan &q,double T,double orig){
    bool changed=memcmp(q.a+1,cur.a+1,n*sizeof(int))!=0;
    z->moved+=changed;z->up+=cur.value()>orig+1.e-13;
    if(changed){
        auto k=key();
        bool repeated=false;
        for(int i=0;i<min(128,hi);i++)if(k==recent[i])repeated=true;
        z->over+=repeated;recent[hi++&127]=k;
    }
    z->cycle+=cyclic;z->excess+=repeatedBy;
    if(!changed&&cyclic&&secondbest> -1.e90){
        double w=min(0.,(secondbest-orig)*price/T);
        z->expected+=exp(w);
    }
    if(timing){
        auto cost=tick()-time0;
        z->total+=cost;
        if(cyclic)z->cycles_ns+=cost;
    }
}
void save(){
    auto f=fopen(getenv("PROFILE"),"wb");assert(f);
    fwrite(bucket,sizeof(Block),6,f);if(fclose(f))abort();
}
}
