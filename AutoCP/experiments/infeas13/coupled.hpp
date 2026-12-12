// Include after namespace slot13. Integer slot coordinates 1..m.
// Root = assignment ignoring dependencies whose two ends move.
// On an inversion x->y, b <= pos(x), b >= pos(y), branch on
// pos(x)<b OR pos(y)>b. Both exclude this matching. Only the clipped row
// needs a new augmenting path; the dual stays feasible for each child.
namespace coupled13 {
constexpr int K=N/2+2, D=96;
struct State { double a[K],b[K]; int mate[K]; };
State stack[D+1];
double w[K][K];
struct Stats {
    int rounds=0,nodes=0,branches=0,feasible=0,wins=0,coupled=0,depth=0;
    double val=0;
};
struct Solver {
    slot13::Solver s;
    Stats st;
    vector<pair<int,int>> links;
    int m,l[K],r[K],loc[K],cap;
    double high,until;
    // The sparse independent slots are selected before tightening by any
    // precedence. Freeze all other positions. d is a uniform block size.
    bool select(int z) {
        s.src=best;auto &a=s.src.a;
        int d=s.d=(z%7==2 || z%7==5)?2:(z%7==4?3:1);
        int last=n-d+1;
        if(last<=d+1)return false;
        int f[N]{},take[N]{},id[N]{};
        vector<slot13::Unit> p(last+1);
        for(int i=1;i<=n;++i) {
            int x=a[i];s.pos[x]=i;
            s.lpre[i]=s.lpre[i-1]+len[x];s.ppre[i]=s.ppre[i-1]+price[x];
        }
        for(int i=1;i<=last;++i){
            auto &v=p[i];
            v={i,1,last,s.lpre[i+d-1]-s.lpre[i-1],s.ppre[i+d-1]-s.ppre[i-1],
               s.lpre[i-1],s.ppre[n]-s.ppre[i+d-1]};
            for(int t=0;t<d;++t){
                int x=a[i+t];v.left=max(v.left,lo[x]-t);v.right=min(v.right,hi[x]-t);
            }
            f[i]=f[i-1];
            if(i-v.left<=d && v.right-i<=d)continue;
            int score=f[max(0,i-d-1)]+(z?1024+rnd(4096):1);
            if(score>f[i])take[i]=1,f[i]=score;
        }
        auto &q=s.slots;
        q.clear();
        for(int i=last;i>0;){
            if(!take[i])--i;
            else q.push_back(p[i]),i-=d+1;
        }
        reverse(q.begin(),q.end());m=int(q.size());
        if(m<2)return false;
        for(int i=1;i<=m;++i)
            for(int h=0;h<d;++h)id[a[q[i-1].at+h]]=i;
        links.clear();
        for(int i=1;i<=m;++i){
            auto &v=q[i-1];
            for(int h=0;h<d;++h){
                int x=a[v.at+h];
                for(int y:pred[x])if(!id[y])v.left=max(v.left,s.pos[y]+1-h);
                for(int y:succ[x]){
                    if(!id[y])v.right=min(v.right,s.pos[y]-1-h);
                    else if(id[y]!=i)links.push_back({i,id[y]});
                }
            }
            l[i]=r[i]=i;
            while(l[i]>1&&q[l[i]-2].at>=v.left)--l[i];
            while(r[i]<m&&q[r[i]].at<=v.right)++r[i];
        }
        for(auto [x,y]:links)l[y]=max(l[y],l[x]+1);
        for(int i=int(links.size())-1;i>=0;--i){
            auto [x,y]=links[i];r[x]=min(r[x],r[y]-1);
        }
        double inv=1./max(1,best.quality);
        for(int i=1;i<=m;++i)for(int j=l[i];j<=r[i];++j){
            auto &x=q[i-1],&y=q[j-1];
            auto a=s.ports(x,y),b=s.ports(y,y);
            w[i][j]=(b.gain-a.gain)*inv+2e-6*(a.risk-b.risk)+s.linear2(x,y)*(.5/budget);
        }
        return true;
    }
    bool augment(State &p,int row){
        double dist[K];int prev[K],todo[K],used[K];
        int k=m,j=0;
        p.mate[0]=row;
        iota(todo,todo+m,1);
        fill(dist+1,dist+m+1,1e20);
        do{
            int x=p.mate[j],id=-1;
            double step=1e19;
            used[m-k]=j;
            for(int i=0;i<k;++i){
                int y=todo[i];
                if(l[x]<=y && y<=r[x]){
                    double v=w[x][y]-p.a[x]-p.b[y];
                    if(v<dist[y])dist[y]=v,prev[y]=j;
                }
                if(dist[y]<step || (dist[y]==step&&!p.mate[y]))
                    step=dist[y],id=i;
            }
            if(id<0)return false;
            for(int i=0;i<=m-k;++i){
                int v=used[i];p.a[p.mate[v]]+=step;p.b[v]-=step;
            }
            for(int i=0;i<k;++i)dist[todo[i]]-=step;
            j=todo[id];todo[id]=todo[--k];
        }while(p.mate[j]);
        while(j){
            p.mate[j]=p.mate[prev[j]];j=prev[j];
        }
        return true;
    }
    void visit(int d) {
        if(--cap<0 || elapsed()>=until)return;
        ++st.nodes;st.depth=max(st.depth,d);
        auto &p=stack[d];
        if(-p.b[0]>=high-1e-14)return;
        for(int j=1;j<=m;++j)loc[p.mate[j]]=j;
        int u=0,v=0,a=0,b=0;
        for(auto [x,y]:links)if(loc[x]-loc[y]>a-b)
            u=x,v=y,a=loc[x],b=loc[y];
        if(!u){
            ++st.feasible;
            high=-p.b[0];st.val=high;
            Route z=s.src;
            for(int j=1;j<=m;++j)
                copy_n(s.src.a.begin()+s.slots[p.mate[j]-1].at,s.d,z.a.begin()+s.slots[j-1].at);
            z.measure();
            if(z.cost<=budget && z.value()>bestValue && rescue13::valid(z)) {
                record(z);++st.wins;st.coupled+=d>0;
            }
            return;
        }
        if(d>=D)return;
        ++st.branches;
        int mid=(a+b)/2;
        // Children are overlapping, but each removes a different tight edge.
        for(int h=0;h<2 && cap>0;++h){
            int t=h?v:u,j=h?b:a;
            int &bound=h?l[t]:r[t],old=bound;
            bound=h?mid+1:mid-1;
            if(l[t]<=r[t]){
                auto &q=stack[d+1];q=p;
                q.mate[j]=0;
                if(augment(q,t))visit(d+1);
            }
            bound=old;
        }
    }
    Stats run(double end,int rounds=80,int nodes=192) {
        until=end;
        s.lpre[0]=s.ppre[0]=0;
        for(int z=0;z<rounds&&elapsed()<end;++z){
            ++st.rounds;
            if(!select(z))continue;
            auto &p=stack[0];p={};bool ok=true;
            for(int i=1;i<=m && ok;++i){
                ok=augment(p,i);
                if((i&15)==0&&elapsed()>=until)return st;
            }
            if(ok){
                cap=nodes;high=0;
                visit(0);
            }
        }
        return st;
    }
};
inline Stats run(double end,int rounds=80,int nodes=192){
    Solver g;
    return g.run(end,rounds,nodes);
}
}
