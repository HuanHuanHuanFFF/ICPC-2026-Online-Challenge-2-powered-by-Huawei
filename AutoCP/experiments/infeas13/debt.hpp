// Prefix debt corridor, exhaustive k=1/2 probe. Include below CF2291A-Relay-Search-Astra-V9.cpp.
namespace debt13 {
using U=uint64_t;
constexpr int M=1<<18, H=2*M, P=1<<24;
struct Unit {
    int start,end,first,last,sz,l,r;
    ll o,p;
    int need[3]; // latest 3 predecessors
    bitset<N> pred;
} u[N];
int m,amount[N],at[N];
ll pref[N];
inline void init(const Route &s,const int *cuts,int k){
    m=k;
    u[0].r=n+1;
    for(int i=1;i<=m;++i){
        Unit &v=u[i];
        v={}; v.start=cuts[i-1];v.end=cuts[i]-1;
        v.first=s.a[v.start];v.last=s.a[v.end];v.sz=v.end-v.start+1;
        v.l=1;v.r=n+1;
        for(int j=v.start;j<=v.end;++j){
            int x=s.a[j];
            at[x]=i;
            v.o+=len[x];v.p+=price[x];
            v.l=max(v.l,lo[x]-(j-v.start));
            v.r=min(v.r,hi[x]-(j-v.start));
            for(int y:pred[x]) if(at[y]<i)v.pred.set(at[y]);
        }
        for(int j=i-1,q=0;j>0&&q<3;--j)if(v.pred[j])v.need[q++]=j;
        amount[i]=v.end;
        pref[i]=pref[i-1]+v.o;
    }
}
struct Node {
    U key;
    double score;
    int parent;
};
Node layer[2][M];
unsigned trace[P];
int slots[H], when[H],epoch=0;
struct Stats {
    ll transitions=0,nodes=0;
    int maxLayer=0,within=0,calls=0,steps=0;
    double val=0;
} st;
template<int k>
bool exact(const Route &s,double until=INF){
    ++st.calls;
    int ntrace=0;
    Node *now=layer[0],*out=layer[1];
    now[0]={0,0,-1};
    int size=1;
    double risk=2e-6*max(1,s.quality),cost=double(max(1,s.quality))/budget;
    for(int x=1;x<=m;++x){
        ++st.steps;
        ++epoch;
        int num=0;
        if(elapsed()>=until)return false;
        int list[N],cnt=0;
        for(int y=x+1;y<=m;++y)if(u[y].need[k]<x)list[cnt++]=y;
        for(int j=0;j<size;++j){
            if((j&8191)==8191 && elapsed()>=until)return false;
            U key=now[j].key;
            int last=key&511,a=(key>>9)&511,b=(key>>18)&511;
            int c=k==1?0:(key>>27)&511,d=k==1?0:(key>>36)&511;
            int time=1+amount[x-1]-u[a].sz-u[c].sz+u[b].sz+u[d].sz;
            double fee=cost*(pref[x-1]-u[a].o-u[c].o+u[b].o+u[d].o);
            const Edge *row=edge[u[last].last];
            auto put=[&](int y,int A,int B,int C,int D){
                const Unit& f=u[y];
                if(time<f.l||time>f.r||time+f.sz>min(u[A].r,u[C].r))return;
                if(f.pred[a]||f.pred[c])return;
                if(y>x){
                    for(int i=0;i<k&&f.need[i]>=x;++i)
                        if(f.need[i]!=b&&f.need[i]!=d)return;
                }
                Edge e=row[f.first];
                double z=now[j].score+e.gain-risk*e.risk-fee*f.p;
                ++st.transitions;
                U stamp=y|(A<<9)|(B<<18)|(U(C)<<27)|(U(D)<<36);
                unsigned h=(stamp*0x9e3779b97f4a7c15ULL)>>(64-19);
                while(when[h]==epoch){
                    auto &v=out[slots[h]];
                    if(v.key==stamp){
                        if(z>v.score)v.score=z,v.parent=j;
                        return;
                    }
                    h=(h+1)&(H-1);
                }
                if(num==M)return;
                when[h]=epoch;slots[h]=num;
                out[num++]={stamp,z,j};
            };
            if(x!=b){
                put(x,a,b,c,d);
                if(a)put(a,x,b,c,d);
                if(c)put(c,x,b,a,d);
                if(k==1?a:c)continue;
            } else {
                if(a)put(a,c,d,0,0);
                if(c)put(c,a,d,0,0);
            }
            int B=x==b?d:b,A=x==b?a:x,C=x==b?c:a;
            for(int i=0;i<cnt;++i){
                int y=list[i];
                if(y!=B)put(y,A,(!B||y<B)?y:B,C,(!B||y<B)?B:y);
            }
        }
        st.maxLayer=max(st.maxLayer,num);
        st.nodes+=num;
        if(num==0||num>=M||ntrace+num>=P)return false;
        for(int j=0;j<num;++j)trace[ntrace+j]=(out[j].parent<<9)|(out[j].key&511);
        ntrace+=num;
        swap(out,now);size=num;
        at[x]=ntrace-num;
    }
    ++st.within;
    int argmax=int(max_element(now,now+size,[](const Node &a,const Node& b){return a.score<b.score;})-now);
    st.val=now[argmax].score;
    Route outRoute;
    int p=n;
    for(int i=m;i>=1;--i){
        unsigned t=trace[at[i]+argmax];
        argmax=t>>9;
        auto &f=u[t&511];
        for(int l=f.end;l>=f.start;--l)outRoute.a[p--]=s.a[l];
    }
    outRoute.measure();
#ifdef DEBT_VERIFY
    if(!rescue13::valid(outRoute))abort();
#endif
    record(outRoute);
    return true;
}
bool run(int k,double until=INF){
    int cuts[N];iota(cuts,cuts+n+1,1);
    init(best,cuts,n);
    return k==1?exact<1>(best,until):exact<2>(best,until);
}
}
