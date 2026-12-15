// Incremental postoptimizer for CF2291A. Input/solution IDs and slots are 1-based.
#pragma once
#include "base.hpp"

namespace blankf13 {

struct Beam {
    struct Child { M rem; float g, key; int last, par; };
    struct Link { int last, par; };
    vector<Child> tmp, cur;
    vector<Link> hist;
    int m, width;
    int job[K],lo[K],hi[K], deadlines[K][K+1], order[K][K], inorder[K][K];
    M pre[K], ready[K], due[K], succ[K];
    float inv[K][K], table[K][8][256], a[K][K], regret[K], take[K], tail[K+1];
    static constexpr float inf=1e7f;
    void hungarian() {
        // Square assignment: dummy row m precedes window, dummy column m follows.
        double u[K]={},v[K+1]={};
        int p[K+1],pr[K+1];
        int n=m+1;
        fill(p,p+n,-1);
        for(int i=0;i<n;++i){
            double mn[K];
            fill(mn,mn+n,1e20);
            int j=n;
            p[n]=i;
            M used=0;
            do{
                if(j<n) used|=bit(j);
                int t=p[j],k=-1;
                double x=1e25;
                for(int b=0;b<n;++b) if(!(used&bit(b))){
                    double w=a[t][b]-u[t]-v[b];
                    if(w<mn[b]) mn[b]=w,pr[b]=j;
                    if(mn[b]<x) x=mn[b],k=b;
                }
                u[i]+=x;
                for(int b=0;b<n;++b){
                    if(used&bit(b)) u[p[b]]+=x,v[b]-=x;
                    else mn[b]-=x;
                }
                j=k;
            }while(p[j]>=0);
            do{ p[j]=p[pr[j]];j=pr[j]; }while(j!=n);
        }
        for(int i=0;i<n;++i) for(int j=0;j<n;++j) a[i][j]-=float(u[i]+v[j]);
    }
    void prepare(const Problem &z,const int *seed,int begin,int step,const State &val,const Config &cfg) {
        const double D=max(1.,val.d*.001), cscale=D/z.budget;
        int start=seed[begin-step],end=seed[begin+step*m];
        for(int i=0;i<m;++i) job[i]=seed[begin+i*step],pre[i]=succ[i]=0;
        for(int j=0;j<m;++j){
            int b=job[j];
            lo[j]=max(0,step>0?z.l[b]-begin:begin-z.h[b]);
            hi[j]=min(m-1,step>0?z.h[b]-begin:begin-z.l[b]);
            for(int i=0;i<j;++i){
                int x=job[i];
                if(step>0?z.pre[b][x]:z.pre[x][b]){
                    pre[j]|=pre[i]|bit(i);
                    lo[j]=max(lo[j],lo[i]+1);
                }
            }
            lo[j]=max(lo[j],popcount(pre[j]));
        }
        for(int j=m-1;j>=0;--j){
            for(M u=pre[j];u;u&=u-1){
                int i=first(u);
                succ[i]|=bit(j);
                hi[i]=min(hi[i],hi[j]-1);
            }
            hi[j]=min(hi[j],m-1-popcount(succ[j]));
        }
        for(int t=0;t<m;++t){
            M avail=0,deadline=0;
            for(int i=0;i<m;++i){
                if(lo[i]<=t) avail|=bit(i);
                if(hi[i]<=t) deadline|=bit(i);
            }
            ready[t]=avail; due[t]=deadline;
        }
        for(int t=0;t<m;++t){
            int d=0;
            for(int j=t;j<m-1;++j) if((!j||due[j]!=due[j-1])&&popcount(due[j])>=j-t+1)
                deadlines[t][d++]=j;
            deadlines[t][d]=m;
        }
        for(int i=0;i<=m;++i){
            int x=i<m?job[i]:start;
            for(int j=0;j<=m;++j){
                int y=j<m?job[j]:end;
                int from=step>0?x:y,to=step>0?y:x;
                bool ok=i!=j && (i==m?lo[j]==0:j==m?hi[i]==m-1:
                         !(pre[i]&bit(j))&&!(succ[i]&pre[j])&&lo[i]<hi[j]&&hi[i]+1>=lo[j]);
                a[i][j]=ok?float(-.001*z.s[from][to]+2e-6*D*z.r[from][to]):inf;
                if(i<m&&j<m){
                    I diff=I(z.o[from])*z.p[to]-I(z.o[to])*z.p[from];
                    inv[i][j]=float(cscale*((cfg.flags&16)?(i>j?diff:I(0)):max(I(0),diff)));
                }
            }
        }
        if(cfg.flags & 1) hungarian();
        if(cfg.flags&32){
            float aout[K]={},ain[K]={};
            for(int i=0;i<=m;++i) aout[i]=ain[(i+1)%(m+1)]=a[i][(i+1)%(m+1)];
            float blend=cfg.flags&1?.72f:1.f;
            for(int i=0;i<=m;++i) for(int j=0;j<=m;++j)
                a[i][j]-=.5f*blend*(aout[i]+ain[j]);
        }
        if(cfg.flags & 6) for(int i=0;i<=m;++i){
            iota(order[i],order[i]+m+1,0);
            iota(inorder[i],inorder[i]+m+1,0);
            if(cfg.flags&2) sort(order[i],order[i]+m+1,[&](int x,int y){return a[i][x]<a[i][y];});
            if(cfg.flags&4) sort(inorder[i],inorder[i]+m+1,[&](int x,int y){return a[x][i]<a[y][i];});
        }
        for(int i=0;i<m;++i) for(int k=0;k*8<m;++k){
            int high=1<<min(8,m-8*k);
            float *tab=table[i][k]; tab[0]=0;
            for(int v=1;v<high;++v) tab[v]=tab[v&(v-1)]+inv[i][8*k+first(v)];
        }
        tail[m]=0;
        for(int i=m-1;i>=0;--i)
            tail[i]=tail[i+1]+a[i][i+1]+penalty(i,bit(m)-bit(i));
    }
    float penalty(int i,M rem) const {
        auto t=table[i];
        float w=t[0][rem&255]+t[1][rem>>8&255];
        if(m>16) w+=t[2][rem>>16&255]+t[3][rem>>24&255];
        if(m>32) w+=t[4][rem>>32&255]+t[5][rem>>40&255];
        if(m>48) w+=t[6][rem>>48&255]+t[7][rem>>56];
        return w;
    }
    int solve(const Problem &z,int *seed,int begin,int step,int len,State &val,const Config &cfg,
              Time until,Stats &stats) {
        m=len; width=cfg.width;
        prepare(z,seed,begin,step,val,cfg);
        if(tmp.size()<size_t(m*width)) tmp.resize(size_t(m)*width);
        if(cur.size()<size_t(width)) cur.resize(width);
        if(hist.size()<size_t(m*width)) hist.resize(size_t(m)*width);
        cur[0]={bit(m)-1,0,0,m,0};
        int live=1;
        int bestT=-1,bestJ=0,bestPar=0;
        float best=a[m][0]+tail[0]-1e-4f;
        for(int t=0;t<m;++t){
            if((t&3)==0&&Clock::now()>=until) return -1;
            int nc=0,keep=-1;
            M target=bit(m)-bit(t+1);
            for(int beginG=0,endG;beginG<live;beginG=endG){
                M rem=cur[beginG].rem;
                endG=beginG+1;
                while(endG<live&&cur[endG].rem==rem) ++endG;
                ++stats.groups;
                M can=rem&ready[t];
                for(int *it=deadlines[t];*it<m;++it){
                    int j=*it;
                    if(popcount(rem&due[j])>=j-t+1){can&=due[j];break;}
                }
                if(!can) continue;
                float rsum=0,csum=0;
                if(cfg.flags&2){
                    fill(regret,regret+m+1,0.f);
                    M cols=rem|bit(m);
                    for(M q=rem;q;q&=q-1){
                        int i=first(q),*it=order[i];
                        while(!(cols&bit(*it))) ++it;
                        int j=*it++;
                        while(!(cols&bit(*it))) ++it;
                        float w=a[i][j]; rsum+=w;regret[j]+=a[i][*it]-w;
                    }
                }
                if(cfg.flags&4){
                    for(M q=rem|bit(m);q;q&=q-1){
                        int j=first(q),*it=inorder[j];
                        while(!(rem&bit(*it))) ++it;
                        take[j]=a[*it][j]; csum+=take[j];
                    }
                }
                for(M q=can;q;q&=q-1){
                    int j=first(q);
                    if(pre[j]&rem) continue;
                    int par=beginG;
                    float g=cur[par].g+a[cur[par].last][j];
                    for(int k=beginG+1;k<endG;++k){
                        float cand=cur[k].g+a[cur[k].last][j];
                        if(cand<g) g=cand,par=k;
                    }
                    if(g>=inf/2) continue;
                    g+=penalty(j,rem);
                    float h=0;
                    if(cfg.flags&2) h+=rsum+regret[j];
                    if(cfg.flags&4) h+=csum-take[j];
                    if((cfg.flags&6)==6) h*=.5f;
                    M next=rem^bit(j);
                    int penaltyN=cfg.flags&128?popcount((next|bit(m))&~((next|bit(m))<<1))-1:popcount((bit(t+1)-1)&next);
                    float key=g+cfg.hscale*h+cfg.anchor*penaltyN;
                    if(!next) key=g+a[j][m];
                    if((cfg.flags&64)&&next==target){
                        float zf=g+a[j][t+1]+tail[t+1];
                        if(zf<best){
                            best=zf;bestT=t;bestJ=j;bestPar=par;
                        }
                        if(j==t) keep=nc;
                    }
                    tmp[nc++]={next,g,key,j,par};
                }
            }
            stats.children+=nc;
            if(!nc) return 0;
            live=min(t==m-1?1:width,nc);
            if(keep>=0&&t!=m-1) tmp[keep].key=-1e9f;
            if(live<nc) nth_element(tmp.begin(),tmp.begin()+live,tmp.begin()+nc,[](auto &x,auto &y){return x.key<y.key;});
            copy_n(tmp.begin(),live,cur.begin());
            sort(cur.begin(),cur.begin()+live,[](auto &x,auto &y){return x.rem<y.rem;});
            for(int i=0;i<live;++i) hist[t*width+i]={cur[i].last,cur[i].par};
        }
        ++stats.tried;
        int ans[N]; copy_n(seed,z.n+2,ans);
        int last=m,edges=0,disp=0;
        int top=m-1;
        if(bestT>=0){
            top=bestT; hist[top*width]={bestJ,bestPar};
            last=top+1;
            if(top<m-1) ++stats.saved;
        }
        for(int i=top,k=0;i>=0;--i){
            auto [j,p]=hist[width*i+k];k=p;
            ans[begin+step*i]=job[j];
            edges+=j+1!=last;last=j;disp=max(disp,abs(i-j));
        }
        edges+=last!=0;
        if(!edges){ ++stats.same; return 0; }
        auto cand=z.eval(ans);
        if(cand.c>z.budget||!z.valid(ans)){++stats.infeas;return 0;}
        double df=cand.f(z.budget)-val.f(z.budget);
        if(df<=1e-13){ stats.neg+=-df*val.d*.001; return 0; }
        if(cfg.verbose)
            fprintf(stderr,"accept %d..%d edges=%d maxdis=%d dC=%lld dD=%lld dR=%lld dF=%.9g\n",
                    begin,begin+step*(m-1),edges,disp,(long long)(cand.c-val.c),
                    (long long)(cand.d-val.d),(long long)(cand.r-val.r),df);
        copy_n(ans,z.n+2,seed);val=cand;
        ++stats.wins;stats.seams+=edges;stats.worst=max(stats.worst,edges);stats.longest=max(stats.longest,disp);
        return 1;
    }
};

inline Stats improve(const Problem &z,int *seed,Time until,Config cfg={}){
    State val=z.eval(seed);
    Stats stats;
    if(z.n<3) return stats;
    mt19937 rng(312831);
    auto b=new Beam();
    for(int pass=0;Clock::now()<until;++pass){
        int step=pass&1?-1:1;
        int len=min(cfg.len,z.n);
        int offset=pass==0?0:int(rng()%len);
        vector<int> starts;
        for(int l=1-offset;l<=z.n;l+=len){
            int j=clamp(l,1,z.n-len+1);
            if(starts.empty()||j!=starts.back()) starts.push_back(j);
        }
        shuffle(starts.begin(),starts.end(),rng);
        for(int l:starts){
            if(Clock::now()>=until) break;
            int ok=b->solve(z,seed,step==1?l:l+len-1,step,len,val,cfg,until,stats);
            if(ok<0) break;
        }
    }
    delete b;
    return stats;
}
} // namespace blankf13
