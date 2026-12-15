// Open the route into independent runs and decode a cover. The residue of
// the bipartite relaxation may assign the same successor to several rows.
// Charge the "runner-up" loss to a move stealing such a successor.
namespace soft::stitch {
using namespace relink;
constexpr int B=96,F=6;
struct Node {
    Mask rem;
    double paid;
    ll extra;
    int at,x;
    unsigned char order[K];
} layer[2][B];
struct Try {
    double key,paid;
    Mask rem;
    ll extra;
    int parent,y;
    bool operator<(const Try &b)const{return key<b.key;}
} pool[B*F];
int mark[1024],epoch,which[1024];
bool look=true,collisions=false;
void decode(int l,int r,int* cuts,int count,bool rev,int width) {
    // Reuse v5's independent dual & inversion pricing; zero DFS work.
    solveRegion(best,l,r,cuts,count,rev,0);
    if(cap<1e-12)return;
    ll limit=budget-best.cost;
    for(int i=1;i<=k;i++) {
        Mask greater=~((1ULL<<i)-1);
        for(Mask a=part[i].costly&greater;a;a&=a-1)limit+=inversion[i][__builtin_ctzll(a)];
    }
    Node *src=layer[0],*dst=layer[1];
    src[0].at=1;
    src[0].extra=src[0].x=src[0].paid=0;
    src[0].rem=(~0ULL>>(63-k))^1;
    int live=1;
    double rho=look ? .67+.01*rnd(56):0.;
    double cap0=cap;
    for(int d=0;d<k;d++) {
        int count=0;
        for(int h=0;h<live;h++) {
            auto &s=src[h];int x=s.x;
            Mask avail=possible[s.at]&s.rem;
            if(!avail)continue;
            double lower=0,forced[K]{};
            // This is an intentionally non-permutation relaxation of the
            // remaining assignment: every row chooses without exclusivity.
            // If we now consume y, only rows preferring y are affected.
            if(look)for(Mask b=s.rem;b;b&=b-1){
                int u=__builtin_ctzll(b);
                int choice=0;
                double mn=slack[u][0],second=INF;
                for(int i=0;i<degree[u];i++) {
                    auto [v,c]=moves[u][i];
                    if(c>=second)break;
                    if(!(s.rem>>v&1))continue;
                    if(c>=mn){second=c;break;}
                    second=mn;mn=c;choice=v;
                }
                lower+=mn;
                if(collisions) {
                    // Distinct rows coveting one column may all save the
                    // runner-up fee in the relaxation. At most one can do
                    // that in a completion. Pay all but the largest now;
                    // if the current step takes the column, pay that too.
                    double regret=min(cap,second-mn);
                    lower+=min(regret,forced[choice]);
                    forced[choice]=max(regret,forced[choice]);
                } else if(choice)forced[choice]+=second-mn;
            }
            if(s.paid+lower>=cap)continue;
            int z=0;
            Try tmp[F+1];
            for(int i=0;i<degree[x];i++){
                auto [y,edgeCost]=moves[x][i];
                double pay=s.paid+edgeCost;
                if(pay+lower>=cap)break;
                if(!(avail>>y&1) || (part[y].need&s.rem))continue;
                Mask rem=s.rem^(1ULL<<y);
                if(late[s.at+part[y].size]&rem)continue;
                double lb=lower+forced[y];
                if(pay+lb>=cap || (z==F && pay+rho*lb>=tmp[F-1].key))continue;
                ll fee=0;
                for(Mask a=part[y].costly&rem;a;a&=a-1)fee+=inversion[y][__builtin_ctzll(a)];
                if(s.extra+fee>limit)continue;
                pay+=scale*fee;
                if(pay+lb>=cap)continue;
                if(!rem){
                    if(pay+slack[y][0]<cap){
                        cap=pay+slack[y][0];
                        copy(s.order,s.order+d,answer);
                        answer[d]=y;
                    }
                    continue;
                }
                double key=pay+rho*lb;
                int j=z;
                while(j && key<tmp[j-1].key)tmp[j]=tmp[j-1],--j;
                tmp[j]={key,pay,rem,s.extra+fee,h,y};
                z=min(F,z+1);
            }
            for(int j=0;j<z;j++)pool[count++]=tmp[j];
        }
        if(!count)break;
        int use=min(width*2,count);
        if(use<count)nth_element(pool,pool+use,pool+count);
        ++epoch;
        int m=0;
        // Equal residual and last run have identical feasible continuations.
        for(int i=0;i<use;i++) {
            auto c=pool[i];
            int idx=int(((c.rem+0xb1d955d8fULL*c.y)*0xd6e8feb86659fd93ULL)>>54);
            while(mark[idx]==epoch && (pool[which[idx]].rem!=c.rem || pool[which[idx]].y!=c.y))idx=(idx+1)&1023;
            if(mark[idx]==epoch) {
                if(c.paid<pool[which[idx]].paid)pool[which[idx]]=c;
            } else mark[idx]=epoch,which[idx]=m,pool[m++]=c;
        }
        if(m>width)nth_element(pool,pool+width,pool+m);
        live=min(m,width);
        for(int i=0;i<live;i++){
            auto c=pool[i];
            auto &p=src[c.parent];auto &s=dst[i];
            s.paid=c.paid;s.extra=c.extra;s.rem=c.rem;
            s.x=c.y;s.at=p.at+part[c.y].size;
            copy(p.order,p.order+d,s.order);s.order[d]=(unsigned char)c.y;
        }
        swap(src,dst);
    }
    if(cap>=cap0-1e-12)return;
    Route t=best;
    for(int i=0,at=l;i<k;i++){
        const auto &b=part[answer[rev?k-i-1:i]];
        for(int p=b.l;p<=b.r;p++)t.a[at++]=best.a[p];
    }
    t.measure();
#ifdef AUDIT
    int h[N]{};
    for(int i=1;i<=n;i++){
        int x=t.a[i];
        assert(!h[x] && lo[x]<=i && i<=hi[x]);
        h[x]=i;
        for(int y:pred[x])assert(h[y]);
    }
    assert(t.cost<=budget);
#endif
    if(t.cost<=budget && t.value()>bestValue) {
#ifdef LOCAL
        ++stats.wins;++stats.hits;
        stats.profit+=points(t)-points(best);
#endif
        record(t);
    }
}
void run(double until,bool relaxation=true,bool conflict=false) {
    look=relaxation;
    collisions=conflict;
    while(elapsed()<until) {
        int m=min(n,16+rnd(19));
        int width=16+rnd(36);
#ifdef LOCAL
        width=clamp(int(width*rounds),4,B);
#endif
        int len=min(n,m+(rnd(3)?rnd(2*m):0));
        int l=rnd(n-len+1)+1;
        int cuts[K+1];
        cuts[0]=l;cuts[m]=l+len;
        if(len==m) {
            for(int i=1;i<m;i++)cuts[i]=l+i;
        }else {
            bool used[N]{};
            auto score=[&](int t){return globalSearch::loss[best.a[t-1]][best.a[t]];};
            for(int i=1;i<m;i++) {
                int t;
                do t=l+1+rnd(len-1);while(used[t]);
                for(int rep=0;rep<4;rep++) {
                    int u=l+1+rnd(len-1);
                    if(!used[u] && score(u)>score(t))t=u;
                }
                used[t]=true;
            }
            for(int j=l+1,h=1;j<l+len;j++)if(used[j])cuts[h++]=j;
        }
#ifdef LOCAL
        stats.zones++;
#endif
        decode(l,l+len-1,cuts,m,rnd(2),width);
    }
}
}
