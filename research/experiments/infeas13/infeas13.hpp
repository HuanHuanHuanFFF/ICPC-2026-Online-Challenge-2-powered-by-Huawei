// Candidate. Include below rescue13 in CF2291A-Relay-Search-Astra-V9.cpp.
// Optional endgame: infeas13::run(until). `until` is absolute elapsed seconds.
// For isolated mobile positions: price conflicting uses of a slot by chains.
namespace infeas13 {
constexpr int K=120;
constexpr double inf=1e12;
struct Mask {
    uint64_t a=0,b=0;
    void set(int x){(x<64?a:b)|=1ULL<<(x&63);}
    bool covers(Mask x)const{return !(x.a&~a)&&!(x.b&~b);}
};
struct Beam {
    Mask used;
    uint64_t hash;
    double score;
    unsigned char first[K];
};
struct Option {
    double score;
    uint64_t hash;
    int parent,c;
    bool operator<(const Option &q)const{return score<q.score;}
};
struct Solver {
    int m,h,task[K+1],slot[K+1],head[K],next[K+1],prev[K+1];
    Mask need[K+1];
    uint64_t tag[K+1];
    double w[K+1][K+2],f[K+1][K+2],g[K+1][K+2],p[K+2],save[K+2];
    double end;
    bool build(int pass,bool rev){
        auto &a=best.a;
        int at[N],id[N]{},dp[N]{},take[N]{};
        ll o[N]{},q[N]{};
        // Pick non-touching slots. Do NOT shrink them against predecessors
        // until we know which jobs are frozen.
        for(int i=1;i<=n;++i){
            int x=a[i];at[x]=i;
            o[i]=o[i-1]+len[x];q[i]=q[i-1]+price[x];
            dp[i]=dp[i-1];
            if(hi[x]-i<2&&i-lo[x]<2)continue;
            int v=dp[max(0,i-2)]+(pass<2?1:512+rnd(2048));
            if(v>dp[i])dp[i]=v,take[i]=1;
        }
        m=h=0;
        for(int i=n;i>0;){
            if(!take[i]){--i;continue;}
            if(m==K)return false;
            slot[++m]=i;i-=2;
        }
        if(m<2)return false;
        if(!rev)reverse(slot+1,slot+m+1);
        for(int i=1;i<=m;++i){
            id[task[i]=a[slot[i]]]=i;
            next[i]=prev[i]=0;need[i]={};
            uint64_t x=i*0x9e3779b97f4a7c15ULL;
            x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
            x=(x^(x>>27))*0x94d049bb133111ebULL;
            tag[i]=x^(x>>31);
        }
        int l[K+1],r[K+1];
        for(int i=1;i<=m;++i){
            int x=task[i];l[i]=lo[x];r[i]=hi[x];
            for(int y:pred[x])if(!id[y])l[i]=max(l[i],at[y]+1);
            for(int y:succ[x])if(!id[y])r[i]=min(r[i],at[y]-1);
            for(int y:(rev?succ[x]:pred[x]))if(int z=id[y]){
                need[i].set(z);
                if(!prev[i]&&!next[z])prev[i]=z,next[z]=i;
            }
            if(!prev[i])head[h++]=i;
        }
        // Propagate earliest/latest ranks across all mobile arcs.
        int left[K+1],right[K+1];
        for(int i=1;i<=m;++i){
            auto ok=[&](int j){return slot[j]>=l[i]&&slot[j]<=r[i];};
            left[i]=right[i]=i;
            while(left[i]>1&&ok(left[i]-1))--left[i];
            while(right[i]<m&&ok(right[i]+1))++right[i];
            for(int y:(rev?succ[task[i]]:pred[task[i]]))if(id[y])
                left[i]=max(left[i],left[id[y]]+1);
        }
        for(int i=m;i>0;--i)for(int y:(rev?pred[task[i]]:succ[task[i]]))if(id[y])
            right[i]=min(right[i],right[id[y]]-1);
        for(int j=1;j<=m;++j){
            int t=slot[j],y=task[j];
            auto ports=[&](int x){
                Edge e=edge[a[t-1]][x],b=edge[x][a[t+1]];
                return (e.gain+b.gain)/double(max(1,best.quality))-2e-6*(e.risk+b.risk);
            };
            for(int i=1;i<=m;++i){
                if(j<left[i]||j>right[i]){w[i][j]=inf;continue;}
                int x=task[i];
                ll cost=(price[x]-price[y])*(2*o[t-1]+len[y])
                       +(len[x]-len[y])*(2*(q[n]-q[t])+price[y]);
                w[i][j]=ports(y)-ports(x)+cost*(.5/budget);
            }
        }
        return h>1;
    }
    double relax(int count){
        fill_n(p,m+1,0.);
        double top=-inf;
        for(int it=0;it<=count;++it){
            if(it==count)copy_n(save,m+1,p);
            for(int x=m;x>0;--x){
                g[x][m+1]=inf;
                for(int j=m;j>0;--j)
                    g[x][j]=min(g[x][j+1],w[x][j]+p[j]+g[next[x]][j+1]);
            }
            double v=-accumulate(p+1,p+m+1,0.);
            for(int c=0;c<h;++c)v+=g[head[c]][1];
            if(v>top){top=v;copy_n(p,m+1,save);}
            if(top>=-1e-14||it==count||elapsed()>=end)break;
            for(int x=1;x<=m;++x){
                f[x][0]=inf;
                for(int j=1;j<=m;++j)
                    f[x][j]=min(f[x][j-1],w[x][j]+p[j]+f[prev[x]][j-1]);
            }
            for(int j=1;j<=m;++j){
                double one=-inf,two=-inf;
                for(int c=0;c<h;++c){
                    int y=0;
                    double use=inf,skip=inf;
                    for(int x=head[c];x;x=next[x]){
                        skip=min(skip,f[y][j-1]+g[x][j+1]);
                        use=min(use,f[y][j-1]+w[x][j]+p[j]+g[next[x]][j+1]);
                        y=x;
                    }
                    double z=min(skip,f[y][j-1])-use;
                    if(z>one)two=one,one=z;else if(z>two)two=z;
                }
                if(one<inf*.5&&two>-inf*.5)p[j]+=.22*(one+two);
            }
        }
        return top;
    }
    bool decode(int width,int rounds){
        double top=relax(rounds);
        if(top>=-1e-14||elapsed()>=end)return false;
        width=min(width,105000/h);
        int size=1;
        while(size<width*h*2)size*=2;
        vector<int> stamp(size),index(size),back((m+1)*width);
        vector<Beam> src(width),dst(width);
        vector<Option> options;options.reserve(width*h);
        int num=1;
        copy_n(head,h,src[0].first);
        src[0].score=top;
        for(int j=1;j<=m;++j){
            if(elapsed()>=end)return false;
            options.clear();
            double skip[K+1]{},use[K+1]{};
            for(int x=1;x<=m;++x){
                skip[x]=g[x][j+1]-g[x][j];
                use[x]=w[x][j]+p[j]+g[next[x]][j+1]-g[x][j];
            }
            for(int i=0;i<num;++i){
                auto &b=src[i];
                double base=b.score;int must=-1;
                for(int c=0;c<h;++c){
                    double v=skip[b.first[c]];
                    if(v<inf*.5)base+=v;
                    else if(must<0)must=c;
                    else{must=-2;break;}
                }
                if(must==-2)continue;
                for(int c=must<0?0:must;c<(must<0?h:must+1);++c){
                    int x=b.first[c];
                    if(!x||!b.used.covers(need[x]))continue;
                    double z=base+use[x]-(must<0?skip[x]:0.);
                    if(z>=-1.e-14)continue;
                    uint64_t hash=b.hash^tag[x];
                    int k=int(hash)&(size-1);
                    while(stamp[k]==j&&options[index[k]].hash!=hash)k=(k+1)&(size-1);
                    if(stamp[k]!=j){
                        stamp[k]=j;index[k]=int(options.size());options.push_back({z,hash,i,c});
                    }else if(z<options[index[k]].score)options[index[k]]={z,hash,i,c};
                }
            }
            if(options.empty())return false;
            num=min(width,int(options.size()));
            if(num<int(options.size()))nth_element(options.begin(),options.begin()+num,options.end());
            for(int i=0;i<num;++i){
                auto [z,hash,parent,c]=options[i];
                auto &b=dst[i];b=src[parent];
                int x=b.first[c];
                b.first[c]=next[x];b.used.set(x);b.score=z;b.hash=hash;
                back[j*width+i]=(parent<<8)|x;
            }
            src.swap(dst);
        }
        Route t=best;
        for(int j=m,i=0;j;--j){
            int a=back[j*width+i];i=a>>8;
            t.a[slot[j]]=task[a&255];
        }
        t.measure();
        if(t.cost<=budget&&t.value()>bestValue&&rescue13::valid(t)){
            record(t);return true;
        }
        return false;
    }
} solver;
// Cheap conservative gate: very few non-fixed positions, with real reach.
inline bool eligible(){
    int k=0,distant=0,dep=0;
    for(int x=1;x<=n;++x)if(lo[x]<hi[x]){
        ++k;distant+=hi[x]-lo[x]>=max(10,n/8);
        for(int y:succ[x])dep+=lo[y]<hi[y];
    }
    return k>=4&&k*2<=n&&k<=160&&distant>=2&&dep;
}
inline void run(double until){
    if(best.cost>budget||!eligible())return;
    auto &s=solver;s.end=until;
    for(int i=0;i<6&&elapsed()<until;++i){
        if(!s.build(i,i&1))continue;
        s.decode(i<2?1450:2600,i<2?45:65);
    }
}
}
