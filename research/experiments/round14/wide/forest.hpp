namespace Forest {
constexpr int Limit=36,Branches=6;
struct Step {
    int a,b;
    float cost;
};
struct State {
    int size,L,R,next[Limit],split;
    float paid;
};
struct Candidate {
    State state;
    float key;
    auto operator<(const Candidate &b) const {return key<b.key;}
};
const Route *source;
float threshold,fee;
int bestOrder[N],bestN;
int tail[N],head[N],from[N],prev[N],nextId[N];
float old[N];
unsigned hits,probes,traces,covers,passed,splits,wins,depth[Limit];
float jitter;
template<bool rev>
inline int target(int h) {
    return rev?source->pos[h]:h?source->pos[h]-1:n;
}
inline float edge(int a,int b) {return loss[tail[a]][head[b]];}
struct Entry {int j;float value;};
struct ArcSet {
    int length;
    Entry to[Branches+3];
    void offer(int j,float score) {
        if(length==Branches && score<=to[length-1].value) return;
        int p=min(length,Branches-1);
        while(p && to[p-1].value<score) to[p]=to[p-1],--p;
        to[p]={j,score};
        length+=length<Branches;
    }
};
ArcSet lists[2][N];
int built[2][N],stamp;
int forbid[N];
int root,mn,mx,span,beam;
template<bool rev>
ArcSet& makeList(int x) {
    ArcSet &a=lists[rev][x];
    if(built[rev][x]==stamp) return a;
    built[rev][x]=stamp;
    a.length=0;
    List &p=rev?backTo[head[x]]:go[tail[x]];
    auto relax=[&](int j) {
        int i=rev?j:x,k=rev?x:j;
        if(x==j || j<0 || j>n || j<mn || j>mx || tail[i]==head[k]) return;
        a.offer(j,old[j]-edge(i,k)-fee*abs(i-k));
    };
    for(int r=0;r<p.size;r++) {
        int j=target<rev>(p.to[r]);
        if(abs(j-x)>5) relax(j);
    }
    for(int z=-5;z<=5;z++) relax(x+z);
    return a;
}
int id[Limit],sorted[Limit],op[Limit],indexMap[N],mark[N];
int leftB[Limit],rightB[Limit];
int endpoint[Limit+1],k1,cycleCount;
int sequence[N];
float solveClosure(const State& s,float reward,int c) {
    // 将 k 个切口按原位置排序。从起点逐段追后继，跳空表示尚有独立子环。
    ++traces;
    const Route& t=*source;
    int k=s.size;
    for(int i=0;i<k;i++) sorted[i]=id[i];
    sort(sorted,sorted+k);
    for(int i=0;i<k;i++) indexMap[sorted[i]]=i;
    for(int j=0;j<k;j++) {
        int dest=s.next[j]>=0?id[s.next[j]]:s.L;
        op[indexMap[id[j]]]=indexMap[dest]+1;
    }
    int count=0;
    for(int a=0;a<k;a=op[a]) endpoint[count++]=a;
    if(count!=k) return -1e10f;
    ++covers;
    int a=sorted[0];
    ll dc=0;
    for(int j=1;j<k;j++) {
        int i=endpoint[j];
        int l=sorted[i-1],r=sorted[i];
        dc+=ll(t.u[a]-t.u[l])*(t.v[r]-t.v[l]);
        // 包含多个重排片段时，a 的前缀需要另计。
        int du=0;
        (void)du;
    }
    dc=0;
    int acc=t.u[a];
    for(int j=1;j<k;j++) {
        int i=endpoint[j],l=sorted[i-1],r=sorted[i];
        dc+=ll(acc-t.u[l])*(t.v[r]-t.v[l]);
        acc+=t.u[r]-t.u[l];
    }
    float gain=reward-float(dc*price);
    if(gain<=threshold) return gain;
    int z=a;
    for(int j=1;j<k;j++) {
        int i=endpoint[j];
        for(int u=sorted[i-1]+1;u<=sorted[i];u++) {
            int v=t.a[u];
            if(++z<L[v] || z>H[v]) return gain-.75f;
            sequence[z]=v;
            for(int w:out[v]) if(mark[w]==int(traces)) return gain-.75f;
            mark[v]=traces;
        }
    }
    passed++;
    threshold=gain;
    bestN=z;
    bestOrder[0]=a;
    for(int i=a+1;i<=z;i++) bestOrder[i]=sequence[i];
    if(c) ++splits;
    ++depth[k];
    return gain;
}
bool explore(int h,int count) {
    ++hits;
    ++stamp;
    source=&cur;
    span=18+pick(67);
    if(!wide) span=min(span,42);
    mn=max(0,h-span);mx=min(n,h+span);
    root=h; bestN=0;
    fee=(.11f+.31f*uniform01())/span;
    jitter=.037f+uniform01()*.089f;
    for(int j=mn;j<=mx;j++) {
        tail[j]=cur.a[j];head[j]=cur.a[j+1];old[j]=edge(j,j);
    }
    threshold=heat*logf(uniform01());
    // 每个状态仅确定一个有向的交错链。可从任一端续接，也可闭合成环并重新取根。
    struct Item {State s;int cuts[Limit];};
    static Item q[192];
    int sz=1;
    q[0].s={1,h,h,{},0,old[h]}; q[0].s.next[0]=-1;
    q[0].cuts[0]=h;
    struct Choice {int parent,j;bool rev;float key,paid;bool split;};
    struct Pool {
        Choice data[256];
        int size=0;
        void push(Choice x) {
            if(size<256) data[size++]=x;
        }
        int best() {
            int i=0;for(int j=1;j<size;j++) if(data[j].key>data[i].key) i=j;
            return i;
        }
    } pool;
    int current=0;
    for(int it=0;it<count;it++) {
        Item &u=q[current];
        State &s=u.s;
        int k=s.size;
        int first=0,lo=h,hi=h;
        for(int i=0;i<k;i++) {
            id[i]=u.cuts[i]; forbid[id[i]]=int(probes+1);
            lo=min(lo,id[i]);hi=max(hi,id[i]);
            first+=i>0 && id[i]==s.L;
        }
        ++probes;
        float reward=s.paid-edge(s.R,s.L);
        bool close=k>1 && s.L!=s.R && reward>threshold-.6f;
        if(close) solveClosure(s,reward,s.split);
        if(bestN && threshold>0) break;
        if(k<Limit-1) {
            Choice best[4];
            int size=0;
            auto offer=[&](Choice c) {
                if(size==4 && c.key<=best[3].key) return;
                int p=min(size,3);
                while(p && best[p-1].key<c.key) best[p]=best[p-1],--p;
                best[p]=c;size+=size<4;
            };
            for(int rev=0;rev<2;rev++) {
                ArcSet& r=rev?makeList<true>(s.L):makeList<false>(s.R);
                for(int i=0;i<r.length;i++) {
                    int y=r.to[i].j;
                    if(forbid[y]==int(probes)) continue;
                    int a=rev?y:s.R,b=rev?s.L:y;
                    float paid=s.paid+old[y]-edge(a,b);
                    float spread=max(hi,y)-min(lo,y);
                    float key=paid-fee*(spread+.71f*abs(a-b))-.017f*k+jitter*gumbel();
                    if(key>-.76f) offer({current,y,bool(rev),key,paid,false});
                }
            }
            if(close && s.split<2 && k+2<Limit) {
                for(int j=0;j<7;j++) {
                    int y=clamp(pick(hi-lo+11)+lo-5,mn,mx);
                    if(forbid[y]==int(probes)) continue;
                    float paid=reward+old[y];
                    float key=paid-fee*(hi-lo)-.014f*k+jitter*gumbel();
                    if(key>-.77f) offer({current,y,false,key,paid,true});
                }
            }
            for(int j=0;j<size;j++) pool.push(best[j]);
        }
        if(!pool.size || sz>=191) break;
        int p=pool.best();
        Choice c=pool.data[p];
        pool.data[p]=pool.data[--pool.size];
        current=sz++;
        Item &child=q[current];
        child=q[c.parent];
        State &v=child.s;
        int x=c.j,t=v.size++,l=0,r=0;
        for(int i=0;i<t;i++) {
            if(child.cuts[i]==v.L) l=i;
            if(child.cuts[i]==v.R) r=i;
        }
        child.cuts[t]=x;
        v.next[t]=-1;
        if(c.split) v.next[r]=l,v.L=v.R=x,v.split++;
        else if(c.rev) v.next[t]=l,v.L=x;
        else v.next[r]=t,v.R=x;
        v.paid=c.paid;
    }
    if(!bestN) return false;
    ++wins;
    for(int i=bestOrder[0]+1;i<=bestN;i++) cur.a[i]=bestOrder[i];
    cur.count();keep(cur);
#ifdef CHECK
    if(!legal(cur)) abort();
#endif
    return true;
}
}
