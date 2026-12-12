// Two-sided position dual, include after V9. All arrays 1-based.
// Relaxation A: order-preserving embedding of each chain onto the timeline;
// different chains may temporarily use the same slot.
// Relaxation B: a shortest path through the slots, allowing repeated tasks.
// Price each (task,slot) incidence with opposite signs in A and B.
namespace twinprice13 {
constexpr int M=96,S=M+2;
constexpr double huge=1.e12;
struct Mask{
    uint64_t a=0,b=0;
    bool ready(Mask need)const{return !(~a&need.a)&&!(~b&need.b);}
    void set(int x){(x<64?a:b)|=1ULL<<(x&63);}
};
struct Beam{
    Mask used;
    double val;
    uint64_t hash;
    int last;
    unsigned char first[S];
};
struct Choice{
    double val;
    uint64_t hash,code;
    int p,c;
    bool operator<(const Choice &q)const{return val<q.val;}
};
struct Stats {int calls=0,layers=0,wins=0;ll states=0;double lower=0;};
struct Model {
    Stats stats;
    int m,h,slot[S],task[S],head[S],pre[S],nxt[S],l[S],r[S],mark[N],at[N];
    Mask need[S];
    uint64_t mix[S],salt[S];
    ll out[N],pin[N];
    double until,base,constant[S];
    bool join[S];
    // w = slot cost, d = adjacency penalty, p = price of incidence.
    double w[S][S],d[S][S],p[S][S],save[S][S];
    double f[S][S],g[S][S],prefix[S][S],suffix[S][S];
    vector<int> seen,id,back;
    vector<Beam> src,dst;
    vector<Choice> q;
    int epoch=0;
    inline double loss(int a,int b){
        return -.001*edge[a][b].gain+2.e-9*base*edge[a][b].risk;
    }
    // Slots must be increasing. Their complement is frozen.
    void init(){
        auto &a=best.a;
        base=max(1,best.quality);
        fill_n(mark,n+1,0);
        for(int k=1;k<=n;++k){
            int x=a[k];at[x]=k;
            out[k]=out[k-1]+len[x];pin[k]=pin[k-1]+price[x];
        }
        for(int i=1;i<=m;++i){
            mark[task[i]=a[slot[i]]]=i;
            pre[i]=nxt[i]=0;need[i]={};
            join[i]=(i>1&&slot[i-1]+1==slot[i]);
            if(!mix[i]){
                auto scramble=[](uint64_t t){
                    t=(t^(t>>30))*0xbf58476d1ce4e5b9ULL;
                    t=(t^(t>>27))*0x94d049bb133111ebULL;
                    return t^(t>>31);
                };
                mix[i]=scramble(i*0x9e3779b97f4a7c15ULL);
                salt[i]=scramble(mix[i]);
            }
        }
        join[m+1]=false;
        for(int i=1;i<=m;++i){
            int x=task[i],L=lo[x],R=hi[x];
            for(int y:pred[x]){
                int z=mark[y];
                if(z){
                    need[i].set(z);
                    if(!nxt[z]&&!pre[i])pre[i]=z,nxt[z]=i;
                }else L=max(L,at[y]+1);
            }
            for(int y:succ[x])if(!mark[y])R=min(R,at[y]-1);
            l[i]=r[i]=i;
            while(l[i]>1&&slot[l[i]-1]>=L)--l[i];
            while(r[i]<m&&slot[r[i]+1]<=R)++r[i];
            for(int y:pred[x])if(int z=mark[y])l[i]=max(l[i],l[z]+1);
        }
        h=0;
        for(int i=m;i;--i)for(int y:succ[task[i]])if(int z=mark[y])r[i]=min(r[i],r[z]-1);
        for(int i=1;i<=m;++i){
            if(!pre[i])head[h++]=i;
            int x=task[i];
            constant[i]=join[i]?-loss(task[i-1],x):0;
            for(int j=1;j<=m;++j){
                int k=slot[j],y=task[j];
                d[i][j]=(i==j||before[x][y]||(after[x]&before[y]).any())?huge:loss(x,y);
                p[i][j]=0;
                if(l[i]>j||r[i]<j){w[i][j]=huge;continue;}
                ll linear=(price[x]-price[y])*(2*out[k-1]+len[y])
                         +(len[x]-len[y])*(2*(pin[n]-pin[k])+price[y]);
                double z=linear*(.0005*base/budget);
                if(!join[j])z+=loss(a[k-1],x)-loss(a[k-1],y);
                if(!join[j+1])z+=loss(x,a[k+1])-loss(y,a[k+1]);
                w[i][j]=z;
            }
        }
    }
    // Chain DPs (task,slot) and Markov DPs (slot,task).
    double dual(int rounds){
        double bound=-huge;
        for(int it=0;it<=rounds+1;++it){
            if(it==rounds+1)memcpy(p,save,sizeof(p));
            for(int x=m;x;--x){
                g[x][m+1]=huge;
                for(int j=m;j;--j)
                    g[x][j]=min(g[x][j+1],w[x][j]+p[x][j]+g[nxt[x]][j+1]);
            }
            fill_n(suffix[m],m+1,0.);
            for(int j=m;j;--j){
                double a[S];
                for(int y=1;y<=m;++y)
                    a[y]=(l[y]<=j&&j<=r[y])?constant[j]-p[y][j]+suffix[j][y]:huge;
                if(join[j]){
                    for(int x=1;x<=m;++x){
                        double z=huge;
                        for(int y=1;y<=m;++y)z=min(z,a[y]+d[x][y]);
                        suffix[j-1][x]=z;
                    }
                }else fill_n(suffix[j-1],m+1,*min_element(a+1,a+m+1));
            }
            double val=suffix[0][0];
            for(int i=0;i<h;++i)val+=g[head[i]][1];
            if(val>bound){bound=val;memcpy(save,p,sizeof(p));}
            if(bound>=-1e-9 || elapsed()>=until || it==rounds+1)break;
            if(it==rounds)continue;
            for(int x=1;x<=m;++x){
                f[x][0]=huge;
                for(int j=1;j<=m;++j)
                    f[x][j]=min(f[x][j-1],w[x][j]+p[x][j]+f[pre[x]][j-1]);
            }
            for(int j=1;j<=m;++j){
                double low=*min_element(prefix[j-1]+1,prefix[j-1]+m+1);
                for(int x=1;x<=m;++x){
                    if(l[x]>j||r[x]<j){prefix[j][x]=huge;continue;}
                    double z=low;
                    if(join[j]){
                        z=huge;
                        for(int y=1;y<=m;++y)z=min(z,prefix[j-1][y]+d[y][x]);
                    }
                    prefix[j][x]=z+constant[j]-p[x][j];
                }
            }
            for(int x=1;x<=m;++x){
                double low=f[x][m]+g[nxt[x]][m+1];
                if(nxt[x]){
                    int root=x;while(pre[root])root=pre[root];
                    low=g[root][1];
                }
                for(int j=l[x];j<=r[x];++j){
                    double path=prefix[j][x]+suffix[j][x]-suffix[0][0];
                    double chain=f[pre[x]][j-1]+w[x][j]+p[x][j]+g[nxt[x]][j+1]-low;
                    if(max(path,chain)<huge*.5)p[x][j]+=.32*(path-chain);
                }
            }
        }
        return bound;
    }
    void decode(int width,int rounds){
        if(m<2||m>M)return;
        ++stats.calls;init();
        double root=dual(rounds);
        stats.lower=root;
        if(root>=-1.e-9||elapsed()>=until)return;
        int size=1;
        while(size<h*width*2)size*=2;
        seen.resize(size);id.resize(size);
        back.resize((m+1)*width);src.resize(width);dst.resize(width);q.reserve(width*h);
        int num=1;
        copy_n(head,h,src[0].first);
        src[0].val=root;src[0].last=0;src[0].hash=0;src[0].used={};
        for(int j=1;j<=m;++j){
            if(elapsed()>=until)return;
            ++epoch;++stats.layers;q.clear();
            double skip[S]{},take[S]{};
            for(int x=1;x<=m;++x){
                skip[x]=g[x][j+1]-g[x][j];
                // The two cell prices cancel. Their effect is in the potentials.
                take[x]=w[x][j]+g[nxt[x]][j+1]-g[x][j]+constant[j]+suffix[j][x];
            }
            for(int i=0;i<num;++i){
                auto &b=src[i];int must=-1;
                double base=b.val-suffix[j-1][b.last];
                for(int c=0;c<h;++c){
                    double t=skip[b.first[c]];
                    if(t<huge*.5)base+=t;
                    else if(must==-1)must=c;
                    else{must=-2;break;}
                }
                if(must==-2)continue;
                for(int c=must<0?0:must;c<(must<0?h:must+1);++c){
                    int x=b.first[c];
                    if(!x||!b.used.ready(need[x]))continue;
                    double z=base+take[x]-(must<0?skip[x]:0.)+(join[j]?d[b.last][x]:0.);
                    if(z>=-1.e-9)continue;
                    uint64_t hash=b.hash^mix[x],code=join[j+1]?hash+salt[x]:hash;
                    int k=int(code)&(size-1);
                    while(seen[k]==epoch&&q[id[k]].code!=code)k=(k+1)&(size-1);
                    if(seen[k]!=epoch){
                        seen[k]=epoch;id[k]=int(q.size());q.push_back({z,hash,code,i,c});
                    }else if(z<q[id[k]].val)q[id[k]]={z,hash,code,i,c};
                }
            }
            stats.states+=q.size();if(q.empty())return;
            num=min(width,int(q.size()));
            if(num<int(q.size()))nth_element(q.begin(),q.begin()+num,q.end());
            for(int i=0;i<num;++i){
                auto [z,hash,code,parent,c]=q[i];
                auto &b=dst[i];b=src[parent];
                int x=b.first[c];
                b.first[c]=nxt[x];b.used.set(x);b.val=z;b.hash=hash;b.last=x;
                back[j*width+i]=(parent<<8)|x;
            }
            src.swap(dst);
        }
        Route t=best;
        for(int j=m,i=0;j>=1;--j){
            int q=back[j*width+i],x=q&255;i=q>>8;
            t.a[slot[j]]=task[x];
        }
        t.measure();
        if(t.cost<=budget&&t.value()>bestValue&&rescue13::valid(t))record(t),++stats.wins;
    }
    Stats run(double end,int width,int rounds,int span,int count){
        until=end;stats={};
        for(int rep=0;rep<count&&elapsed()<end;++rep){
            m=0;
            int cnt=span>0?min(n,span):min(n,20+rnd(22));
            if(span!=0){
                if(span<0&&rep)cnt=min(n,20+rnd(18));
                int l=1+rnd(n-cnt+1);
                for(int i=l;i<l+cnt;++i)slot[++m]=i;
            }else{
                for(int i=1;i<=n&&m<=M;++i){
                    int x=best.a[i];if(lo[x]<hi[x])slot[++m]=i;
                }
                if(m>M)break;
            }
            decode(width,rounds);
        }
        return stats;
    }
} solver;
}
