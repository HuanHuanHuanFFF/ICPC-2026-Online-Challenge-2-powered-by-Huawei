// Directed, fixed-out-root stem and cycle. H and its most recent feasible
// closure T are separate. H has n+2 arcs on n+1 vertices (0 is dummy).
// Relative to T, at most two tails have altered arcs in H. One or two
// ejections and one more closing tail therefore affect at most five rows.
namespace dr {
using defect::tab;
struct Counters{
    long long roots,steps,tries,connected,valid,wide,macros,moved,big;
    int length;
} cnt;
int banned[N][N],serial;
double fee[N][N];
struct Transfer{
    int from,to,old;
};
struct Chain {
    int root,tip,extra,changed;
    int out[N],incoming[N],old[N],initial[N],touch[N];
    int mark[N],ring[N],clock,net;
    double theta,sigma,weight,incumbent,peak;
    Route trial,next,chosen;
    int nextTip,nextChanged,nextNet,bestNet;
    Transfer one,two;
    int mode;
    // Extra arc root->extra in addition to out[root]. Whenever one of
    // these changes, the new adjacency is used in all subsequent tests.
    int &link(int x,int y){
        if(x==root&&extra==y)return extra;
        assert(out[x]==y);
        return out[x];
    }
    bool allowed(int x,int y)const{
        return x!=y&&out[x]!=y&&(x!=root||extra!=y)&&banned[x][y]!=serial;
    }
    void update(){
        for(int t=0;t<=n;++t){
            old[cur.a[t]]=cur.a[t+1];pos[cur.a[t]]=t;
        }
        refresh(1,n);
        for(int x=0;x<=n;++x)incoming[out[x]]=x;
        incoming[extra]=root;
    }
    inline int makeRows(int b,int rm,int q,const Transfer &a,const Transfer &c,int *xs,int *ys){
        int k=0;
        for(int x:{root,changed,a.from,c.from,b}){
            if(x<0)continue;
            int y=x==root?(extra==rm?out[x]:extra):x==b?rm:out[x];
            if(y==old[x])continue;
            int i=0;
            while(i<k&&x!=xs[i])++i;
            if(i==k)xs[k]=x,ys[k++]=y;
        }
        return k;
    }
    inline void rebuild(int k,int *xs,int *ys){
        for(int i=0;i<k;++i)touch[xs[i]]=ys[i];
        int x=0;
        for(int i=1;i<=n;++i)trial.a[i]=x=touch[x];
        for(int i=0;i<k;++i)touch[xs[i]]=old[xs[i]];
    }
    inline void close(int b,int rm,int q,const Transfer &a,const Transfer &c){
        if(b==root&&rm!=q)return;
        ++cnt.tries;
        int xs[5],ys[5];
        int k=makeRows(b,rm,q,a,c,xs,ys);
        if(k==2||k==1)return;
        ll dc=0;
        if(k==3){
            int p=pos[xs[0]],t=pos[xs[1]],r=pos[xs[2]];
            if(p>t)swap(p,t);
            if(t>r)swap(t,r);
            if(p>t)swap(p,t);
            int j=pos[xs[0]]==p?t:pos[xs[0]]==t?r:p;
            if(ys[0]!=cur.a[j+1])return;
            ++cnt.connected;
            if(!defect::lens::legal(p,t,r))return;
            dc=(sumLen[r]-sumLen[t])*(sumPrice[t]-sumPrice[p])
              -(sumLen[t]-sumLen[p])*(sumPrice[r]-sumPrice[t]);
        }else if(k){
            // Only macros may need a full walk (4- or 5-cut).
            int x=0;
            for(int i=0;i<k;++i)touch[xs[i]]=ys[i];
            ll prefix=0;
            bool ok=true;
            ++clock;
            for(int i=1;i<=n;++i){
                x=touch[x];
                if(!x||i<lo[x]||i>hi[x]){ok=false;break;}
                for(int y:pred[x])if(mark[y]!=clock){ok=false;break;}
                if(!ok)break;
                mark[x]=clock;
                dc+=prefix*price[x];prefix+=len[x];
            }
            ok=ok&&touch[x]==0;
            for(int i=0;i<k;++i)touch[xs[i]]=old[xs[i]];
            if(!ok)return;
            ++cnt.connected;
            dc+=fixedCost-cur.cost;
        }else ++cnt.connected;
        ++cnt.valid;
        int dg=0,dr=0,w=net;
        for(int i=0;i<k;++i){
            int x=xs[i],y=ys[i],z=old[x];
            dg+=edge[x][y].gain-edge[x][z].gain;
            dr+=edge[x][y].risk-edge[x][z].risk;
            w+=(initial[x]==z)-(initial[x]==y);
        }
        trial.quality=cur.quality+dg;
        trial.risk=cur.risk+dr;
        trial.cost=cur.cost+dc;
        if(w>=10&&trial.cost<=budget)++cnt.wide;
        double value=trial.value();
        double tilt=b==root?-fee[root][q]:fee[b][rm]-fee[root][rm]-fee[b][q];
        double rank=(value-incumbent)/edgeScale+weight*tilt
                    +sigma*globalSearch::gumbel[rnd(16384)];
        bool take=rank>peak;
        bool keep=trial.cost<=budget&&w&&value>chosen.value();
#ifndef DR_CHECK
        if(!keep&&!take)return;
#endif
        rebuild(k,xs,ys);
#ifdef DR_CHECK
        Route y=trial;y.measure();
        assert(y.quality==trial.quality&&y.risk==trial.risk&&y.cost==trial.cost);
        assert(rescue13::valid(y));
        int diff=0;
        for(int i=0;i<=n;++i)diff+=y.a[i+1]!=initial[y.a[i]];
        assert(diff==w);
#endif
        if(keep){chosen=trial;bestNet=w;record(trial);}
        if(take){
            peak=rank;next=trial;
            nextChanged=b;nextTip=q;nextNet=w;one=a;two=c;
        }
    }
    void inspect(int q,int x,int y,Transfer a,Transfer c={-1,-1,-1}){
        // Each invalid closure is rejected as a cycle cover or by constraints.
        close(x,out[root],q,a,c);close(x,extra,q,a,c);
        close(y,out[root],q,a,c);close(y,extra,q,a,c);
    }
    int run(int r,int t,double heat,int rule,int limit){
        ++cnt.roots;++serial;mode=rule;
        root=r;tip=t;extra=t;changed=r;
        theta=heat;sigma=mode==9?0:.03+.26*theta;
        net=bestNet=0;
        weight=mode==3?.70:1.;
        Route save=cur;
        incumbent=cur.value();
        chosen.quality=0;
        for(int i=0;i<=n;++i)out[cur.a[i]]=initial[cur.a[i]]=cur.a[i+1];
        int last=-1;
        for(int step=0;step<limit;++step){
            ++cnt.steps;
            update();
            copy_n(old,n+1,touch);
            int src[2],z=0;
            for(int i=0;i<=n;++i)if(out[i]==tip)src[z++]=i;
            if(extra==tip)src[z++]=root;
            assert(z==2);
            // If tip reaches its own cycle before root, exactly one incoming
            // arc is a bridge: it must be reattached to that same cycle.
            int x=tip,inner=-1;
            ++clock;
            while(x!=root){
                ring[x]=clock;
                if(out[x]==tip){inner=x;break;}
                x=out[x];
            }
            int cycle=clock;
            peak=-INF;
            for(int s:src){
                if(s==last&&mode!=4)continue;
                bool bridge=inner>=0&&s!=inner;
                bool macro=mode>=2&&(bridge||s==root||mode==5);
                auto offer=[&](int j){
                    if(j==tip||!allowed(s,j)||(bridge&&ring[j]!=cycle))return;
                    int k=incoming[j];
                    auto &ptr=link(s,tip);
                    ptr=j;
                    Transfer p={s,j,tip};
                    inspect(j,s,k,p);
                    if(macro&&k!=root&&k!=s){
                        for(int v:goodNext[k]){
                            if(v==tip||v==j||!allowed(k,v))continue;
                            out[k]=v;
                            inspect(v,k,incoming[v],p,{k,v,j});
                            out[k]=j;
                            break;
                        }
                    }
                    ptr=tip;
                };
                if(mode==6||mode==7){
                    int seen=0;
                    for(int j:goodNext[s]){offer(j);if(++seen==26)break;}
                    for(int j=max(0,pos[s]-11);j<=min(n,pos[s]+11);++j)offer(cur.a[j]);
                }else for(int j=0;j<=n;++j)offer(j);
            }
            if(peak< -2.2-heat&&mode!=9)break;
            if(peak<=-INF/2)break;
            auto accept=[&](Transfer p){
                banned[p.from][p.old]=serial;
                link(p.from,p.old)=p.to;
                last=p.from;
            };
            accept(one);
            if(two.from>=0){++cnt.macros;accept(two);}
            cur=next;changed=nextChanged;tip=nextTip;net=nextNet;
            cnt.length=max(cnt.length,net);
            if(mode!=9&&chosen.value()>incumbent+1e-8)break;
        }
        cur=save;
        if(bestNet&&(chosen.value()-incumbent)/edgeScale>=-heat*noise[rnd(16384)]){
            cur=chosen;++cnt.moved;cnt.big+=bestNet>=10;
            return bestNet;
        }
        return 0;
    }
};
Chain driver;
void setup(int mode){
    cnt={};
    defect::priceEdges(cur.quality);
    for(int i=0;i<=n;++i)for(int j=0;j<=n;++j)
        fee[i][j]=mode==9?-tab[i][j].value:mode==7?tab[i][j].credit:
                  min(7.,globalSearch::loss[i][j]/edgeScale);
}
void run(int mode,double until) {
    cur=best;setup(mode);
    double begin=elapsed();
    for(double tm=begin;tm<until;tm=elapsed()){
        int r=cur.a[defect::choose(1,n)];
        auto &v=goodNext[r];
        if(v.empty())continue;
        int t=v[rnd(min(7,int(v.size())))];
        pos[0]=0;
        int j=1;
        while(cur.a[j]!=r)++j;
        if(t==cur.a[j+1])continue;
        double heat=.31*exp(-2.3*(tm-begin)/(until-begin));
        driver.run(r,t,heat,mode,mode==6?34:20);
    }
}
} // namespace dr
