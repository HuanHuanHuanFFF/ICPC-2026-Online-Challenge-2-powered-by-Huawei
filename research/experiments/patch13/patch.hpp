// Insert after namespace twin in V17; call patch13::run(deadline) after beam.
namespace patch13 {
using M=uint64_t;
constexpr int K=64;
inline M bit(int i){return M(1)<<i;}
inline int low(M x){return countr_zero(x);}
inline int high(M x){return 63-countl_zero(x);}
struct Stats{
    ll rounds=0,offers=0,selected=0,matched=0,paid=0,improved=0,initial=0,terminal=0;
    ll slots=0,runs=0,steps=0,options=0,changes=0,failed=0,net=0;
    double loss=0;
};
struct Match{
    int a[K]{};
};
struct Engine {
    Stats st;
    Route src;
    int at[N],L[N],R[N],mapid[N],p[K],id[K],k;
    int A,B,t; // target jobs and destination slot, all in local numbers
    double inv;
    ll prefix[K],suffix[K],base;
    int gain,risk;
    M fits[K],full;
    // Refresh only when accepting a route.
    void reset(const Route &s){
        src=s;inv=1./max(1,src.quality);
        for(int i=1;i<=n;i++)at[s.a[i]]=i;
        for(int x=1;x<=n;x++){
            L[x]=lo[x];R[x]=hi[x];
            for(int y:pred[x])L[x]=max(L[x],at[y]+1);
            for(int y:succ[x])R[x]=min(R[x],at[y]-1);
        }
    }
    double w(int x,int y)const{
        auto e=edge[x][y];return e.gain*inv-e.risk*2.e-6;
    }
    // Sample an expensive incumbent seam, then nominate possible replacement
    // arcs. Only two destination slots must be adjacent, not the two sources.
    bool select(int count,bool scatter){
        ++st.rounds;
        auto &a=src.a;
        auto weak=[&](int i){return globalSearch::loss[a[i]][a[i+1]];};
        bool banned[N]{},used[N]{};
        int x=0,y=0,dest=0;
        for(int rep=0;rep<8&&!dest;rep++){
            int i=1+rnd(n-1);
            for(int j=0;j<5;j++){
                int z=1+rnd(n-1);if(weak(z)>weak(i))i=z;
            }
            bool rev=rnd(2);
            int key=a[i+rev];
            auto &cand=rev?goodPrev[key]:goodNext[key];
            double top=-INF;
            for(int j=0;j<min(32,int(cand.size()));j++){
                int u=rev?cand[j]:key,v=rev?key:cand[j];
                int h=at[u],q=at[v]-1;
                if(h==q)continue;
                ++st.offers;
                int l=max(L[u],L[v]-1),r=min(R[u],R[v]-1);
                if(l>r||before[v][u]||before[u][v])continue;
                int z=clamp(rnd(2)?h:q,l,r);
                if(!rnd(5))z=l+rnd(r-l+1);
                double score=w(u,v)+.42*(weak(h)+weak(q))+
                    edgeScale*(.16*globalSearch::gumbel[rnd(16384)]-.005*abs(h-q));
                if(score>top)x=u,y=v,dest=z,top=score;
            }
            if(dest){
                int list[]={x,y,a[dest],a[dest+1]};
                for(int u:list)for(int v:list)if(u!=v)
                    for(int q:succ[u])if(q==v)dest=0;
            }
        }
        if(!dest)return false;
        k=0;
        auto add=[&](int i){
            if(i<1||i>n||used[i]||banned[a[i]]||k>=count)return;
            used[i]=true;p[k++]=i;
            for(int z:succ[a[i]])banned[z]=true;
            for(int z:pred[a[i]])banned[z]=true;
        };
        add(at[x]);add(at[y]);add(dest);add(dest+1);
        if(scatter){
            int q[N];iota(q,q+n,1);
            for(int i=0;i<n&&k<count;i++){
                swap(q[i],q[i+rnd(n-i)]);add(q[i]);
            }
        }else{
            int start[4]={at[x],at[y],dest,1+rnd(n)};
            int regions=3+rnd(2);
            for(int d=1;k<count&&d<n;d++)
                for(int j=0;j<regions;j++)add(start[j]-d),add(start[j]+d);
        }
        if(k<4)return false;
        sort(p,p+k);
        full=bit(k)-1;
        ll l=0,h=0;
        base=src.cost;gain=src.quality;risk=src.risk;
        auto sub=[&](int i){
            Edge e=edge[a[i]][a[i+1]];gain-=e.gain;risk-=e.risk;
        };
        for(int i=1,j=0;i<=n;i++)if(!used[i])l+=len[a[i]],h+=price[a[i]];
        else{
            int u=id[j]=a[i];mapid[u]=j;
            prefix[j]=l;suffix[j]=-h;
            if(i==dest)t=j;
            if(i==1||!used[i-1])++st.runs;
            sub(i-1);
            if(i==n||!used[i+1])sub(i);
            int f=lower_bound(p,p+k,L[u])-p,g=upper_bound(p,p+k,R[u])-p;
            fits[j]=(bit(g)-bit(f));++j;
        }
        ll o=0;
        for(int i=0;i<k;i++){
            int u=id[i];suffix[i]+=h;
            base-=(o+prefix[i])*price[u]+suffix[i]*len[u];o+=len[u];
        }
        A=mapid[x];B=mapid[y];st.slots+=k;++st.selected;
        return true;
    }
    // Smallest Hall-tight prefix/suffix: its current owners' intervals
    // must be closed under alternating reachability. Holes stay deleted.
    M hall(const Match &m,M active,int s) const{
        M seen=bit(s),todo=seen;
        while(todo){
            int j=low(todo);todo&=todo-1;
            M more=fits[m.a[j]]&active&~seen;
            seen|=more;todo|=more;
            if(seen==active)break;
        }
        M choices=0;
        for(M z=seen;z;z&=z-1){
            int i=low(z);if(fits[m.a[i]]&bit(s))choices|=bit(i);
        }
        return choices;
    }
    // Force owner of slot f into slot s. First try a stable shift (optional);
    // otherwise use a shortest augmenting path through current owners.
    bool force(Match &m,M active,int s,int f,bool stable) const{
        if(s==f)return true;
        int job=m.a[f];
        if(!(fits[job]&bit(s)))return false;
        if(stable){
            M open=active^bit(s);
            int i=s;
            Match tmp=m;
            while(i!=f){
                int j=i<f?low(open&~(bit(i)-1)):high(open&(bit(i)-1));
                if(!(fits[m.a[i]]&bit(j)))break;
                tmp.a[j]=m.a[i];i=j;open^=bit(j);
            }
            if(i==f){tmp.a[s]=job;m=tmp;return true;}
        }
        if(fits[m.a[s]]&bit(f)){swap(m.a[s],m.a[f]);return true;}
        M left=active^bit(s);
        int back[K],queue[K]={s},tail=1;
        for(int i=0;i<tail;i++){
            int u=queue[i];M add=fits[m.a[u]]&left;
            if(add&bit(f)){
                m.a[f]=m.a[u];
                while(u!=s){m.a[u]=m.a[back[u]];u=back[u];}
                m.a[s]=job;return true;
            }
            left^=add;
            for(;add;add&=add-1)queue[tail++]=low(add),back[low(add)]=u;
        }
        return false;
    }
    Route make(const Match &m)const{
        Route r=src;
        for(int i=0;i<k;i++)r.a[p[i]]=id[m.a[i]];
        r.measure();return r;
    }
    double eval(const Match &m)const{
        ll c=base,l=0;
        int g=gain,r=risk;
        for(int i=0;i<k;i++){
            int x=id[m.a[i]];
            c+=(l+prefix[i])*price[x]+suffix[i]*len[x];l+=len[x];
            int y=(i&&p[i]==p[i-1]+1)?id[m.a[i-1]]:src.a[p[i]-1];
            Edge e=edge[y][x];g+=e.gain;r+=e.risk;
            if(i+1==k||p[i]+1!=p[i+1]){
                e=edge[x][src.a[p[i]+1]];g+=e.gain;r+=e.risk;
            }
        }
#ifdef PATCH_CHECK
        Route s=make(m);
        if(!rescue13::valid(s)||g!=s.quality||r!=s.risk||c!=s.cost)abort();
#endif
        if(c>budget)return -INF;
        return g>0?log(double(g))-double(c)/budget-2e-6*r:-1e50;
    }
    // Best *complete* budget witness at any intermediate step is retained.
    // style==0: no target. With stable, try order-preserving paths first.
    bool rebuild(int style,bool stable=false){
        Match m;
        iota(m.a,m.a+k,0);
        M slots=full,jobs=full;
        if(style){
            if(!force(m,slots,t,A,stable))return false;
            slots^=bit(t);
            int f=0;while(m.a[f]!=B)++f;
            if(!force(m,slots,t+1,f,stable))return false;
            slots^=bit(t+1);jobs^=bit(A)|bit(B);
        }
        ++st.matched;
        double cur=eval(m);
        if(cur<=-INF)return false;
        ++st.paid;
        double start=src.value(),top=cur;
        st.initial+=top>start;
        Match champion=m;
        // Preselect an interleaved peeling order. Backward row minima along
        // this order replace general RMQ. deltas exclude common column fees.
        int order[K],num=0;
        int right=rnd(2);
        for(M rem=slots;rem;){
            int s=right?high(rem):low(rem);
            order[num++]=s;rem^=bit(s);
            if(!rnd(3))right^=1;
        }
        ll fee[K][K],dl[K]{},dr[K]{};
        for(M z=jobs;z;z&=z-1){
            int u=low(z),x=id[u];ll h=LLONG_MAX;
            for(int d=num-1;d>=0;--d){
                int j=order[d];
                if(!(fits[u]&bit(j)))continue;
                ll e=prefix[j]*price[x]+suffix[j]*len[x];
                if(style){
                    if(j<t)e+=len[x]*(price[id[A]]+price[id[B]]);
                    else e+=price[x]*(len[id[A]]+len[id[B]]);
                }
                fee[j][u]=(h==LLONG_MAX?0:e-h);h=min(h,e);
            }
            for(M b=jobs;b;b&=b-1){
                int y=id[low(b)];ll d=len[x]*price[y]-price[x]*len[y];
                dl[u]+=max(0LL,d);dr[u]+=max(0LL,-d);
            }
        }
        for(int d=0;d<num;d++){
            int s=order[d];
            M options=hall(m,slots,s);
            ++st.steps;st.options+=popcount(options);
            bool left=s==low(slots);
            int u=p[s],a=src.a[u-1],b=src.a[u+1];
            if(s&&p[s-1]==u-1)a=(slots&bit(s-1))?-1:id[m.a[s-1]];
            if(s+1<k&&p[s+1]==u+1)b=(slots&bit(s+1))?-1:id[m.a[s+1]];
            for(int attempt=0;attempt<3&&options;attempt++){
                int f=s;double key=-INF;
                for(M z=options;z;z&=z-1){
                    int i=low(z),v=m.a[i],x=id[v];
                    double val=(a<0?0:w(a,x))+(b<0?0:w(x,b))
                        -(fee[s][v]+(left?dl[v]:dr[v]))/double(budget);
                    if(val>key)key=val,f=i;
                }
                if(f==s)break;
                Match temp=m;
                if(!force(temp,slots,s,f,stable)){
#ifdef PATCH_CHECK
                    abort();
#endif
                    return false;
                }
                double v=eval(temp);
                if(v>-INF){
                    m=temp;cur=v;++st.changes;
                    if(v>top)champion=m,top=v;
                    break;
                }
                ++st.failed;options^=bit(f);
            }
            int x=id[m.a[s]];
            slots^=bit(s);jobs^=bit(m.a[s]);
            for(M z=jobs;z;z&=z-1){
                int j=low(z),y=id[j];ll e=len[y]*price[x]-len[x]*price[y];
                dl[j]-=max(0LL,e);dr[j]-=max(0LL,-e);
            }
        }
        st.terminal+=cur>start;
        st.loss+=(start-cur)/edgeScale;
        if(top<=start)return false;
        Route ans=make(champion);
        if(ans.cost>budget||ans.value()<=start||!rescue13::valid(ans))return false;
        ++st.improved;
        for(int i=1;i<n;i++)st.net+=at[ans.a[i+1]]!=at[ans.a[i]]+1;
        record(ans);return true;
    }
};
Stats run(double until,int mode=1,int count=48){
    Engine e;
    e.reset(best);
    while(elapsed()<until){
        if(e.select(min({63,n,count}),mode==3||mode==4)
            &&e.rebuild(mode!=2&&mode!=4,mode==5))e.reset(best);
    }
    return e.st;
}
}
