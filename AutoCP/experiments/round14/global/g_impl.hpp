namespace groups {
constexpr int W=24,M=40;
constexpr double infinity=1e12;
using Mask=unsigned;
inline Mask bit(int i) {return 1u<<i;}
struct Assignment {
    double a[M][M],u[M],v[M];
    // 行、列价格，满足所有 a[i][j]>=u[i]+v[j]。矩阵的第 m 列是暂用列。
    void solve(int m) {
        int link[M],back[M];
        for(int j=0;j<m;j++) link[j]=-1,u[j]=v[j]=0;
        v[m]=0;
        for(int i=0;i<m;i++) {
            link[m]=i;
            double d[M]; bool used[M]={};
            fill_n(d,m,infinity*10);
            int j=m;
            while(link[j]!=-1) {
                used[j]=true;
                int x=link[j],nxt=-1;
                double best=infinity*100;
                for(int k=0;k<m;k++) if(!used[k]) {
                    double t=a[x][k]-u[x]-v[k];
                    if(t<d[k]) d[k]=t,back[k]=j;
                    if(d[k]<best) best=d[k],nxt=k;
                }
                for(int k=0;k<=m;k++) {
                    if(used[k]) u[link[k]]+=best,v[k]-=best;
                    else d[k]-=best;
                }
                j=nxt;
            }
            while(j<m) link[j]=link[back[j]],j=back[j];
        }
    }
} dual;
struct Counters {int calls,searched,states,hit,wins,moved,far;double aug,elapsed;} stat;

struct Batch {
    int k,ng,slot[W],job[W],beg[W],ed[W],left[M],right[M],region[W];
    int path[W],champ[W],visits;
    Mask allowed[W],depart[W],need[W],adj[W],domain[W],pay[W];
    int active[N];
    double link[W+1][W],fee[W][W],pairFee[W][W],limit,init;
    ll fixedO[W],fixedP[W];
    bool success;
    inline double order(int x,Mask rem) {
        double value=0;
        for(Mask mask=rem&pay[x];mask;mask&=mask-1)
            value+=pairFee[x][__builtin_ctz(mask)];
        return value;
    }
    // 空槽以外的点先固定顺序。插入 x 的费用由固定前后缀和已插入任务决定。
    void prepare(const Route& t,double rate) {
        int fo=0,fp=0;
        ng=0;
        for(int i=0;i<k;i++) {
            int x=t.a[slot[i]];
            active[x]=i+1;
            job[i]=x;
            fixedO[i]=t.u[slot[i]-1]-fo;
            fixedP[i]=t.v[slot[i]-1]-fp;
            fo+=O[x]; fp+=P[x];
            beg[i]=(i==0 || slot[i-1]+1!=slot[i]);
            ed[i]=(i==k-1 || slot[i]+1!=slot[i+1]);
            if(beg[i]) left[ng++]=t.a[slot[i]-1];
            if(ed[i]) right[ng-1]=t.a[slot[i]+1];
            region[i]=ng-1;
            allowed[i]=depart[i]=0;
        }
        for(int i=0;i<k;i++) {
            int x=job[i],lo=L[x],hi=H[x];
            need[i]=pay[i]=domain[i]=0;
            for(int z:in[x]) {
                if(active[z]) need[i]|=bit(active[z]-1);
                else lo=max(lo,t.pos[z]+1);
            }
            for(int z:out[x]) if(!active[z]) hi=min(hi,t.pos[z]-1);
            int last=i;
            for(int j=0;j<k;j++) if(lo<=slot[j] && slot[j]<=hi) {
                domain[i]|=bit(j);
                allowed[j]|=bit(i); last=j;
            }
            depart[last]|=bit(i);
        }
        Mask internal=0;
        for(int i=0;i<k;i++) if(!ed[i]) internal|=bit(i);
        for(int i=0;i<k+ng;i++) fill_n(dual.a[i],k+ng,infinity);
        for(int i=0;i<k;i++) {
            int x=job[i];
            for(int j=0;j<k;j++) if(i!=j) {
                int y=job[j];
                // 两个空槽任务的相对费用减去便宜方向，余量始终非负。
                ll delta=1LL*O[x]*P[y]-1LL*P[x]*O[y];
                if(delta>0 && !before[y][x] && __builtin_ctz(domain[i])<=31-__builtin_clz(domain[j]))
                    pairFee[i][j]=rate*delta,pay[i]|=bit(j);
                if(((domain[i]&internal)<<1)&domain[j] && !before[x][y])
                    dual.a[i][j]=loss[x][y];
            }
            for(int j=0;j<k;j++) if(domain[i]&bit(j)) {
                int g=region[j];
                if(beg[j]) dual.a[k+g][i]=loss[left[g]][x];
                if(ed[j]) dual.a[i][k+g]=loss[x][right[g]];
            }
        }
        // 先给每个空槽任务各定一个出价和入价。对接固定背景的边直接计入槽费。
        dual.solve(k+ng);
        for(int i=0;i<k;i++) {
            int x=job[i];
            for(int j=0;j<k;j++) {
                link[i][j]=max(0.,dual.a[i][j]-dual.u[i]-dual.v[j]);
                if(!(domain[i]&bit(j))) continue;
                int g=region[j];
                fee[i][j]=rate*(fixedO[j]*P[x]-fixedP[j]*O[x])
                    +(beg[j]?loss[left[g]][x]:dual.v[i])
                    +(ed[j]?loss[x][right[g]]:dual.u[i]);
            }
            active[x]=0;
        }
        for(int i=0;i<k;i++) for(int j=0;j<k;j++) dual.a[i][j]=domain[i]&bit(j)?fee[i][j]:infinity;
        // 再解任务到槽的指派。可行的顺序都用尽每个任务和槽，减价只差常数。
        dual.solve(k);
        for(int i=0;i<k;i++) for(int j=0;j<k;j++) if(domain[i]&bit(j))
            fee[i][j]=max(0.,fee[i][j]-dual.u[i]-dual.v[j]);
        Mask full=bit(k)-1;
        limit=0;
        for(int i=0;i<k;i++) {
            full^=bit(i);
            limit+=fee[i][i]+order(i,full)+(beg[i]?0:link[i-1][i]);
        }
        init=limit;
        for(int i=0;i<k;i++) {
            adj[i]=0;
            for(int j=0;j<k;j++) if(i!=j && link[i][j]<limit) adj[i]|=bit(j);
            for(int j=0;j<k;j++) if((allowed[j]&bit(i)) && fee[i][j]>=limit) allowed[j]^=bit(i);
        }
        adj[k]=bit(k)-1;
        fill_n(link[k],k,0.);
        success=false;
    }
    void dfs(int at,int prev,Mask rem,double cost) {
        if(--visits<0 || cost>=limit) return;
        Mask todo=allowed[at]&adj[prev]&rem;
        Mask due=depart[at]&rem;
        if(due) {
            if(due&(due-1)) return;
            todo&=due;
        }
        while(todo && visits>=0) {
            int x=__builtin_ctz(todo);
            todo&=todo-1;
            if(need[x]&rem) continue;
            double z=cost+fee[x][at]+link[prev][x];
            if(z>=limit || (z+=order(x,rem))>=limit) continue;
            path[at]=x;
            if(at+1==k) {
                if(z+1e-7<limit) {
                    success=true;
                    limit=z;
                    copy_n(path,k,champ);
                }
            } else dfs(at+1,ed[at]?k:x,rem^bit(x),z);
        }
    }
    bool run(Route& t,double rate,int cap) {
        ++stat.calls;
        prepare(t,rate);
        if(limit<=1e-7) return false;
        ++stat.searched;
        visits=cap;
        dfs(0,k,bit(k)-1,0);
        stat.states+=cap-visits;
        if(!success) return false;
        ++stat.hit;
        Route v=t;
        int migrations=0,far=0;
        for(int i=0;i<k;i++) {
            v.a[slot[i]]=job[champ[i]];
            migrations+=region[champ[i]]!=region[i];
            far=max(far,abs(slot[champ[i]]-slot[i]));
        }
        v.count();
#ifdef CHECK
        assert(legal(v));
        double real=(t.c-v.c)*rate;
        for(int i=0;i<=n;i++) real+=loss[t.a[i]][t.a[i+1]]-loss[v.a[i]][v.a[i+1]];
        if(abs(real-init+limit)>1e-5) {
            fprintf(stderr,"price discrepancy %.9g \n",real-init+limit);
            abort();
        }
#endif
        double value=record;
        keep(v);
        if(record>value) {
            ++stat.wins;
            stat.moved+=migrations;
            stat.far+=far;
            stat.aug+=(record-value)*100/max(1,Q+100000*(n-1));
        }
        t=v;
        return true;
    }
    void select(const Route& t) {
        int target=2+pick(4);
        int span=4+pick(4);
        int origin=1+pick(n);
        k=0;
        for(int g=0;g<target && k+3<=W;g++) {
            int len=min({span+pick(3)-1,W-k,n});
            int at=1+pick(n);
            if(g && pick(4)) {
                int x=t.a[slot[pick(k)]];
                List& list=pick(2)?go[x]:backTo[x];
                if(list.size) at=t.pos[list.to[pick(min(10,list.size))]];
            } else if(g) at=origin+pick(55)-27;
            else {
                float best=-1e10;
                for(int z=0;z<6;z++) {
                    int i=pick(n+1);
                    float w=loss[t.a[i]][t.a[i+1]]+.26f*gumbel();
                    if(w>best) best=w,at=i;
                }
                origin=at;
            }
            int l=clamp(at-pick(len),1,n-len+1);
            for(int j=l;j<l+len;j++) slot[k++]=j;
            sort(slot,slot+k);
            k=unique(slot,slot+k)-slot;
        }
    }
} test;
void turn(Route& t,double rate,int attempts) {
    double start=seconds();
    for(int i=0;i<attempts;i++) {
        test.select(t);
        test.run(t,rate,1700);
    }
    stat.elapsed+=seconds()-start;
}
void print() {
    fprintf(stderr,"calls=%d searched=%d nodes=%d changed=%d wins=%d moved=%d span=%d plus=%.7f sec=%.4f",
        stat.calls,stat.searched,stat.states,stat.hit,stat.wins,stat.moved,stat.far,stat.aug,stat.elapsed);
}
}
