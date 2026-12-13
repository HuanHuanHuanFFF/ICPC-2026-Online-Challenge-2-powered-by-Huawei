#pragma once
#include "f13.hpp"
namespace blankf13 {
// Exact representation of interleavings of a small number of disjoint chains.
// The search is still heuristic: we keep only a beam and one label per key.
struct Chains {
    static constexpr int C=24;
    const Problem &z;
    const int n;
    int *seed;
    Time until;
    Config cfg;
    Stats stats;
    State val;
    int step,width,num,job[N],pos[N],cid[N],rank[N],start[C],len[C],shift[C],mask[C];
    int prev[N],nxt[N],costO[N],costP[N],lo[N],hi[N],a[C][N];
    float w[N][N],reg[N][N]{},seedReg[N];
    int nextJob(int j)const{ return nxt[j]; }
    M code[N];
    struct Node {M id;float g,key;int par;int16_t last,opened;};
    struct Link {int16_t last;uint16_t par;};
    vector<Node> tmp,cur;
    vector<Link> hist;
    Chains(const Problem &z,int *p,Time end,Config cfg):
        z(z),n(z.n),seed(p),until(end),cfg(cfg),val(z.eval(p)){}
    bool parse(){
        fill_n(prev,n+1,0);fill_n(nxt,n+1,0);
        job[0]=job[n+1]=0;
        for(int t=1;t<=n;++t){
            int u=job[t]=seed[step==1?t:n+1-t];pos[u]=t;
            costO[u]=step==1?z.o[u]:z.p[u];costP[u]=step==1?z.p[u]:z.o[u];
            lo[u]=step==1?z.l[u]:n+1-z.h[u];hi[u]=step==1?z.h[u]:n+1-z.l[u];
            for(int s=t-1;s>=1;--s){
                int v=job[s];
                if(step==1?z.pre[u][v]:z.pre[v][u]){
                    if(!prev[u]){
                        if(nxt[v]) return false;
                        nxt[v]=u;prev[u]=v;
                    }else{
                        int k=prev[u];
                        while(k&&k!=v) k=prev[k];
                        if(!k) return false;
                    }
                }
            }
        }
        int used=0;num=0;
        for(int t=1;t<=n;++t) if(!prev[job[t]]){
            if(num==C) return false;
            int c=num++,k=0;start[c]=job[t];
            for(int u=start[c];u;u=nxt[u]){
                cid[u]=c;rank[u]=k;
                a[c][k++]=u;
            }
            a[c][k]=0;len[c]=k;
            int digits=int(bit_width(unsigned(k)));
            shift[c]=used;mask[c]=(1<<digits)-1;
            used+=digits;
            if(used>64) return false;
            for(int i=k-2;i>=0;--i) hi[a[c][i]]=min(hi[a[c][i]],hi[a[c][i+1]]-1);
        }
        return num>1;
    }
    void prepare(float lb,float price){
        const double d=max(1.,val.d*.001),c=d/z.budget;
        // For any two chains A,B, f(i,j) is the cheapest cost of cross
        // pairs if only suffixes A[i:] and B[j:] remain. Each extension
        // can charge the nonnegative slack of this exact two-chain DP.
        for(int x=0;x<num;++x) for(int y=0;y<num;++y) if(x!=y){
            I dp[N]{},pB[N]{},pA=0;
            for(int j=len[y]-1;j>=0;--j) pB[j]=pB[j+1]+costP[a[y][j]];
            for(int i=len[x]-1;i>=0;--i){
                int u=a[x][i];
                pA+=costP[u];
                I rev=0;
                for(int j=len[y]-1;j>=0;--j){
                    int v=a[y][j];
                    I ux=costO[u]*pB[j]+dp[j],vy=costO[v]*pA+dp[j+1];
                    dp[j]=min(ux,vy);
                    if(pos[v]<pos[u]) rev+=I(costO[u])*costP[v]-I(costO[v])*costP[u];
                    reg[u][v]=float(c*(lb*double(ux-dp[j])+(1.-lb)*rev));
                }
            }
        }
        auto edge=[&](int i,int j){
            if(step<0) swap(i,j);
            return float(d*2e-6*z.r[i][j]-.001*z.s[i][j]);
        };
        float orig[N];
        for(int t=0;t<=n;++t) orig[t]=edge(job[t],job[t+1]);
        for(int i=0;i<=n;++i) for(int j=1;j<=n+1;++j)
            w[job[i]][job[j]]=edge(job[i],job[j])-.5f*price*(orig[i]+orig[j-1]);
        code[0]=0;seedReg[0]=0;
        int heads[C];copy_n(start,num,heads);
        for(int t=1;t<=n;++t){
            int u=job[t];
            float r=seedReg[t-1]+w[job[t-1]][u];
            for(int k=0;k<num;++k) r+=reg[u][heads[k]];
            seedReg[t]=r;
            code[t]=code[t-1]+bit(shift[cid[u]]);
            heads[cid[u]]=nxt[u];
        }
    }
    int pass(float lb,float bias,float look,float price){
        prepare(lb,price);
        if(tmp.size()<size_t(width*num)) tmp.resize(size_t(width)*num);
        if(cur.size()<size_t(width)) cur.resize(width);
        if(hist.size()<size_t(width*n)) hist.resize(size_t(width)*n);
        int live=1;cur[0]={0,0,0,0,0,0};
        float best=-1e-3f;
        int finish=0,last=0,par=0;
        for(int t=1;t<=n;++t){
            if(Clock::now()>=until) break;
            int nc=0,keep=-1;
            for(int first=0,end;first<live;first=end){
                ++stats.groups;
                M id=cur[first].id;
                end=first+1;
                while(end<live&&cur[end].id==id) ++end;
                int taken[C],head[C],forced=0;
                for(int k=0;k<num;++k){
                    int q=taken[k]=int(id>>shift[k])&mask[k];
                    head[k]=a[k][q];
                    if(head[k]&&hi[head[k]]<=t) forced=head[k];
                }
                auto todo=[&](int v){return taken[cid[v]]<=rank[v];};
                for(int k=0;k<num;++k){
                    int u=head[k];
                    if(!u||lo[u]>t||(forced&&forced!=u)||hi[u]<t) continue;
                    float g=cur[first].g+w[cur[first].last][u];
                    int p=first;
                    for(int h=first+1;h<end;++h){
                        float f=cur[h].g+w[cur[h].last][u];
                        if(f<g) g=f,p=h;
                    }
                    float extra=0,bestNext=1000;
                    for(int j=0;j<num;++j){
                        extra+=reg[u][head[j]];
                        int v=j==k?nxt[u]:head[j];
                        if(v) bestNext=min(bestNext,w[u][v]);
                    }
                    g+=extra;
                    M next=id+bit(shift[k]);
                    if(next==code[t]){
                        float score=g-seedReg[t]+w[u][job[t+1]]-w[job[t]][job[t+1]];
                        if(score<best) best=score,finish=t,last=u,par=p;
                        if(u==job[t]) keep=nc;
                    }
                    int open=cur[first].opened+(pos[u]!=1&&todo(job[pos[u]-1]));
                    int runs=open-(pos[u]!=n&&!todo(job[pos[u]+1]));
                    float key=g+bias*open+look*bestNext;
                    tmp[nc++]={next,g,key,p,int16_t(u),int16_t(runs)};
                }
            }
            stats.children+=nc;
            if(!nc) break;
            if(keep>=0) tmp[keep].key=-1e8f;
            live=min(width,nc);
            if(live<nc) nth_element(tmp.begin(),tmp.begin()+live,tmp.begin()+nc,[](auto &x,auto &y){return x.key<y.key;});
            copy_n(tmp.begin(),live,cur.begin());
            sort(cur.begin(),cur.begin()+live,[](auto &x,auto &y){return x.id<y.id;});
            for(int i=0;i<live;++i) hist[width*(t-1)+i]={cur[i].last,uint16_t(cur[i].par)};
        }
        ++stats.tried;
        if(!finish) return 0;
        int ans[N];copy_n(seed,n+2,ans);
        int edges=0,disp=0,next=finish+1;
        for(int t=finish;t>=1;--t){
            ans[step>0?t:n+1-t]=last;
            edges+=next!=pos[last]+1;
            disp=max(disp,abs(t-pos[last]));next=pos[last];
            if(t>1){
                auto x=hist[(t-2)*width+par];
                par=x.par; last=x.last;
            }
        }
        edges+=next!=1;
        auto v=z.eval(ans);
        if(v.c>z.budget||!z.valid(ans)){ ++stats.infeas;return 0; }
        double df=v.f(z.budget)-val.f(z.budget);
        if(df<=1e-13) return 0;
        if(cfg.verbose) fprintf(stderr,"chain k=%d w=%d direction=%d beta=%.2f theta=%.1f t=%d E=%d D=%d dF=%g\n",
                         num,width,step,lb,bias,finish,edges,disp,df);
        copy_n(ans,n+2,seed);val=v;
        ++stats.wins;stats.worst=max(stats.worst,edges);stats.longest=max(stats.longest,disp);stats.seams+=edges;
        return 1;
    }
    Stats run(){
        for(int idx=0;Clock::now()<until;++idx){
            step=idx&1?-1:1;
            if(!parse()) break;
            width=cfg.width;
            float lb=cfg.hscale,bias=cfg.anchor,look=(cfg.flags&1)?.65f:0.f,price=1;
            if(idx>1){
                width=min(12000,cfg.width*(1+idx/2));
                if(idx%4>=2) bias*=.55f,lb=1-lb;
                else bias*=1.5f,look=0;
            }
            pass(lb,bias,look,price);
        }
        return stats;
    }
};
inline Stats chains(const Problem &z,int *seed,Time end,Config cfg){
    auto p=new Chains(z,seed,end,cfg);auto r=p->run();delete p;return r;
}
}
