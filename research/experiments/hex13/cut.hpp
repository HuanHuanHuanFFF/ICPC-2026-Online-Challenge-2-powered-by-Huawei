// For a boundary j, its k-th prefix is a vertex, NOT a hash of a set.
// It stays alive until swap j. Every write of a job is an edge from a
// prefix vertex to the next; a cut is a path. This avoids cost shifts.
namespace hx {
constexpr double eps = 1e-12;
struct Mark {
    int i;                 // leftmost slot
    int dir = 0, want = 0; // 0: single swap; 1:121; 2:212
};
using Word = vector<Mark>;
struct Request {int a,b,c;};
struct History {
    Word word;
    vector<Request> ask,probe;
    Route end;
    int total = 0, marks = 0;
    void clear(){word.clear();ask.clear();probe.clear();total=marks=0;}
    void add(int i){word.push_back({i});++total;}
    void add(int i,int dir,int want){
        word.push_back({i,dir,want});total+=3;++marks;
    }
};
inline double phi(const Route &r,int tangent) {
    return (r.quality-qsum)/double(max(1,tangent))-2e-6*r.risk-(r.cost-fixedCost)/double(budget);
}
inline double pts(const Route &r){
    return 100*exp(r.value())/max(1,qsum+100000*(n-1));
}
inline int diff(const Route &a,const Route &b){
    int nt[N],d=0;
    for(int i=0;i<=n;++i)nt[a.a[i]]=a.a[i+1];
    for(int i=0;i<=n;++i)d+=nt[b.a[i]]!=b.a[i+1];
    return d;
}
inline int direct(const Mark&m,int mode){
    return mode==1?1:mode==2?2:mode==3?m.want:m.dir;
}
template<class F> inline void braid(int i,int dir,F f) {
    int d=dir-1;
    f(i+d);f(i+1-d);f(i+d);
}
// Compress ANY subset of event-disjoint convex triples. Each block's
// touches of any column are consecutive on that column and contain, or
// straddle, its middle time. Therefore sorting blocks by middle times
// preserves every noncommuting order outside the blocks.
void pack(const Word &in,History &out){
    out.clear();
    const int m=int(in.size());
    vector<array<int,2>> prev(m);
    vector<int> tag(m,0);
    int last[N];fill_n(last,n+1,-1);
    for(int t=0;t<m;++t){
        int i=in[t].i;
        assert(!in[t].dir);
        int a=last[i],b=last[i+1];
        int u=min(a,b),v=max(a,b);
        if(u>=0 && u!=v && !tag[u] && !tag[v] && in[u].i==i && prev[v][a>b]==u){
            tag[u]=tag[t]=-1;
            tag[v]=a<b?1:2;
        }
        prev[t]={a,b};
        last[i]=last[i+1]=t;
    }
    for(int t=0;t<m;++t){
        int d=tag[t];
        if(!d)out.add(in[t].i);
        if(d>0)out.add(in[t].i-(d==1),d,d);
    }
}
struct Vtx {int in,out;int length;};
struct Cell {
    int u,v,x,prev,next,via;
    double dp;
    bool tail;
};
struct Graph {
    vector<Vtx> v;
    vector<Cell> e;
    vector<int> layer[N];
    int cut[N],a[N],sink;
    long long links=0;
    int vertex(int length){
        int h=(int)v.size();v.push_back({-1,-1,length});return h;
    }
    void edgeAt(int i,int u,int x,int z){
        assert(v[z].length==v[u].length+len[x]);
        if(i<lo[x] || i>hi[x])return;
        int h=(int)e.size();
        e.push_back({u,z,x,v[z].in,v[u].out,-1,-INF,false});
        v[z].in=v[u].out=h;layer[i].push_back(h);
    }
    void begin(const Route &r){
        v.clear();e.clear();
        for(int i=0;i<=n;++i)layer[i].clear();
        cut[0]=vertex(0);a[0]=0;
        for(int i=1;i<=n;++i){
            int x=a[i]=r.a[i];
            cut[i]=vertex(v[cut[i-1]].length+len[x]);
            edgeAt(i,cut[i-1],x,cut[i]);
        }
        sink=cut[n];
    }
    inline void step(int i){
        int p=cut[i-1],r=cut[i+1],x=a[i],y=a[i+1];
        int h=cut[i]=vertex(v[p].length+len[y]);
        edgeAt(i,p,y,h);edgeAt(i+1,h,x,r);
        a[i]=y;a[i+1]=x;
    }
    // A three-swap block has just one interior prefix absent from 121.
    // Keep that prefix in addition to the ordinary 121 cells. A path
    // cannot use both Py and Pxz, so it chooses a valid orientation.
    void both(int i){
        int x=a[i],y=a[i+1],z=a[i+2];
        int px=cut[i],r=cut[i+2];
        step(i);step(i+1);step(i);
        int pz=cut[i],h=vertex(v[px].length+len[z]);
        edgeAt(i+1,px,z,h);edgeAt(i+1,pz,x,h);edgeAt(i+2,h,y,r);
    }
    void build(const Route &r,const Word &word,int mode){
        begin(r);
        for(auto m:word){
            if(!m.dir)step(m.i);
            else if(mode==4)both(m.i);
            else braid(m.i,direct(m,mode),[&](int i){step(i);});
        }
    }
    Route solve(int tangent){
        const double iq=1./max(1,tangent),ib=1./budget;
        links=0;
        for(int i=1;i<=n;++i){
            for(int k:layer[i]){
                Cell &b=e[k];
                double top=i==1?0:-INF;
                int par=-1,x=b.x;
                for(int j=v[b.u].in;j>=0;j=e[j].prev){
                    const Cell &c=e[j];Edge w=edge[c.x][x];
                    double z=c.dp+w.gain*iq-w.risk*2e-6;
                    if(z>top)top=z,par=j;
                    ++links;
                }
                b.dp=top-ib*(v[b.u].length*price[x]);b.via=par;
            }
        }
        int last=-1;double top=-INF;
        for(int j=v[sink].in;j>=0;j=e[j].prev)if(e[j].dp>top)top=e[j].dp,last=j;
        assert(last>=0);
        Route r;
        for(int i=n;i>=1;--i){
            assert(last>=0);
            r.a[i]=e[last].x;last=e[last].via;
        }
        r.measure();
        assert(abs(top-phi(r,tangent))<1.e-10);
        assert(rescue13::valid(r));
        return r;
    }
    // 1 and 2: separately feasible left/right contacts; 4: jointly.
    vector<int> compatible(const vector<Request> &ask){
        vector<int> ans(ask.size());
        vector<int> bucket[N];
        for(int t=0;t<int(ask.size());++t)bucket[ask[t].b].push_back(t);
        for(int i=n;i>0;--i)for(int k:layer[i]){
            auto &b=e[k];b.tail=b.v==sink;
            for(int j=v[b.v].out;j>=0&&!b.tail;j=e[j].next)b.tail=e[j].tail;
            if(!b.tail||b.dp<-INF/2)continue;
            for(int t:bucket[b.x]){
                bool left=false,right=false;
                for(int j=v[b.u].in;j>=0&&!left;j=e[j].prev)
                    left=e[j].x==ask[t].a&&e[j].dp>-INF/2;
                for(int j=v[b.v].out;j>=0&&!right;j=e[j].next)
                    right=e[j].x==ask[t].c&&e[j].tail;
                ans[t]|=left+2*right+4*(left&&right);
            }
        }
        return ans;
    }
} graph;
// Replay all single-swap prefixes, and BOTH directions of each block.
// The block exit is identical, so this covers exponentially many words.
struct Replay {
    Route r,top;
    int bad;
    inline int fail(int i){return i<lo[r.a[i]]||i>hi[r.a[i]];}
    void step(int i){
        int x=r.a[i],y=r.a[i+1];
        bad-=fail(i)+fail(i+1);
        auto add=[&](int a,int b,int sign){
            r.quality+=sign*edge[a][b].gain;r.risk+=sign*edge[a][b].risk;
        };
        add(r.a[i-1],x,-1);add(x,y,-1);add(y,r.a[i+2],-1);
        add(r.a[i-1],y,1);add(y,x,1);add(x,r.a[i+2],1);
        r.cost+=len[y]*price[x]-len[x]*price[y];
        swap(r.a[i],r.a[i+1]);
        bad+=fail(i)+fail(i+1);
        if(!bad&&r.cost<=budget&&r.value()>top.value()+eps)top=r;
    }
    Route run(const Route &root,const Word &w){
        top=r=root;bad=0;
        for(auto m:w)if(!m.dir)step(m.i);else{
            Route saved=r;int b=bad;
            braid(m.i,1,[&](int i){step(i);});
            r=saved;bad=b;
            braid(m.i,2,[&](int i){step(i);});
        }
        Route q=r;q.measure();
        assert(q.cost==r.cost&&q.quality==r.quality&&q.risk==r.risk);
        assert(rescue13::valid(top));
        return top;
    }
};
} // namespace hx
