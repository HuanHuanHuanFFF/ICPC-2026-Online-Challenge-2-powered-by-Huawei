// T30. A finite-width ordered frontier. Input and output use original task identifiers.
namespace Slope {
using namespace Junction;
constexpr int MAXK=11;
template<int K>
struct Board {
    static constexpr int W=1<<(K-1),D=2*K,B=K+1;
    struct Node {H v[D];unsigned live;};
    Node table[B][W];
    H weight0[N][4*K+1];
    int mass[W],missing[W];
    unsigned char prev[N][W][D];
    static inline int jump(int bits){return 1+__builtin_ctz(unsigned(~bits));}
    // x=old position of last task. Relative code x-b+K-1.
    bool get(Solution& good){
        for(int i=0;i<=n;i++)
            for(int j=max(1,i-2*K);j<=min(n,i+2*K);j++)
                weight0[i][2*K+j-i]=weight(root[i],root[j]);
        for(int i=0;i<B;i++)for(auto &z:table[i])z.live=0;
        auto &e=table[0][0];e.live=1u<<(K-1);e.v[K-1]=0;
        for(int b=0;b<n;b++){
            auto *row=table[b%B];
            const int s=min(n-b,K);
            // graph: predecessors in [b+1,b+K]. No one after j can precede j in a valid root.
            int req[K]={},maxbit=1<<(s-1);
            for(int i=0;i<s;i++)for(int p:pre0[b+1+i])if(p>b)req[i]|=1<<(p-b-1);
            mass[0]=sumO[b];
            for(int mask=0;mask<maxbit;mask++){
                int m=mask<<1;
                if(mask)mass[mask]=mass[mask&(mask-1)]+O[root[b+1+__builtin_ctz(m)]];
                Node &u=row[mask];unsigned tails=u.live;
                if(!tails)continue;
                u.live=0;
                int t=b+__builtin_popcount(mask)+1;
                for(int options=((1<<s)-1)^m;options;options&=options-1){
                    int i=__builtin_ctz(options),y=b+1+i,x=root[y];
                    if(t<lo[x]||t>hi[x]||(req[i]&~m))continue;
                    int h=-1;H v=-INF;
                    for(unsigned q=tails;q;q&=q-1){
                        int k=__builtin_ctz(q),z=k+b-K+1;
                        H a=u.v[k]+weight0[z][2*K+y-z];if(a>v)v=a,h=k;
                    }
                    v-=H(500000)*d*mass[mask]*P[x];
                    int next=i?b:b+jump(mask),f=(m|(1<<i))>>(next-b+1),g=y-next+K-1;
                    Node &z=table[next%B][f];
                    // The parent SET is unique for this last task. No max across masks.
                    assert(h>=0&&g>=0&&g<D&&!(z.live&(1u<<g)));
                    z.live|=1u<<g;z.v[g]=v;prev[next][f][g]=h;
                    ++iterations;
                }
            }
        }
        const Node& end=table[n%B][0];
        H v=-INF;int h=-1;
        for(unsigned q=end.live;q;q&=q-1){
            int k=__builtin_ctz(q);if(end.v[k]>v)v=end.v[k],h=k;
        }
        assert(h>=0);
        good.plan[0]=0;
        for(int t=n,b=n,f=0;t>=1;t--){
            int y=h+b-K+1;
            good.plan[t]=root[y];h=prev[b][f][h];
            if(y>b)f^=1<<(y-b-2);
            else{int shift=b-y+1;f=(f<<shift)|((1<<(shift-1))-1);b=y-1;}
        }
        good.price();
        assert(good.delta==v-H(cap)*(500000LL*(d-Q)-L(d)*r0)+H(500000)*d*(c0-C0));
        assert(good.delta>=0);
        return true;
    }
};
template<int K=3>
void solve(int width,Solution& good){
    if(width==K){
        static Board<K> work;work.get(good);return;
    }
    if constexpr(K<MAXK)solve<K+2>(width,good);
    else abort();
}
}
