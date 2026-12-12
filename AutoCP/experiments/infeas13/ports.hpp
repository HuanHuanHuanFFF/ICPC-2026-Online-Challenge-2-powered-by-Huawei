// Dual of the slot packing constraints. Each chain can temporarily occupy the
// same slot as other chains. A min-marginal sweep adjusts all slot prices.
// The chain suffix potentials score a final beam over the true availability.
namespace ports13 {
using namespace coupled13;
constexpr int H=124;
constexpr double huge=1.e15;
struct Mask{
    uint64_t a=0,b=0;
    bool ready(Mask need)const{return !(~a&need.a)&&!(~b&need.b);}
    void set(int x){(x<64?a:b)|=1ULL<<(x&63);}
};
struct Beam{
    Mask used;
    double val;
    uint64_t hash;
    unsigned char first[H+2];
};
struct Choice {
    double val;
    uint64_t hash;
    int p,c;
    bool operator<(const Choice &o)const{return val<o.val;}
};
struct Model:Solver {
    int head[K],firstCount=0,nxt[K],pre[K];
    double g[K][K],f[K][K],charge[K],res[K][K],bias=0;
    Mask need[K];
    uint64_t mix[K];
    int layers=0;
    void setup(){
        fill_n(nxt,m+1,0);fill_n(pre,m+1,0);
        fill_n(need,m+1,Mask{});fill_n(charge,m+2,0.);
        firstCount=0;
        for(auto [x,y]:links){
            need[y].set(x);
            if(!pre[y]&&!nxt[x])nxt[x]=y,pre[y]=x;
        }
        for(int x=1;x<=m;++x){
            if(!pre[x])head[firstCount++]=x;
            uint64_t t=x*0x9e3779b97f4a7c15ULL;
            t=(t^(t>>30))*0xbf58476d1ce4e5b9ULL;t=(t^(t>>27))*0x94d049bb133111ebULL;
            mix[x]=t^(t>>31);
            for(int j=1;j<=m;++j)
                if(j<l[x]||j>r[x])w[x][j]=huge;
        }
        fill_n(g[0],m+2,0.);fill_n(f[0],m+2,0.);
    }
    double dual(int rounds){
        double bound=-huge,save[K]{};
        for(int q=0;q<=rounds+1;++q){
            if(q==rounds+1)copy_n(save,m+1,charge);
            for(int x=m;x;--x){
                g[x][m+1]=huge;
                for(int j=m;j;--j)
                    g[x][j]=min(g[x][j+1],w[x][j]+charge[j]+g[nxt[x]][j+1]);
            }
            double v=0;
            for(int c=0;c<firstCount;++c)v+=g[head[c]][1];
            v-=accumulate(charge+1,charge+m+1,0.);
            if(v>bound){bound=v;copy_n(charge,m+1,save);}
            if(q==rounds+1||bound>-1e-14||elapsed()>=until)break;
            if(q==rounds)continue;
            for(int x=1;x<=m;++x){
                f[x][0]=huge;
                for(int j=1;j<=m;++j)
                    f[x][j]=min(f[x][j-1],w[x][j]+charge[j]+f[pre[x]][j-1]);
            }
            for(int j=1;j<=m;++j){
                double one=-huge,two=-huge;
                for(int c=0;c<firstCount;++c){
                    double use=huge,skip=huge;
                    int y=0;
                    for(int x=head[c];x;x=nxt[x]){
                        skip=min(skip,f[y][j-1]+g[x][j+1]);
                        use=min(use,f[y][j-1]+w[x][j]+charge[j]+g[nxt[x]][j+1]);
                        y=x;
                    }
                    skip=min(skip,f[y][j-1]);
                    double z=skip-use;
                    if(z>one)two=one,one=z;else if(z>two)two=z;
                }
                if(one<1.e9&&two>-1.e9)charge[j]+=.22*(one+two);
            }
        }
        return bound;
    }
    void solve(int width,int rounds){
        setup();double bound=dual(rounds);
        st.val=bound;
        if(bound>=-1.e-14||elapsed()>=until)return;
        int table=1;
        while(table<firstCount*width*2)table*=2;
        vector<int> used(table),id(table);
        vector<Beam> src(width),dst(width);
        vector<int> back((m+1)*width);
        vector<Choice> queue;queue.reserve(width*firstCount);
        int num=1;
        copy_n(head,firstCount,src[0].first);
        src[0].val=bound;
        src[0].used={};src[0].hash=0;
        for(int j=1;j<=m;++j){
            queue.clear();++layers;
            if(elapsed()>=until)return;
            double skip[K]{},take[K]{};
            for(int x=1;x<=m;++x){
                skip[x]=g[x][j+1]-g[x][j];
                take[x]=w[x][j]+charge[j]+g[nxt[x]][j+1]-g[x][j];
            }
            for(int i=0;i<num;++i){
                auto &b=src[i];
                int must=-1;
                double base=b.val;
                for(int c=0;c<firstCount;++c){
                    double cost=skip[b.first[c]];
                    if(cost<1.e9)base+=cost;
                    else if(must==-1)must=c;
                    else{must=-2;break;}
                }
                if(must==-2)continue;
                for(int c=must<0?0:must;c<(must<0?firstCount:must+1);++c){
                    int x=b.first[c];
                    if(!x||!b.used.ready(need[x]))continue;
                    double z=base+take[x]-(must<0?skip[x]:0.);
                    if(z>=-1.e-14)continue;
                    uint64_t h=b.hash^mix[x];
                    int k=int(h)&(table-1);
                    while(used[k]==j&&queue[id[k]].hash!=h)k=(k+1)&(table-1);
                    if(used[k]!=j){
                        used[k]=j;id[k]=int(queue.size());queue.push_back({z,h,i,c});
                    }else if(z<queue[id[k]].val)queue[id[k]]={z,h,i,c};
                }
            }
            st.nodes+=int(queue.size());
            if(queue.empty())return;
            num=min(width,int(queue.size()));
            if(num<int(queue.size()))nth_element(queue.begin(),queue.begin()+num,queue.end());
            for(int i=0;i<num;++i){
                auto [z,h,p,c]=queue[i];
                auto &b=dst[i];b=src[p];
                int x=b.first[c];
                b.first[c]=nxt[x];b.used.set(x);b.val=z;b.hash=h;
                back[j*width+i]=(p<<8)|x;
            }
            src.swap(dst);
        }
        ++st.feasible;
        Route t=s.src;
        for(int j=m,i=0;j>=1;--j){
            int q=back[j*width+i],x=q&255;i=q>>8;
            copy_n(s.src.a.begin()+s.slots[x-1].at,s.d,t.a.begin()+s.slots[j-1].at);
        }
        t.measure();
        if(t.cost<=budget && t.value()>bestValue && rescue13::valid(t))record(t),++st.wins;
    }
};
Model solver;
inline Stats run(double until,int width=1024,int rounds=30,int count=1){
    auto &g=solver;
    g.until=until;g.st={};
    g.s.lpre[0]=g.s.ppre[0]=0;
    for(int i=0;i<count&&elapsed()<until;++i) {
        ++g.st.rounds;
        if(g.select(i)&&g.m<=H)g.solve(width,rounds);
    }
    return g.st;
}
}
