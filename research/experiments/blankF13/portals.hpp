#pragma once
#include "base.hpp"
#include <cstring>

namespace blankf13 {
// Sparse out-of-order buffer. Limit the number of simultaneously delayed jobs
// rather than their displacement. A prefix and the corresponding incumbent
// prefix may differ in at most 2*H jobs anywhere along the permutation.
struct Portals {
    static constexpr int H=16, L=24;
    struct Mask {
        M a[8]{};
        void flip(int i){ a[i>>6]^=bit(i&63); }
        bool test(int i)const{ return (a[i>>6]>>(i&63))&1; }
        bool intersects(const Mask &b)const{
            M x=0; for(int i=0;i<8;++i) x|=a[i]&b.a[i];
            return x!=0;
        }
    };
    struct Node { M hash; float g,key; int par; int16_t last,runs; };
    struct Link {int16_t j;uint16_t par;};
    struct Fwd {M hash;float g;int16_t last;uint16_t par;};
    const Problem &z;
    const int n;
    int *seed;
    Config cfg;
    Time until;
    State val;
    Stats stats;
    vector<Node> cur,next;
    vector<Link> hist;
    vector<Fwd> front;
    int counts[N]{};
    bool bridge=false,have=false;
    M total=0;
    I pairs=0;
    vector<Mask> rem,rem2;
    int step,width,Kout,cap;
    int job[N],lo[N],hi[N],po[N],pp[N],o[N],p[N],latest[N],np[N],list[N][L],stamp[N],seen[N]{},version=0;
    Mask pre[N];
    M id[N];
    float edge[N][N],shift[N][N],bonus[N],future[N][N];
    double mult;
    Portals(const Problem &x,int *a,Time end,Config c):z(x),n(z.n),seed(a),cfg(c),until(end),val(z.eval(a)){}
    void init(){
        mt19937_64 rnd(7712345);
        double den=max(1.,val.d*.001);mult=den/z.budget;
        total=0;
        job[0]=job[n+1]=0;
        po[0]=pp[0]=0;
        for(int j=1;j<=n;++j){
            id[step<0&&bridge?n+1-j:j]=rnd();
            total^=id[step<0&&bridge?n+1-j:j];pre[j]={};
            int u=job[j]=seed[step==1?j:n+1-j];
            o[j]=step==1?z.o[u]:z.p[u];p[j]=step==1?z.p[u]:z.o[u];
            lo[j]=step==1?z.l[u]:n+1-z.h[u];hi[j]=step==1?z.h[u]:n+1-z.l[u];
            po[j]=po[j-1]+o[j];pp[j]=pp[j-1]+p[j];
            latest[j]=0;
            for(int i=1;i<j;++i) if(step==1?z.pre[u][job[i]]:z.pre[job[i]][u]){
                pre[j].flip(i);lo[j]=max(lo[j],lo[i]+1);latest[j]=i;
            }
        }
        for(int j=n;j>=1;--j) for(int i=1;i<j;++i)
            if(pre[j].test(i)) hi[i]=min(hi[i],hi[j]-1);
        float base[N];
        auto cost=[&](int i,int j){
            if(step<0) swap(i,j);
            return float(2e-6*den*z.r[job[i]][job[j]]-.001*z.s[job[i]][job[j]]);
        };
        for(int i=0;i<=n;++i) base[i]=cost(i,i+1);
        for(int i=0;i<=n;++i) for(int j=1;j<=n+1;++j){
            edge[i][j]=cost(i,j)-.5f*(base[i]+base[j-1]);
            if(i==j||pre[i].test(j)) edge[i][j]=1e6f;
            if(i>=1&&j<=n) shift[i][j]=j<=i?0.f:float(mult*(I(o[j])*(pp[j-1]-pp[i-1])-I(p[j])*(po[j-1]-po[i-1])));
        }
        if(cfg.flags&1){
            int choices[N];
            for(int j=1;j<=n;++j){
                int nc=0;
                for(int k=1;k<=n;++k) if(k!=j&&k!=j+1&&lo[j]<hi[k]&&hi[j]+1>=lo[k]&&!pre[j].test(k))
                    choices[nc++]=k;
                int keep=min(18,nc);
                if(keep<nc) nth_element(choices,choices+keep,choices+nc,[&](int x,int y){return edge[j][x]<edge[j][y];});
                if(j!=n) choices[keep++]=j+1;
                for(int t=lo[j];t<=hi[j];++t){
                    if(t==n){future[t][j]=edge[j][n+1];continue;}
                    float cost=19;
                    for(int i=0;i<keep;++i){
                        int x=choices[i];
                        if(x>t&&lo[x]<=t+1&&(!(cfg.flags&16)||latest[x]<=t||latest[x]==j))
                            cost=min(cost,edge[j][x]+max(-6.f,shift[t+1][x]));
                    }
                    future[t][j]=max(cost,-19.f);
                }
            }
        }
        fill_n(stamp,n+1,0);
    }
    // Sum signed inversions crossing the prefix boundary. orig is the
    // incumbent's unissued suffix, r is the beam state's unissued set.
    float crossing(const Mask &r,const Mask &orig,int t) const {
        I dc=0,so=0,sp=0;
        for(int k=0;k<8;++k) for(M x=r.a[k]^orig.a[k];x;x&=x-1){
            int j=64*k+first(x);
            if(j<=t){
                // Other delayed tasks and far-early tasks handled below.
                dc+=I(po[t]-po[j])*p[j]-I(pp[t]-pp[j])*o[j];
                dc-=I(o[j])*sp-I(p[j])*so;
                so+=o[j];sp+=p[j];
            }else{
                dc+=I(o[j])*(pp[j-1]-pp[t]+sp)-I(p[j])*(po[j-1]-po[t]+so);
                so-=o[j];sp-=p[j];
            }
        }
        return float(dc*mult);
    }
    void propose(int last,int t){
        // A short list from each live row, biased toward high-quality
        // arcs and low estimated cost to bring the new job forward to t.
        if(stamp[last]==t) return;
        stamp[last]=t;
        float best[L+1];int *dst=list[last],k=0;
        for(int j=t;j<=n;++j){
            if(lo[j]>t||((cfg.flags&16)&&latest[j]>=t&&latest[j]!=last)) continue;
            float value=edge[last][j]+bonus[j];
            if(k==Kout&&value>=best[k-1]) continue;
            int b=min(k,Kout-1);
            while(b>0&&value<best[b-1]){ best[b]=best[b-1];dst[b]=dst[b-1];--b; }
            dst[b]=j;best[b]=value;
            if(k<Kout) ++k;
        }
        np[last]=k;
    }
    int pass(float bias,float lag){
        init();
        cur.resize(width);next.resize(size_t(width)*(Kout+H+4));hist.resize(size_t(n)*width);
        rem.resize(width);rem2.resize(width);
        if(bridge&&step>0){ front.resize(size_t(width)*n);fill_n(counts,n+1,0); }
        int frontId=-1;
        pairs=0;
        Mask orig{};
        for(int i=1;i<=n;++i) orig.flip(i);
        rem[0]=orig;
        cur[0]={0,0,0,0,0,0};
        int live=1,finish=0,last=0,par=0;
        float best=-1e-4f;
        for(int t=1;t<=n;++t){
            if(Clock::now()>=until) break;
            int nc=0,keep=-1;
            for(int j=t;j<=n;++j){
                float price=shift[t][j];
                bonus[j]=max(-12.f,price)*.8f+float(j-t)*.025f;
            }
            for(int i=0;i<live;++i) propose(cur[i].last,t);
            for(int start=0,end;start<live;start=end){
                end=start+1;
                // Sort by fingerprint, but choose a parent only from nodes
                // with exactly the same remainder. The cap relies on this.
                while(end<live&&cur[start].hash==cur[end].hash&&
                      !memcmp(rem[start].a,rem[end].a,sizeof rem[start].a)) ++end;
                ++stats.groups;
                auto &r=rem[start];
                int diff[2*H+1],so[2*H+1],sp[2*H+1],num=0,forced=0;
                so[0]=sp[0]=0;
                for(int k=0;k<8;++k) for(M x=orig.a[k]^r.a[k];x;x&=x-1){
                    int j=64*k+first(x);diff[num]=j;
                    int s=j<t?1:-1;
                    so[num+1]=so[num]+o[j]*s;sp[num+1]=sp[num]+p[j]*s;
                    if(s>0&&hi[j]<=t) forced=j;
                    ++num;
                }
                if(hi[t]==t&&r.test(t)) forced=t;
                int old=num/2,add=r.test(t);
                diff[num]=n+2;
                ++version;
                auto emit=[&](int j){
                    if(seen[j]==version) return;
                    seen[j]=version;
                    if(!r.test(j)||lo[j]>t||hi[j]<t||pre[j].intersects(r)) return;
                    int h=old+add-(j<=t);
                    if(h>cap) return;
                    int k=start;
                    float g=cur[start].g+edge[cur[start].last][j];
                    for(int i=start+1;i<end;++i){
                        float v=cur[i].g+edge[cur[i].last][j];
                        if(v<g) g=v,k=i;
                    }
                    int at=0;
                    while(diff[at]<j) ++at;
                    g+=shift[t][j]+float(mult*(I(o[j])*sp[at]-I(p[j])*so[at]));
                    M code=cur[start].hash^id[j];
                    if(h==0){
                        float f=g+edge[j][t+1];
                        if(f<best) best=f,finish=t,last=j,par=k,frontId=-1;
                        if(j==t) keep=nc;
                    }
                    int open=cur[start].runs+(j>1&&r.test(j-1));
                    int run=open-(j!=n&&!r.test(j+1));
                    float key=g+bias*open+lag*h;
                    if(cfg.flags&1) key+=.75f*future[t][j];
                    if(cfg.flags&2) key+=.45f*h*h;
                    next[nc++]={code,g,key,k,int16_t(j),int16_t(run)};
                };
                if(forced){ emit(forced);continue; }
                for(int j=0;j<old;++j) emit(diff[j]);
                emit(t);
                if(t<n) emit(t+1);
                for(int i=start;i<end;++i){
                    int x=cur[i].last;
                    if(x<n) emit(x+1);
                    for(int b=0;b<np[x];++b) emit(list[x][b]);
                }
            }
            stats.children+=nc;
            if(!nc) break;
            if(keep>=0) next[keep].key=-1e8f;
            live=min(width,nc);
            if(live<nc) nth_element(next.begin(),next.begin()+live,next.begin()+nc,[](auto &a,auto &b){return a.key<b.key;});
            copy_n(next.begin(),live,cur.begin());
            sort(cur.begin(),cur.begin()+live,[](auto &a,auto &b){return a.hash<b.hash;});
            for(int i=0;i<live;++i){
                auto x=cur[i];
                hist[width*(t-1)+i]={x.last,uint16_t(x.par)};
                rem2[i]=rem[x.par];rem2[i].flip(x.last);
            }
            orig.flip(t);rem.swap(rem2);
            if(bridge&&step>0){
                counts[t]=live;
                for(int i=0;i<live;++i) front[(t-1)*width+i]={cur[i].hash,cur[i].g,cur[i].last,uint16_t(cur[i].par)};
            }
            if(bridge&&step<0&&have&&t<n){
                int f=n-t;
                auto a=front.data()+(f-1)*width;
                for(int b=0,e;b<live;b=e){
                    e=b+1;while(e<live&&cur[e].hash==cur[b].hash) ++e;
                    M need=cur[b].hash^total;
                    auto p=lower_bound(a,a+counts[f],need,[](auto &x,M key){return x.hash<key;});
                    if(p==a+counts[f]||p->hash!=need) continue;
                    float dc=crossing(rem[b],orig,t);
                    for(;p<a+counts[f]&&p->hash==need;++p){
                        int v=n+1-p->last;
                        for(int i=b;i<e;++i){
                            ++pairs;
                            float cost=p->g+cur[i].g+edge[cur[i].last][v]-dc;
                            if(cost<best){
                                best=cost;frontId=int(p-a);
                                finish=t;last=cur[i].last;par=cur[i].par;
                            }
                        }
                    }
                }
            }
        }
        ++stats.tried;
        if(cfg.verbose&&bridge&&step<0&&have) fprintf(stderr,"portal pairs=%lld best=%g join=%d\n",(long long)pairs,best,frontId>=0);
        if(!finish) { ++stats.same;return 0; }
        int ans[N];copy_n(seed,n+2,ans);
        int edges=0,disp=0,edgeNext=finish+1;
        for(int t=finish;t>=1;--t){
            ans[step==1?t:n+1-t]=job[last];
            edges+=last+1!=edgeNext;edgeNext=last;
            disp=max(disp,abs(t-last));
            if(t>1){
                auto link=hist[width*(t-2)+par];
                par=link.par;last=link.j;
            }
        }
        edges+=edgeNext!=1;
        if(frontId>=0){
            for(int t=n-finish;t>=1;--t){
                auto x=front[(t-1)*width+frontId];
                frontId=x.par;ans[t]=seed[x.last];disp=max(disp,abs(t-x.last));
            }
            int successor[N];
            for(int i=0;i<=n;++i) successor[seed[i]]=seed[i+1];
            edges=0;
            for(int i=0;i<=n;++i) edges+=ans[i+1]!=successor[ans[i]];
        }
        auto v=z.eval(ans);
        if(v.c>z.budget||!z.valid(ans)){++stats.infeas;return 0;}
        double df=v.f(z.budget)-val.f(z.budget);
        if(df<=1e-13) return 0;
        if(cfg.verbose) fprintf(stderr,"portals w=%d side=%d alpha=%.2f lag=%.2f finish=%d E=%d D=%d dF=%g\n",
            width,step,bias,lag,finish,edges,disp,df);
        copy_n(ans,n+2,seed);val=v;
        ++stats.wins;stats.seams+=edges;stats.worst=max(stats.worst,edges);stats.longest=max(stats.longest,disp);
        return 1;
    }
    Stats run(){
        cap=(cfg.flags&4)?6:H;
        bridge=cfg.flags&2048;
        Kout=clamp(cfg.len,2,L);
        for(int i=0;Clock::now()<until;++i){
            step=i&1?-1:1;
            width=min(bridge?4000:8000,cfg.width*(1+i/2));
            float bias=cfg.anchor,lag=cfg.hscale;
            if(i%4>=2) bias*=.7f,lag*=.7f;
            int accepted=pass(bias,lag);
            have=bridge&&step>0&&!accepted;
        }
        return stats;
    }
};
inline Stats portals(const Problem &z,int *seed,Time end,Config c){
    auto p=new Portals(z,seed,end,c);auto s=p->run();delete p;return s;
}
}
