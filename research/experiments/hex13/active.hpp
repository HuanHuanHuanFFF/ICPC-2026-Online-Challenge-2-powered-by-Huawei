namespace hx {
struct Builder {
    int a[N],p[N];
    bitset<N> crossed[N];
    bool fresh=false;
    void init(const Route&r){
        for(int i=0;i<=n+1;++i)p[a[i]=r.a[i]]=i;
    }
    inline void swapAt(int i){
        int x=a[i],y=a[i+1];
        assert(!after[x][y]&&!after[y][x]);
        if(fresh)crossed[x].set(y),crossed[y].set(x);
        swap(a[i],a[i+1]);swap(p[x],p[y]);
    }
    inline bool apart(int x,int y){
        return x!=y&&!before[x][y]&&!after[x][y];
    }
    // Shortlist priced arcs; target middle job b must be the current
    // leftmost or rightmost member, else neither orientation distinguishes it.
    Request draw(int tries,int maxSpan){
        double top=-INF;Request bestReq{};
        auto credit=[](int x,int y){
            return min(2.5f,defect::tab[x][y].credit);
        };
        for(int t=0;t<tries;++t){
            int b=a[1+rnd(n)];
            auto &left=goodPrev[b],&right=goodNext[b];
            if(left.empty()||right.empty())continue;
            int x=left[rnd(min(12,(int)left.size()))],z=right[rnd(min(12,(int)right.size()))];
            int type=rnd(5);
            if(type==0)x=a[p[b]-1];
            if(type==1)z=a[p[b]+1];
            if(!x||!z||!apart(x,z)||!apart(x,b)||!apart(b,z))continue;
            int l=min(p[x],p[z]),r=max(p[x],p[z]);
            if(l<p[b]&&p[b]<r)continue;
            // A reversed pair that has never crossed certifies the
            // request was not already available in any earlier cut.
            if(fresh&&(p[x]<p[b]||crossed[x][b])&&(p[x]<p[z]||crossed[x][z])&&
               (p[b]<p[z]||crossed[b][z]))continue;
            l=min(l,p[b]);r=max(r,p[b]);
            if(r-l>maxSpan)continue;
            int first=max({l,lo[x],lo[b]-1,lo[z]-2});
            int last=min({r-2,hi[x],hi[b]-1,hi[z]-2});
            if(first>last)continue;
            double z1=credit(x,a[p[x]+1])+credit(a[p[b]-1],b);
            double z2=credit(b,a[p[b]+1])+credit(a[p[z]-1],z);
            double key=.45*(z1+z2)-credit(x,b)-credit(b,z)-.004*(r-l)
                +.15*globalSearch::gumbel[rnd(16384)];
            if(key>top)top=key,bestReq={x,b,z};
        }
        return bestReq;
    }
    // Labels 0,1,2 = left, xyz, right. Initially all neutrals are on
    // the right. Moving the next neutral left adds previous 1/2 and
    // removes later 0/1 inversions; this minimizes (Kendall, cost) in O(w).
    bool transport(History &h,Request req,bool forceWindow,int limit){
        auto [x,b,z]=req;
        int l=min({p[x],p[b],p[z]}),r=max({p[x],p[b],p[z]}),mid=p[x]+p[b]+p[z]-l-r;
        int xyz[3]={a[l],a[mid],a[r]},cls[N],inv=0;
        auto anc=before[x]|before[b]|before[z],desc=after[x]|after[b]|after[z];
        assert((anc&desc).none());
        int num[3]{};ll ol[3]{},op[3]{},cost=0;
        for(int i=l;i<=r;++i){
            int j=a[i];
            cls[i]=(i==l||i==mid||i==r)?1:anc[j]?0:desc[j]?2:3;
            int c=min(2,cls[i]);
            for(int k=c+1;k<3;++k){
                inv+=num[k];cost+=len[j]*op[k]-price[j]*ol[k];
            }
            ++num[c];ol[c]+=len[j];op[c]+=price[j];
        }
        int q=0,lowest=limit+1,pick=-1;ll cheap=0;
        int first=max({lo[x],lo[b]-1,lo[z]-2}),last=min({hi[x],hi[b]-1,hi[z]-2});
        auto test=[&](){
            int at=l+num[0]+q;
            if(forceWindow&&(at<first||at>last))return;
            if(inv<lowest||(inv==lowest&&cost<cheap))lowest=inv,cheap=cost,pick=q;
        };
        int plus=0,minus=num[0]+num[1];
        ll dl=ol[0]+ol[1],dp=op[0]+op[1];
        test();
        for(int i=l;i<=r;++i){
            int j=a[i],c=cls[i];
            if(c<2)--minus,dl-=len[j],dp-=price[j];
            if(c==1||c==2)++plus,dl+=len[j],dp+=price[j];
            if(c!=3)continue;
            inv+=plus-minus;
            cost+=len[j]*dp-price[j]*dl;
            ++q;test();
        }
        if(pick<0||lowest>limit)return false;
        int prev=h.total,at=l,order[N];
        for(int i=l;i<=r;++i)if(cls[i]==3)cls[i]=(pick-->0)?0:2;
        for(int k=0;k<3;++k)for(int i=l;i<=r;++i)if(cls[i]==k)order[at++]=a[i];
        for(int i=l;i<=r;++i){
            for(int j=p[order[i]]-1;j>=i;--j)swapAt(j),h.add(j);
        }
        assert(h.total-prev==lowest);
        at=p[xyz[0]];
        assert(a[at]==xyz[0]&&a[at+1]==xyz[1]&&a[at+2]==xyz[2]);
        // 121 exposes yxz and yzx, i.e. the originally central
        // job y at the first target slot. For 212 it is last.
        assert(x==xyz[1]||z==xyz[1]);
        int want=(x==xyz[1])?1:2;
        h.add(at,1+rnd(2),want);
        h.ask.push_back(req);
        swapAt(at);swapAt(at+1);swapAt(at);
        return true;
    }
    void active(const Route &root,History &h,int count,int span,bool forceWindow,bool audit,bool unseen){
        init(root);h.clear();
        if(audit){
            auto saved=seed;
            seed^=0x5d4e7c669f3deab1ULL;
            for(int t=0;t<24;++t){
                auto q=draw(48,span);if(q.b)h.probe.push_back(q);
            }
            seed=saved;
        }
        fresh=unseen;
        if(fresh)for(int j=1;j<=n;++j)crossed[j].reset();
        int misses=0;
        while(h.marks<count&&h.total<7500&&misses<20){
            auto req=draw(48,span);
            if(!req.b||!transport(h,req,forceWindow,8000-h.total))++misses;
        }
        for(int i=1;i<=n;++i)h.end.a[i]=a[i];
        h.end.measure();
        fresh=false;
    }
    // Reduced words between arbitrary feasible endpoints.
    void reduce(const Route &root,const Route &dest,Word &out,int order){
        init(root);out.clear();
        auto add=[&](int i){swapAt(i);out.push_back({i});};
        if(order==0){
            for(int i=1;i<=n;++i)for(int j=p[dest.a[i]]-1;j>=i;--j)add(j);
        }else if(order==1){
            for(int i=n;i>=1;--i)for(int j=p[dest.a[i]];j<i;++j)add(j);
        }else{
            int target[N];
            for(int i=1;i<=n;++i)target[dest.a[i]]=i;
            int idle=0;
            for(int t=0;t<n&&idle<2;++t){
                ++idle;
                for(int j=1+t%2;j<n;j+=2)if(target[a[j]]>target[a[j+1]])add(j),idle=0;
            }
        }
        for(int i=1;i<=n;++i)assert(a[i]==dest.a[i]);
    }
    // Uniformly pick a currently inverted adjacent pair. Only its
    // immediate neighbors need their eligibility updated.
    void adjacent(const Route &root,const Route &dest,Word &w){
        init(root);w.clear();
        int rank[N],active[N],ix[N]{},count=0;
        for(int i=1;i<=n;++i)rank[dest.a[i]]=i;
        auto fix=[&](int i){
            if(i<1||i>=n)return;
            if(rank[a[i]]>rank[a[i+1]]){
                if(!ix[i])active[ix[i]=++count]=i;
            }else if(ix[i]){
                int u=active[count--],at=ix[i];
                ix[u]=at;active[at]=u;ix[i]=0;
            }
        };
        for(int i=1;i<n;++i)fix(i);
        while(count){
            int j=active[1+rnd(count)];
            swapAt(j);w.push_back({j});
            fix(j-1);fix(j);fix(j+1);
        }
    }
} build;

// "Missing support" means no ordering at all has the requested triple
// while preserving every never-crossed pair. Ignore windows here. Contract
// the triple: a reverse edge or any forced intermediary makes it impossible.
vector<int> support(const Route &root,const History &h){
    bitset<N> to[N],from[N],seen;
    int a[N];
    for(int i=n;i>=1;--i){int x=a[i]=root.a[i];to[x]=seen;seen.set(x);}
    auto erase=[&](int i){
        int x=a[i],y=a[i+1];to[x].reset(y);to[y].reset(x);swap(a[i],a[i+1]);
    };
    for(auto m:h.word){
        if(m.dir)braid(m.i,m.dir,erase);else erase(m.i);
    }
    for(int i=n;i>=1;--i){
        int x=root.a[i];bitset<N> known;
        for(int j=i+1;j<=n;++j){
            int y=root.a[j];
            if(to[x][y]&&!known[y])known|=to[y];
        }
        to[x]|=known;
        for(int j=i+1;j<=n;++j)if(to[x][root.a[j]])from[root.a[j]].set(x);
    }
    vector<int> possible;
    for(auto [x,y,z]:h.probe){
        auto mid=(to[x]|to[y]|to[z])&(from[x]|from[y]|from[z]);
        mid.reset(x);mid.reset(y);mid.reset(z);
        possible.push_back(!to[y][x]&&!to[z][x]&&!to[z][y]&&mid.none());
    }
    return possible;
}
}
