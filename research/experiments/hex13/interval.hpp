// All shortest histories, with common consecutive chains kept as atoms.
// A permutation lies on some shortest path A -> B iff it agrees with
// their unanimous pairs. Each antichain of this two-order poset is a
// decreasing subsequence. They count ideals and total arcs before solving.
namespace hx {
template<bool large> struct Interval {
    using Mask=conditional_t<large,bitset<N>,uint64_t>;
    static constexpr int maxK=large?N:64;
    static constexpr int maxV=32768,maxE=160000,hashSize=maxV*4;
    struct Block{
        int l,r,x,y,low,high,rank;
        ll o,p;
        Mask earlier;
    };
    struct State {Mask mask;int slots,length,head;};
    struct EdgeState {int b,prev,parent;double z;};
    Block part[maxK];
    State states[maxV];
    EdgeState links[maxE];
    int mapKey[hashSize],stamp[hashSize],epoch=0;
    int k=0,nv=0,ne=0,boundV=0,boundE=0;
    bool setup(const Route&a,const Route&b,int cap,bool singles=false){
        int posB[N];
        for(int j=1;j<=n;++j)posB[b.a[j]]=j;
        k=0;boundV=1;boundE=0;nv=ne=0;
        int tailV[maxK],tailE[maxK];
        for(int i=1;i<=n;){
            if(k>=maxK-1)return false;
            int l=i,r=i;
            while(!singles&&r<n&&posB[a.a[r]]+1==posB[a.a[r+1]])++r;
            auto &u=part[k];
            u={l,r,a.a[l],a.a[r],1,n,posB[a.a[l]],0,0,0};
            for(int j=l;j<=r;++j){
                int x=a.a[j];
                u.low=max(u.low,lo[x]-(j-l));u.high=min(u.high,hi[x]-(j-l));
                u.o+=len[x];u.p+=price[x];
            }
            int cnt=1,edges=1;
            for(int h=0;h<k;++h)if(part[h].rank>u.rank){
                cnt+=tailV[h];edges+=tailV[h]+tailE[h];
            }
            boundV+=(tailV[k]=cnt);boundE+=(tailE[k]=edges);
            if(boundV>min(cap,maxV)||boundE>maxE)return false;
            i=r+1;++k;
        }
        for(int j=0;j<k;++j)for(int i=j+1;i<k;++i)
            if(part[i].rank<part[j].rank)part[j].earlier|=Mask(1)<<i;
        return true;
    }
    inline int visit(Mask mask,int slots,int length){
        uint64_t hash=std::hash<Mask>{}(mask);
        unsigned h=unsigned(((hash^(hash>>29))*0x9e3779b97f4a7c15ULL)>>(64-17));
        while(stamp[h]==epoch){
            int id=mapKey[h];if(states[id].mask==mask)return id;
            h=(h+1)&(hashSize-1);
        }
        stamp[h]=epoch;mapKey[h]=nv;
        assert(nv<boundV);
        states[nv]={mask,slots,length,-1};
        return nv++;
    }
    Route solve(const Route&a,int tangent){
        const double inv=1./max(tangent,1),unit=1./budget;
        Mask all(~Mask(0));all>>=maxK-k;
        ++epoch;nv=ne=0;
        visit(0,0,0);
        for(int id=0;id<nv;++id){
            const auto u=states[id];
            // Minima of the remaining poset are precisely the prefix
            // minima of destination ranks in remaining source order.
            for(Mask rem=all^u.mask;rem!=Mask(0);){
                int j;
                if constexpr(large)j=(int)rem._Find_first();else j=__builtin_ctzll(rem);
                const Block &b=part[j];
                rem&=b.earlier;
                if(u.slots+1<b.low||u.slots+1>b.high)continue;
                double top=id?-INF:0;int via=-1;
                for(int t=u.head;t>=0;t=links[t].prev){
                    auto &pr=links[t];
                    auto w=edge[part[pr.b].y][b.x];
                    double y=pr.z+w.gain*inv-2e-6*w.risk;
                    if(y>top)top=y,via=t;
                }
                int h=visit(u.mask|(Mask(1)<<j),u.slots+(b.r-b.l+1),int(u.length+b.o));
                assert(ne<boundE);
                links[ne]={j,states[h].head,via,top-u.length*b.p*unit};
                states[h].head=ne++;
            }
        }
        assert(states[nv-1].mask==all);
        int pe=-1;double top=-INF;
        for(int x=states[nv-1].head;x>=0;x=links[x].prev)if(links[x].z>top)top=links[x].z,pe=x;
        Route r;
        int h=n;
        while(pe>=0){
            auto b=part[links[pe].b];
            for(int j=b.r;j>=b.l;--j)r.a[h--]=a.a[j];
            pe=links[pe].parent;
        }
        r.measure();
        assert(!h&&rescue13::valid(r));
        assert(phi(r,tangent)+eps>=phi(a,tangent));
        return r;
    }
};
Interval<false> interval;
Interval<true> whole;
}
