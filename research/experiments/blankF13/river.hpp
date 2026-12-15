#pragma once
#include "base.hpp"

// No fixed outer cuts: a band travels across the entire permutation. One
// 64-bit mask records holes on the left and unissued jobs on the right.
namespace blankf13 {
struct River {
    const Problem &z;
    const int n;
    int *seed;
    Time until;
    Config cfg;
    Stats stats;
    State val;
    int job[N],lo[N],hi[N],order[N],rad,width,step;
    M pre[N];
    float w[N][N],tab[N][8][256],out[N],in[N],tail[N];
    struct Child { M rem; float g,key; int last,par; };
    struct Link { int16_t j; uint16_t par; };
    struct Forward { M rem;float g;int16_t last;uint16_t par; };
    vector<Child> cur,temp;
    vector<Link> hist;
    vector<Forward> front;
    int counts[N]{};
    bool bridge=false,have=false;
    I matches=0;
    static constexpr float Inf=1e6f;
    River(const Problem &z,int *p,Time end,Config c):z(z),n(z.n),seed(p),until(end),cfg(c),val(z.eval(p)) {}

    void init(){
        const double den=max(1.,val.d*.001),price=den/z.budget;
        job[0]=job[n+1]=0;
        for(int t=1;t<=n;++t){
            int j=job[t]=seed[step==1?t:n+1-t];
            lo[t]=max(step>0?z.l[j]:n+1-z.h[j],t-rad);
            hi[t]=min(step>0?z.h[j]:n+1-z.l[j],t+rad);
            order[j]=t;
            pre[t]=0;
            for(int k=max(1,t-2*rad);k<t;++k) if(step>0?z.pre[j][job[k]]:z.pre[job[k]][j]){
                pre[t]|=bit(64-t+k);
                lo[t]=max(lo[t],lo[k]+1);
            }
        }
        for(int j=n;j>=1;--j) for(M q=pre[j];q;q&=q-1){
            int i=j+first(q)-64;
            hi[i]=min(hi[i],hi[j]-1);
        }
        auto loss=[&](int a,int b)->float{
            if(step<0) swap(a,b);
            return float(2e-6*den*z.r[a][b]-.001*z.s[a][b]);
        };
        float base[N];
        for(int i=0;i<=n;++i) base[i]=loss(job[i],job[i+1]);
        for(int i=0;i<=n;++i){
            for(int j=max(1,i-2*rad+1);j<=min(n+1,i+2*rad+1);++j){
                bool ok=i!=j &&
                    (i==0?lo[j]==1:j==n+1?hi[i]==n:lo[i]<hi[j]&&hi[i]+1>=lo[j]);
                w[i][j]=ok?loss(job[i],job[j])-.5f*(base[i]+base[j-1]):Inf;
            }
        }
        for(int j=1;j<=n;++j){
            float p[64]{};
            for(int i=max(1,j-2*rad);i<j;++i){
                int a=job[j],b=job[i];
                p[64-j+i]=float(step*price*(I(z.o[a])*z.p[b]-I(z.p[a])*z.o[b]));
            }
            for(int k=0;k<8;++k){
                float *t=tab[j][k];
                t[0]=0;
                for(int a=1;a<256;++a) t[a]=t[a&(a-1)]+p[k*8+first(a)];
            }
        }
        if(cfg.flags&1){
            // Approximate dual scaling: repeatedly balance row and column minima.
            for(int round=0;round<4;++round){
                for(int i=0;i<=n;++i){
                    int l=max(1,i-2*rad+1),h=min(n+1,i+2*rad+1);
                    float r=Inf;
                    for(int j=l;j<=h;++j) r=min(r,w[i][j]);
                    for(int j=l;j<=h;++j) w[i][j]-=.65f*r;
                }
                for(int j=1;j<=n+1;++j){
                    int l=max(0,j-2*rad-1),h=min(n,j+2*rad-1);
                    float r=Inf;
                    for(int i=l;i<=h;++i) r=min(r,w[i][j]);
                    for(int i=l;i<=h;++i) w[i][j]-=.65f*r;
                }
            }
        }
        tail[n+1]=0;
        for(int i=n;i>=0;--i) tail[i]=tail[i+1]+w[i][i+1];
        if(cfg.flags&2){
            for(int i=0;i<=n;++i){
                int l=max(1,i-2*rad+1),h=min(n+1,i+2*rad+1);
                out[i]=40;
                for(int j=l;j<=h;++j) if(j!=i+1) out[i]=min(out[i],w[i][j]);
            }
            for(int j=1;j<=n+1;++j){
                int l=max(0,j-2*rad-1),h=min(n,j+2*rad-1);
                in[j]=40;
                for(int i=l;i<=h;++i) if(i+1!=j) in[j]=min(in[j],w[i][j]);
            }
        }
    }
    inline float pen(int j,M mask) const {
        if(!mask) return 0;
        auto t=tab[j];
        float z=t[7][mask>>56]+t[6][mask>>48&255]+t[5][mask>>40&255]+t[4][mask>>32&255];
        if(rad>16) z+=t[3][mask>>24&255]+t[2][mask>>16&255]+t[1][mask>>8&255]+t[0][mask&255];
        return z;
    }
    static M reverse(M x){
        x=byteswap(x);
        x=((x>>4)&0x0f0f0f0f0f0f0f0fULL)|((x&0x0f0f0f0f0f0f0f0fULL)<<4);
        x=((x>>2)&0x3333333333333333ULL)|((x&0x3333333333333333ULL)<<2);
        return ((x>>1)&0x5555555555555555ULL)|((x&0x5555555555555555ULL)<<1);
    }
    // Forward and backward have both charged the inversion pairs crossing
    // this split. Subtract one copy when stitching two complementary masks.
    float crossing(M rem,M valid,int t) const {
        I so=0,sp=0,cost=0;
        for(M q=valid;q;q&=q-1){
            int b=first(q),u=job[t+1-rad+b];
            if(rem&bit(b)) so+=z.o[u],sp+=z.p[u];
            else cost+=I(z.o[u])*sp-I(z.p[u])*so;
        }
        return float((max(1.,val.d*.001)*step/z.budget)*cost);
    }
    int pass(float bias){
        init();
        if(temp.size()<size_t(width*(2*rad+1))) temp.resize(size_t(width)*(2*rad+1));
        if(cur.size()<size_t(width)) cur.resize(width);
        if(hist.size()<size_t(n*width)) hist.resize(size_t(n)*width);
        if(bridge&&step==1){
            if(front.size()<size_t(n*width)) front.resize(size_t(n)*width);
            fill_n(counts,n+1,0);
        }
        M orig=(bit(min(rad+1,n))-1)<<rad;
        cur[0]={orig,0,0,0,0};int live=1;
        float best=tail[0]-1e-4f;
        int finish=0,last=0,par=0,frontId=-1;
        matches=0;
        for(int t=1;t<=n;++t){
            if(Clock::now()>=until) break;
            int left=t-rad,right=min(n,t+rad),nc=0,keep=-1;
            M enter=t+rad<n?bit(rad*2):0;
            M target=(orig^bit(rad))>>1|enter;
            M ready=0,preMask[K]{},dead[K]{},due[K];
            int deadline[K+1],nd=0;
            for(int j=max(1,left);j<=right;++j){
                int b=j-left;
                if(lo[j]<=t) ready|=bit(b);
                preMask[b]=b?pre[j]>>(64-b):0;
                if(hi[j]<=right) dead[max(0,hi[j]-t)]|=bit(b);
            }
            M closed=0;
            for(int j=0;j<=right-t;++j) if(dead[j]){
                closed|=dead[j];
                if(popcount(closed)>=j+1) deadline[nd]=j+1,due[nd++]=closed;
            }
            for(int beg=0,after;beg<live;beg=after){
                M rem=cur[beg].rem;
                after=beg+1;
                while(after<live&&cur[after].rem==rem) ++after;
                ++stats.groups;
                M can=rem&ready;
                for(int d=0;d<nd;++d) if(popcount(rem&due[d])>=deadline[d]){
                    can&=due[d]; break;
                }
                // Each missing old arc exposes one incoming and one outgoing half.
                M set=rem|bit(right-left+1);
                int unserved=popcount(set&~(set<<1))-1;
                float heuristic=0;
                if(cfg.flags&2){
                    for(M q=rem&~(set>>1);q;q&=q-1){
                        int i=left+first(q);
                        heuristic+=out[i]-.5f*w[i][i+1];
                    }
                    for(M q=set&~(set<<1);q;q&=q-1){
                        int j=left+first(q);
                        heuristic+=in[j]-.5f*w[j-1][j];
                    }
                }
                for(M q=can;q;q&=q-1){
                    int b=first(q),j=left+b;
                    if(preMask[b]&rem) continue;
                    float g=cur[beg].g+w[cur[beg].last][j];
                    int k=beg;
                    for(int h=beg+1;h<after;++h){
                        float v=cur[h].g+w[cur[h].last][j];
                        if(v<g) g=v,k=h;
                    }
                    if(g>Inf/2) continue;
                    M next=(rem^bit(b))>>1|enter;
                    g+=pen(j,b?rem<<(64-b):0);
                    if(next==target){
                        float score=g+w[j][t+1]+tail[t+1];
                        if(score<best) best=score,finish=t,last=j,par=k,frontId=-1;
                        if(j==t) keep=nc;
                    }
                    int extra=b&&((rem>>(b-1))&1);
                    float h=0;
                    if(cfg.flags&2){
                        h=heuristic+(extra?out[j-1]-.5f*w[j-1][j]:-in[j]+.5f*w[j-1][j]);
                        h*=.5f*cfg.hscale;
                    }
                    float key=g+h+bias*(unserved+extra);
                    if(cfg.flags&4) key+=cfg.hscale*popcount(next&(bit(rad)-1));
                    temp[nc++]={next,g,key,j,k};
                }
            }
            stats.children+=nc;
            if(!nc) break;
            if(keep>=0) temp[keep].key=-Inf;
            live=min(nc,width);
            if(live<nc) nth_element(temp.begin(),temp.begin()+live,temp.begin()+nc,[](auto &a,auto &b){return a.key<b.key;});
            copy_n(temp.begin(),live,cur.begin());
            sort(cur.begin(),cur.begin()+live,[](auto &a,auto &b){return a.rem<b.rem;});
            for(int i=0;i<live;++i) hist[(t-1)*width+i]={int16_t(cur[i].last),uint16_t(cur[i].par)};
            if(bridge&&step==1){
                counts[t]=live;
                for(int i=0;i<live;++i) front[(t-1)*width+i]={cur[i].rem,cur[i].g,int16_t(cur[i].last),uint16_t(cur[i].par)};
            }
            if(bridge&&step<0&&have&&t<n){
                int f=n-t;
                M valid=bit(min(2*rad,n+rad-t))-bit(max(0,rad-t));
                M full=reverse(valid)>>(64-2*rad);
                if(f+1+rad<=n) full|=bit(2*rad);
                auto a=front.data()+(f-1)*width;
                for(int b=0,e;b<live;b=e){
                    M mask=cur[b].rem;
                    e=b+1;while(e<live&&cur[e].rem==mask) ++e;
                    M need=full^(reverse(mask)>>(64-2*rad));
                    auto p=lower_bound(a,a+counts[f],need,[](auto &x,M key){return x.rem<key;});
                    if(p==a+counts[f]||p->rem!=need) continue;
                    float adjust=crossing(mask,valid,t);
                    for(;p<a+counts[f]&&p->rem==need;++p){
                        int next=n+1-p->last;
                        for(int k=b;k<e;++k){
                            ++matches;
                            float score=p->g+cur[k].g+w[cur[k].last][next]-adjust;
                            if(score<best){
                                best=score;frontId=int(p-a);
                                finish=t;last=cur[k].last;par=cur[k].par;
                            }
                        }
                    }
                }
            }
            orig=target;
        }
        ++stats.tried;
        if(cfg.verbose&&bridge&&step<0&&have) fprintf(stderr,"stitch pairs=%lld best=%g joined=%d\n",(long long)matches,best,frontId>=0);
        if(!finish) {++stats.same;return 0;}
        int ans[N];copy_n(seed,n+2,ans);
        int edges=0,disp=0,next=finish+1;
        for(int t=finish;t>=1;--t){
            ans[step==1?t:n+1-t]=job[last];
            edges+=last+1!=next;next=last;
            disp=max(disp,abs(t-last));
            if(t>1){
                auto link=hist[(t-2)*width+par];
                last=link.j;par=link.par;
            }
        }
        edges+=next!=1;
        if(frontId>=0){
            for(int i=n-finish;i>=1;--i){
                auto a=front[(i-1)*width+frontId];frontId=a.par;
                ans[i]=seed[a.last];
                disp=max(disp,abs(i-a.last));
            }
            edges=ans[1]!=seed[1];
            for(int i=1;i<=n;++i) edges+=ans[i+1]!=seed[n+2-order[ans[i]]];
        }
        auto alt=z.eval(ans);
        if(!z.valid(ans)||alt.c>z.budget){++stats.infeas;return 0;}
        double delta=alt.f(z.budget)-val.f(z.budget);
        if(delta<=1e-13) return 0;
        if(cfg.verbose) fprintf(stderr,"river rad=%d w=%d side=%d anchor=%.1f finish=%d E=%d dis=%d dF=%.9g\n",
            rad,width,step,bias,finish,edges,disp,delta);
        copy_n(ans,n+2,seed);val=alt;
        ++stats.wins;stats.worst=max(stats.worst,edges);stats.seams+=edges;stats.longest=max(stats.longest,disp);
        return 1;
    }
    Stats run(){
        if(n<3) return stats;
        bridge=cfg.flags&2048;
        if(bridge) cfg.flags&=~1;
        for(int idx=0;Clock::now()<until;++idx){
            step=idx&1?-1:1;
            rad=min({n-1,cfg.len,31});
            width=cfg.width;
            float bias=cfg.anchor;
            if(idx>=2){
                width=min(10000,cfg.width*(1+idx/2));
                if(idx%4>=2) rad=max(5,rad*3/4),bias*=.75f;
                else bias*=1.3f;
            }
            if(bridge) width=min(width,4200);
            int accepted=pass(bias);
            have=bridge&&step==1&&!accepted;
        }
        return stats;
    }
};
inline Stats river(const Problem &z,int *p,Time until,Config cfg){
    auto r=new River(z,p,until,cfg);
    auto result=r->run();delete r;return result;
}
}
