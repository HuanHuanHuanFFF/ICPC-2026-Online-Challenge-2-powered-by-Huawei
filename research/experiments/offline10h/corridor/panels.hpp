// C19. For each cut, combine either parent ranking of X with either ranking of Y.
#include <cstring>
namespace Panels {
using U=uint64_t;
constexpr int H=Tide::H,C=H*4;
struct Mask {
    U bits[8]{};
    int xors=0;
    inline void flip(int x){bits[x>>6]^=1ULL<<(x&63);xors^=x;}
    inline bool has(int x)const{return (bits[x>>6]>>(x&63))&1;}
    inline int add(const Mask&right)const{
        int y=xors^right.xors;
        if(!y||y>n)return 0;
        int h=y>>6;
        if((bits[h]^right.bits[h])!=(1ULL<<(y&63)))return 0;
        for(int j=0;j<8;j++)if(j!=h&&bits[j]!=right.bits[j])return 0;
        return y;
    }
};
struct Label{double v;int x;};
struct State{Mask s;ll output;int size;Label f[8];};
struct Solver{
    Tide::Sweep w;
    State row[2][C];
    unsigned track[N][C*8];
    int crossing[N],fresh[N];
    int expanded,labels;
    double optimum;
    void solve(const Plan&A,const Plan&B,Plan&ans,int pattern=15){
        w.init(A,B);int steps=0;
        expanded=labels=0;
        double scale=max(1,A.g),toll=scale*invB,penalty=scale*.000002;
        Mask prefix;ll sum=0;
        row[0][0].s=prefix;row[0][0].output=0;row[0][0].size=1;
        row[0][0].f[0]={0.,0};
        for(int i=1;i<4;i++)row[0][i].size=-1;
        for(int t=0;t<n;t++){
            int x=A.a[t+1],y=B.a[t+1];
            int k=w.advance(x,y,t);
            if(w.a[y]<=t){
                int i=0;while(crossing[i]!=y)++i;
                for(int j=i;j+1<k;j++)crossing[j]=crossing[j+1];
            }
            if(w.b[x]>t+1)crossing[w.w-1]=x;
            int m=k;
            if(w.b[x]<=t){
                assert(fresh[0]==x);
                --m;for(int j=0;j<m;j++)fresh[j]=fresh[j+1];
            }
            if(w.a[y]>t+1){
                while(m&&w.a[fresh[m-1]]>w.a[y])fresh[m]=fresh[m-1],--m;
                fresh[m]=y;
            }
            prefix.flip(x);sum+=V[x].o;
            auto*src=row[t&1],*dst=row[1-(t&1)];
            Mask ways[4]={prefix,prefix,prefix,prefix};
            ll output[4]={sum,sum,sum,sum};
            for(int d=0;d<=w.w;d++){
                int slot=4*d;
                for(int side=0;side<4;side++){
                    auto&child=dst[slot+side];child.size=-1;
                    if(!(pattern>>side&1))continue;
                    if(d){
                        int v=(side&1)?crossing[w.w-d]:w.excess[d-1];
                        int u=(side&2)?fresh[d-1]:w.missing[d-1];
                        ways[side].flip(v);ways[side].flip(u);output[side]+=V[u].o-V[v].o;
                    }
                    bool same=false;
                    for(int i=0;i<side;i++){
                        auto&v=dst[slot+i];
                        same|=v.size>=0&&v.s.xors==ways[side].xors&&!memcmp(v.s.bits,ways[side].bits,sizeof v.s.bits);
                    }
                    if(!same){
                        ++expanded;
                        child.size=0;child.output=output[side];child.s=ways[side];
                    }
                }
            }
            for(int i=0;i<4*(k+1);i++){
                auto&u=src[i];if(u.size<=0)continue;
                int lo=i/4-int(u.s.has(x));
                for(int j=lo*4;j<4*(min(lo+1,w.w)+1);j++){
                    auto&v=dst[j];if(v.size<0)continue;
                    int z=u.s.add(v.s);if(!z)continue;
                    assert(!u.s.has(z)&&u.output+V[z].o==v.output);
                    double best=-1.e100;int at=-1;
                    for(int h=0;h<u.size;h++){
                        auto e=E[u.f[h].x][z];double a=u.f[h].v+e.g-penalty*e.e;
                        if(a>best)best=a,at=i*8+h;
                    }
                    assert(v.size<8);
                    track[t][j*8+v.size]=(at<<9)|z;
                    v.f[v.size++]={best-toll*(u.output*V[z].p),z};
                    ++labels;
                }
            }
            ++steps;
        }
        int group=__builtin_ctz(pattern);
        auto&v=row[n&1][group];int at=-1;optimum=-1.e100;
        for(int j=0;j<v.size;j++)if(v.f[j].v>optimum)optimum=v.f[j].v,at=group*8+j;
        assert(at>=0);
        ans=A;
        for(int t=n-1;t>=0;t--){
            unsigned h=track[t][at];at=h>>9;ans.a[t+1]=h&511;
        }
        ans.assess();
    }
};
}
