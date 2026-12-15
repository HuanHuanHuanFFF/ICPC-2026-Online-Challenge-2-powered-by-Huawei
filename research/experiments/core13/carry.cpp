// An overlapping ribbon of rotations. A state has already emitted all of
// [1..i] except B=(p,q]. Reading U,V emits V,B and carries U to the next
// step. ABCDEFG -> CAEBGDF, which need not be a separable permutation.
// Terminal objective is the tangent to log; hard budget is relaxed to
// provide a certificate for the entire neighborhood.
#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V14.cpp"
#undef main
namespace carry {
constexpr int M=21;
double w[N][N];
int rightRoom[N][M],leftRoom[N][M];
uint64_t bad[N][M];
struct State{double value;int lastPacked;};
State memo[N][M][M][M];
struct Ans{double gain;int i,d,z,s;};
long long examined;
void init(int width){
    for(int i=0;i<=n;++i){
        for(int j=0;j<=n+1;++j){
            Edge e=edge[cur.a[i]][cur.a[j]];
            w[i][j]=e.gain/double(cur.quality)-2.e-6*e.risk;
        }
        rightRoom[i][0]=leftRoom[i][0]=n;
        bad[i][0]=0;
        for(int v=1;v<=min(width,n-i);++v){
            int x=cur.a[i+v];
            rightRoom[i][v]=min(rightRoom[i][v-1],hi[x]-i-v);
            leftRoom[i][v]=min(leftRoom[i][v-1],i+v-lo[x]);
            bad[i][v]=bad[i][v-1];
            for(int y:pred[x])if(0<=i-pos[y]&&i-pos[y]<63)bad[i][v]|=1ULL<<(i-pos[y]);
        }
    }
}
Ans solve(int width){
    double unit=1./budget;
    for(int i=0;i<=n;++i)for(int d=1;d<=width;++d)
        for(int z=0;z<=width;++z)for(int s=0;s<=width;++s)memo[i][d][z][s]={-INF,-1};
    Ans opt{};
    examined=0;
    for(int i=1;i<=n;++i){
        for(int d=1;d<=min(i,width);++d){
            memo[i][d][0][0]={-w[i-d][i-d+1],-1};
            for(int z=0;z<=min(width,i-d);++z){
                int q=i-z,p=q-d;
                if(z>rightRoom[p][d])continue;
                int h=min(p,z?width:0);
                for(int s=0;s<=h;++s){
                    auto a=memo[i][d][z][s];
                    double finish=a.value+w[p-s][p+1]+w[q][i+1]-w[i][i+1];
                    if(finish>opt.gain)opt={finish,i,d,z,s};
                }
                for(int u=1;u<=min(width,n-i-1);++u){
                    int t=i+u;
                    double offer=-INF;
                    int src=-1;
                    for(int s=0;s<=h;++s){
                        double proposal=memo[i][d][z][s].value+w[p-s][t+1];
                        if(proposal>offer)offer=proposal,src=s;
                    }
                    if(src<0)continue;
                    offer-=w[i][i+1]+w[t][t+1];
                    int cap=min({n-t,width,rightRoom[i][u],rightRoom[p][d]-z});
                    uint64_t mask=((1ULL<<u)-1)|(((1ULL<<d)-1)<<(u+z));
                    ll L=sumLen[q]-sumLen[p]+sumLen[t]-sumLen[i];
                    ll P=sumPrice[q]-sumPrice[p]+sumPrice[t]-sumPrice[i];
                    for(int v=1;v<=cap;++v){
                        if(leftRoom[t][v]<u+d||(mask&bad[t][v]))break;
                        ++examined;
                        int r=t+v;
                        ll dc=(sumLen[r]-sumLen[t])*P-(sumPrice[r]-sumPrice[t])*L;
                        double val=offer+w[r][p+1]-dc*unit;
                        auto &dst=memo[r][u][v][z];
                        if(val>dst.value)dst={val,d*M+src};
                    }
                }
            }
        }
    }
    return opt;
}
int restore(Ans o,Route &out){
    out=cur;
    if(o.gain<1e-12)return 0;
    int i=o.i,d=o.d,z=o.z,s=o.s,tail=i,k=0;
    auto write=[&](int l,int r){for(int h=r;h>l;--h)out.a[tail--]=cur.a[h];};
    write(i-z-d,i-z);
    while(z){
        int code=memo[i][d][z][s].lastPacked;
        assert(code>=0);++k;
        int prev=i-d-z;
        write(prev-s-code/M,prev-s);
        write(i-z,i);
        i=prev;z=s;s=code%M;d=code/M;
    }
    assert(tail==i-d);
    out.measure();
    for(int at=1;at<=n;++at)pos[out.a[at]]=at;
    for(int at=1;at<=n;++at){
        int x=out.a[at];
        assert(pos[x]==at&&lo[x]<=at&&hi[x]>=at);
        for(int y:pred[x])assert(pos[y]<at);
    }
    refresh(1,n);
    double trueTangent=(out.quality-cur.quality)/double(cur.quality)
        -2.e-6*(out.risk-cur.risk)-(out.cost-cur.cost)/double(budget);
    assert(abs(o.gain-trueTangent)<1.e-11);
    return k;
}
}
#ifndef main_macro_for_test
int main(int,char**argv){
    readInput();prepare();
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>cur.a[i];
    if(!f)return 2;
    cur.measure();refresh(1,n);
    int width=atoi(argv[2]);assert(width>0&&width<carry::M);
    carry::init(width);
    auto o=carry::solve(width);Route dest;
    int k=carry::restore(o,dest);
    double point=1.e2*exp(cur.value())/(qsum+1.e5*(n-1));
    cout<<setprecision(12)<<elapsed()<<" "<<carry::examined<<" "<<k<<" "
        <<(o.gain<1.e-12?0:point*expm1(o.gain))<<" "<<(dest.cost<=budget?point*expm1(dest.value()-cur.value()):0)<<"\n";
}
#endif
