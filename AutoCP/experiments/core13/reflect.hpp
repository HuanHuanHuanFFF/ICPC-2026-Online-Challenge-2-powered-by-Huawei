// Two different integral projections of a real task/position matrix:
//   X places each chain exactly once but tolerates collisions across chains.
//   W is a complete layered walk but can visit a task several times.
// An improvement threshold is enforced on a cost/quality tangent, never used
// as an optimality certificate. Only evaluate complete feasible permutations.
namespace reflect13 {
constexpr int D=12;
struct Walk {
    int x[N];
    double h,u;
};
struct Link{int x;float worth;};
struct Solver {
    double z[N][N],field[N][N];
    double penalty[N][N],scale,offset,goal;
    int xslot[N],refPos[N];
    int back[N][N];
    Link from[N][D+1];
    int degree[N];
    Route initial;
    int rounds,passes,met,conflicts,legal,derived,updates;
    double topWalk,topDecoded;
    void init(const Route &s,double bias){
        initial=s;
        scale=max(1.e-12,edgeScale);
        rounds=passes=met=conflicts=legal=derived=updates=0;
        topWalk=topDecoded=-INF;
        for(int i=1;i<=n;++i){
            int x=s.a[i];
            refPos[x]=i;
            for(int t=1;t<=n;++t)z[x][t]=(t==i?bias:0);
            degree[x]=0;
            if(i>1)from[x][degree[x]++].x=s.a[i-1];
            for(int y:goodPrev[x]){
                if(y==s.a[i-1])continue;
                from[x][degree[x]++].x=y;
                if(degree[x]>=D)break;
            }
            for(int y:succ[x])penalty[x][y]=0;
        }
    }
    void chainProject(){
        double f[N],g[N];
        for(const auto &chain:chainPath::chains){
            fill_n(f,n+1,0.);
            for(int x:chain){
                double top=-INF;
                int last=-1;
                g[0]=-INF;
                for(int t=1;t<=n;++t){
                    if(f[t-1]>top)top=f[t-1],last=t-1;
                    g[t]=t<lo[x]||t>hi[x]?-INF:top+z[x][t];
                    back[x][t]=last;
                }
                copy_n(g,n+1,f);
            }
            int at=int(max_element(f+1,f+n+1)-f);
            assert(f[at]>-INF/2);
            for(auto j=chain.rbegin();j!=chain.rend();++j){
                xslot[*j]=at;
                at=back[*j][at];
            }
        }
    }
    // Half charge for simultaneous slots. The aggregate internal charge
    // of a chain never changes. Integers store twice the cross charges.
    void buildField(bool audit=false){
        ll size[N]{},tax[N]{},all=0;
        ll cross=0,inside=fixedCost;
        for(int x=1;x<=n;++x){
            int t=xslot[x];
            size[t]+=len[x];tax[t]+=price[x];all+=price[x];
        }
        double slope[N]{},viol=0;
        for(int x=1;x<=n;++x){
            for(int y:succ[x])if(chainPath::owner[x]!=chainPath::owner[y]){
                int diff=xslot[x]+1-xslot[y];
                auto &p=penalty[x][y];
                p=max(0.,p+.035*diff/n);
                slope[x]-=p;slope[y]+=p;
                viol+=p*max(0,diff);
            }
        }
        for(const auto &c:chainPath::chains){
            ll own=0,pt=all;
            for(int x:c){
                size[xslot[x]]-=len[x];tax[xslot[x]]-=price[x];pt-=price[x];
                inside+=own*price[x];own+=len[x];
            }
            ll left=0,right=pt;
            ll pre[N],post[N];
            for(int t=1;t<=n;++t){
                pre[t]=2*left+size[t];post[t]=2*right-tax[t];
                left+=size[t];right-=tax[t];
            }
            for(int x:c){
                int i=xslot[x];
                ll ref=price[x]*pre[i]+len[x]*post[i];
                cross+=ref;
                for(int t=lo[x];t<=hi[x];++t){
                    ll g=price[x]*pre[t]+len[x]*post[t];
                    field[x][t]=.5*(ref-g)/(scale*budget)+slope[x]*(t-i);
                }
            }
            for(int x:c){
                size[xslot[x]]+=len[x];tax[xslot[x]]+=price[x];
            }
        }
        double actual=inside+.25*cross;
        if(audit)assert(actual==initial.cost);
        double q=1./(scale*max(1,best.quality));
        for(int y=1;y<=n;++y)for(int j=0;j<degree[y];++j){
            Link &e=from[y][j];
            e.worth=float(edge[e.x][y].gain*q-edge[e.x][y].risk*(2.e-6/scale));
        }
        offset=(best.cost-actual)/(scale*budget)-viol
            -(best.quality-qsum)*q+best.risk*(2.e-6/scale);
        goal=.012;
    }
    Walk route(double h,double u,bool reflect){
        ++passes;
        double a[N],b[N];
        fill_n(a,n+1,-INF);
        int end=0;
        for(int t=1;t<=n;++t){
            for(int y=1;y<=n;++y){
                if(t<lo[y]||t>hi[y]){b[y]=-INF;continue;}
                double top=t==1?0:-INF;
                int prev=0;
                if(t!=1)for(int j=0;j<degree[y];++j){
                    Link e=from[y][j];
                    double val=a[e.x]+u*e.worth;
                    if(val>top)top=val,prev=e.x;
                }
                double bonus=reflect?2*(t==xslot[y])-z[y][t]:double(t==xslot[y]);
                b[y]=top+h*bonus+u*field[y][t];
                back[t][y]=prev;
            }
            copy_n(b+1,n,a+1);
        }
        end=int(max_element(a+1,a+n+1)-a);
        assert(a[end]>-INF/2);
        Walk w{};
        w.u=offset;
        for(int t=n;t>=1;--t){
            assert(end>0);
            w.x[t]=end;
            int p=back[t][end];
            w.h+=reflect?2*(t==xslot[end])-z[end][t]:double(t==xslot[end]);
            w.u+=field[end][t];
            if(t>1)for(int j=0;j<degree[end];++j)if(from[end][j].x==p){
                w.u+=from[end][j].worth;break;
            }
            end=p;
        }
        return w;
    }
    void check(const Route &s,bool decoded){
        if(!rescue13::valid(s))return;
        Route r=s;r.measure();
        if(r.cost>budget)return;
        if(decoded)++derived,topDecoded=max(topDecoded,r.value());
        else ++legal,topWalk=max(topWalk,r.value());
        updates+=r.value()>bestValue;record(r);
    }
    void decode(const Walk &w){
        int last[N]{},ct[N]{},cnt[N]{},deg[N];
        for(int i=1;i<=n;++i)last[w.x[i]]+=i,++ct[w.x[i]];
        for(int x=1;x<=n;++x)++cnt[hi[x]],deg[x]=int(pred[x].size());
        Route s;
        for(int t=1;t<=n;++t){
            int cap=t,num=cnt[cap];
            while(cap<n&&num<cap-t+1)num+=cnt[++cap];
            double bestKey=INF;
            int pick=-1;
            for(int x=1;x<=n;++x)if(!deg[x]&&lo[x]<=t&&hi[x]<=cap){
                double desired=(xslot[x]+last[x])/double(1+ct[x]);
                double key=.74*desired+.26*refPos[x]-2.*(w.x[t]==x);
                if(key<bestKey)bestKey=key,pick=x;
            }
            if(pick<0)return;
            s.a[t]=pick;
            --cnt[hi[pick]];deg[pick]=-1;
            for(int x:succ[pick])--deg[x];
        }
        check(s,true);
    }
    void run(double until,int mode){
        bool reflect=mode!=0;
        init(best,mode==2?.16:1.);
        for(int x=1;x<=n;++x)xslot[x]=refPos[x];
        buildField(true);
        while(elapsed()<until){
            ++rounds;
            chainProject();buildField();
            Route x,w;
            for(int i=1;i<=n;++i)x.a[xslot[i]]=i;
            check(x,false);
            Walk v=route(1,0,reflect);
            if(v.u<=goal){
                Walk bestU=route(0,1,reflect);
                if(bestU.u<=goal){
                    ++conflicts;
                    v=bestU;
                }else{
                    double kappa=(max(0.,v.h-bestU.h)+.0001)/(bestU.u-goal);
                    v=route(1,kappa,reflect);
                    assert(v.u>goal-.00005);
                }
            }
            met+=v.u>goal;
            for(int t=1;t<=n;++t){
                int y=v.x[t];
                w.a[t]=y;
                // W may repeat or omit an ID: subtract X exactly once per
                // task, rather than once for every occurrence in the walk.
                if(reflect){z[y][t]+=1;z[t][xslot[t]]-=1;}
            }
            if(!reflect)for(int t=1;t<=n;++t){
                fill_n(z[t]+1,n,0.);
            }
            if(!reflect)for(int t=1;t<=n;++t)z[w.a[t]][t]=1.;
            check(w,false);decode(v);
        }
    }
};
static Solver solver;
}
