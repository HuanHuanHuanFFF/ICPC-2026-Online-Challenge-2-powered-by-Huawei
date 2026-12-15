#pragma once
// CF2291A: bounded-inversion fragment reassembly.
// Input order is legal w.r.t. DAG/windows; [lo,hi) is the subroute to rebuild.
// cut[] splits it into fragments; score i -> j is linearized at the incumbent.
// Bit 0 is the earliest unassembled fragment; the next d bits are a free queue.
namespace assemble {
constexpr int MAXN=505, MAXD=9;
using i64=long long;
struct Frontier {
    struct Frag {
        int at, len, out, price, ctx, low, high;
        unsigned need;
    } b[MAXN];
    struct Trace { double val; int parent; int id; };
    static constexpr int S=MAXN<<MAXD;
    // One predecessor set per possible terminal fragment. At most 2*d+1 terminals.
    Trace *path=nullptr;
    int cap=0;
    unsigned char cnt[S];
    int id[MAXN];
    double join[MAXN+1][MAXN+1];
    int nextOrder[MAXN];
    ~Frontier() { delete[] path; }
    template<class Pre, class Edge>
    bool solve(int *order, int n, const int* cut, int m, int d, const int* out, const int* price,
               const int* l, const int* r, const Pre& pre, Edge edge, double rate) {
        if(m<2) return false;
        d=std::min(d,m-1);
        const int width=2*d+2, states=(m<<d)+1;
        if(cap<states*width) {
            delete[] path; cap=std::max(cap*5/4,states*width);
            path=new Trace[cap];
        }
        std::memset(cnt,0,states);
        int ctx=0;
        for(int i=0;i<m;++i) {
            auto& f=b[i];
            f={cut[i],cut[i+1]-cut[i],0,0,ctx,0,n,0};
            for(int k=cut[i];k<cut[i+1];++k) {
                int x=order[k]; id[x]=i;
                f.out+=out[x]; f.price+=price[x];
                f.low=std::max(f.low,l[x]-(k-cut[i]));
                f.high=std::min(f.high,r[x]-(k-cut[i]));
            }
            ctx+=f.out;
        }
        for(int i=0;i<m;++i) {
            auto& f=b[i];
            for(int k=cut[i];k<cut[i+1];++k) {
                for(int x:pre[order[k]]) {
                    int j=id[x];
                    // id for vertices before the rebuilt interval must not alias [0,m).
                    if(j<i && j>=i-d && orderIndex[x]>=cut[0])
                        f.need|=1u<<(d+j-i);
                }
            }
            for(int j=std::max(0,i-2*d-1);j<std::min(m,i+2*d+2);++j) {
                join[i][j]=edge(order[cut[i+1]-1],order[cut[j]],i+1==j);
            }
            join[i][m]=cut[m]==n?0.:edge(order[cut[i+1]-1],order[cut[m]],i+1==m);
            join[m][i]=cut[0]==0?0.:edge(order[cut[0]-1],order[cut[i]],i==0);
        }
        path[0]={0.,-1,m}; cnt[0]=1;
        int len[1<<MAXD],dur[1<<MAXD];
        for(int i=0;i<m;++i) {
            int k=std::min(d,m-1-i), bound=1<<k;
            len[0]=b[i].at; dur[0]=b[i].ctx;
            for(int mask=1;mask<bound;++mask) {
                const auto& f=b[i+1+__builtin_ctz(mask)];
                len[mask]=len[mask&(mask-1)]+f.len;
                dur[mask]=dur[mask&(mask-1)]+f.out;
            }
            for(int mask=0;mask<bound;++mask) {
                int st=(i<<d)+mask;
                if(!cnt[st]) continue;
                int base=st*width, end=base+cnt[st], pos=len[mask];
                unsigned used=mask*2;
                for(unsigned free=(2*bound-1)^used;free;free&=free-1) {
                    int t=__builtin_ctz(free),j=i+t;
                    const auto& f=b[j];
                    if(pos<f.low || pos>f.high || ((f.need>>(d-t))&~used)) continue;
                    int next;
                    if(t) next=st+(1<<(t-1));
                    else {
                        int shift=1+__builtin_ctz(~mask);
                        next=((i+shift)<<d)+(mask>>shift);
                    }
                    double best=-1e100;
                    int prev=-1;
                    for(int u=base;u<end;u++) {
                        double value=path[u].val+join[path[u].id][j];
                        if(value>best) best=value,prev=u;
                    }
                    auto& dest=path[next*width+(cnt[next]++)];
                    dest={best-rate*f.price*(dur[mask]-f.ctx),prev,j};
                }
            }
        }
        int last=m<<d, ptr=-1;
        double best=-1e100;
        for(int p=last*width;p<last*width+cnt[last];++p) {
            double v=path[p].val+join[path[p].id][m];
            if(v>best) best=v,ptr=p;
        }
        if(ptr<0) return false;
        int pos=cut[m];
        bool changed=false;
        for(int i=m-1;i>=0;--i) {
            int j=path[ptr].id;
            changed|=(i!=j);
            pos-=b[j].len;
            std::copy(order+cut[j],order+cut[j+1],nextOrder+pos);
            ptr=path[ptr].parent;
        }
        if(changed) std::copy(nextOrder+cut[0],nextOrder+cut[m],order+cut[0]);
        return changed;
    }
    int orderIndex[MAXN];
};
}
