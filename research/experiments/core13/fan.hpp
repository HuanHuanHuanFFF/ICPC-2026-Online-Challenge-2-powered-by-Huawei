// Reconnect an alternating cycle at nonzero temperature. Work with a moving
// legal permutation; all endpoints here are cut positions inside [base,base+k].
namespace fan {
using Mask=uint64_t;
constexpr int K=64, F=10;
struct Piece {Mask pred; int low,high;};
struct Jump {int to; double key;};
Piece piece[K][K];
Jump cand[K][F];
int deg[K], arc[K], k, base, root, capacity, depthMax;
int path[K], chosen[K], bestK;
double delta[K][K], noiseScale, high, tolerance, rate;
bool backward;
ll freeC;
#ifdef FAN_CHECK
long long tries, nodes, legal, selected[16];
#endif

// The desired reconnection is specified by a permutation of the cut ends.
// Walk it once: a premature arrival at the right endpoint means a subtour.
inline void close(Mask cuts,int depth,double change){
    int left=__builtin_ctzll(cuts),now=left,at=left;
    Mask used=(1ULL<<(left+1))-1;
    ll output=sumLen[base+at],cost=0;
    for(int i=1;i<depth;++i){
        int v=arc[now];
        Mask rest=cuts&((~0ULL<<v)<<1);
        if(!rest)return;
        now=__builtin_ctzll(rest);
        const Piece &r=piece[v][now];
        if(at-v<r.low || at-v>r.high || (r.pred&~used))return;
        used|=((~0ULL<<v)<<1)&~((~0ULL<<now)<<1);
        cost+=(output-sumLen[base+v])*(sumPrice[base+now]-sumPrice[base+v]);
        output+=sumLen[base+now]-sumLen[base+v];
        at+=now-v;
        path[i]=v*K+now;
    }
    if(cost>freeC)return;
#ifdef FAN_CHECK
    ++legal;
#endif
    double weight=change-cost*rate;
    if(weight+10.4*noiseScale<=high)return;
    weight+=noiseScale*globalSearch::gumbel[rnd(16384)];
    if(weight<=high)return;
    high=weight;
    bestK=depth;
    chosen[0]=left;
    copy(path+1,path+depth,chosen+1);
}

void dfs(int i,Mask cuts,int depth,double value,double balance){
    if(--capacity<0)return;
#ifdef FAN_CHECK
    ++nodes;
#endif
    if(depth>=3 && (depth&1)){
        int u=backward?root:i,v=backward?i:root;
        double z=value+delta[u][v];
        if(z>high-tolerance){
            arc[u]=v;
            close(cuts,depth,z);
        }
    }
    if(depth>=depthMax)return;
    int last=min(deg[i],depth==1?F:depth==2?6:depth<6?4:2);
    for(int t=0;t<last;++t){
        auto [j,score]=cand[i][t];
        if(balance+score<0 || capacity<=0)break;
        if((cuts>>j)&1)continue;
        int u=backward?j:i,v=backward?i:j;
        arc[u]=v;
        dfs(j,cuts|(1ULL<<j),depth+1,value+delta[u][v],balance+score);
    }
}

bool jump(int l,int size,double temp,int width){
    base=l-1;k=size;
    const auto &a=cur.a;
    double inv=1./max(1,cur.quality);
    auto w=[&](int i,int j){
        const Edge &e=edge[a[base+i]][a[base+j+1]];
        return inv*e.gain-2e-6*e.risk;
    };
    rate=1./budget;
    freeC=budget-cur.cost;
    noiseScale=temp;
    bestK=0;
    backward=rnd(2);
    high=temp*globalSearch::gumbel[rnd(16384)];
    tolerance=temp*9.4+edgeScale*.53;
    depthMax=5+2*rnd(4);
    double old[K],reduced[K];
    int low[K+1],up[K+1];
    for(int i=0;i<=k;++i){
        old[i]=w(i,i);
        reduced[i]=globalSearch::loss[a[base+i]][a[base+i+1]];
    }
    // Tighten each port by its fixed external neighbours.
    low[0]=up[0]=base; low[k+1]=up[k+1]=base+k+1;
    for(int j=1;j<=k;++j){
        int x=a[base+j];
        low[j]=max(lo[x],base+1);up[j]=min(hi[x],base+k);
        Mask dep=0;
        for(int y:pred[x])if(pos[y]>base)dep|=1ULL<<(pos[y]-base);
        int b=lo[x]-base-j,e=hi[x]-base-j;
        for(int i=j-1;i>=0;--i){
            if(i<j-1){
                auto &r=piece[i][j-1];
                b=max(b,r.low);
                e=min(e,r.high);
                dep|=r.pred;
            }
            piece[i][j]={dep&((1ULL<<(i+1))-1),b,e};
        }
    }
    // Price each entering edge by the two displaced old edges; its local
    // price is mixed with a reduced assignment cost, never used for scoring.
    const double beta=.18+.16*rnd(5),mix=.15*rnd(6);
    const double scale=edgeScale*(.06+.10*rnd(4));
    for(int i=0;i<=k;++i){
        int count=0;
        for(int j=0;j<=k;++j)if(i!=j){
            int u=backward?j:i, v=backward?i:j;
            delta[u][v]=-INF;
            if(up[u]+1<low[v+1] || low[u]+1>up[v+1] || u==v+1)continue;
            double res=globalSearch::loss[a[base+u]][a[base+v+1]];
            if(res>1e20)continue;
            double add=w(u,v);
            delta[u][v]=add-old[u];
            double raw=add-(1-beta)*old[i]-beta*old[j];
            double guided=(1-beta)*reduced[i]+beta*reduced[j]-res;
            double key=raw+mix*(guided-raw);
            if(count==F && key<=cand[i][F-1].key)continue;
            int at=min(count,F-1);
            while(at && key>cand[i][at-1].key){
                cand[i][at]=cand[i][at-1];
                --at;
            }
            cand[i][at]={j,key};
            if(count<F)++count;
        }
        deg[i]=count;
    }
    int offset=rnd(k+1);
    for(int t=0;t<=k;++t){
        root=(offset+t)%(k+1);
        capacity=width;
        dfs(root,1ULL<<root,1,0,scale+3.5*temp+beta*max(0.,min(reduced[root],edgeScale)));
    }
#ifdef FAN_CHECK
    ++tries;
#endif
    if(!bestK)return false;
    Route s=cur;
    int at=base+chosen[0];
    for(int t=1;t<bestK;++t){
        int y=chosen[t]%K;
        for(int i=chosen[t]/K+1;i<=y;++i)s.a[++at]=a[base+i];
    }
    s.measure();
#ifdef FAN_CHECK
    ++selected[bestK];
    int p[N]{};
    for(int i=1;i<=n;++i){
        int x=s.a[i];
        assert(x>=1&&x<=n&&!p[x]&&lo[x]<=i&&hi[x]>=i);
        for(int y:pred[x])assert(p[y]);
        p[x]=i;
    }
    assert(s.cost<=budget);
#endif
    if(s.cost>budget || (temp<=0 && s.value()<=cur.value()+1e-14))return false;
    cur=s;
    record(cur);
    refresh(l,base+k);
    return true;
}

void run(double until,double theta,int mode){
    cur=best;
    refresh(1,n);
    double t=elapsed(),start=t,offset=0;
    int count=0,success=0;
    while(t<until){
        double progress=(t-start)/(until-start);
        double temp=theta*edgeScale*exp(offset-1.7*progress);
        if(progress>.92)temp=0;
        int size=min(n,mode==1?13+rnd(15):mode==2?36+rnd(26):17+rnd(36));
        int l=1+rnd(n-size+1);
        bool change=jump(l,size,temp,mode==2?88:40);
        success+=change;
        if(mode!=3){
            for(int i=0;i<4+(change?9:0);++i){
                int c=min(n-1,l+rnd(size));
                pivot::sample(c,11+rnd(20),temp,-1);
            }
        }
        if(++count%128==0){
            double target=.55*exp(-3.3*progress);
            offset=clamp(.94*offset+clamp(.30*log(128*target/(success+1)),-.14,.14),-.55,.58);
            success=0;
        }
        t=elapsed();
    }
}
}
