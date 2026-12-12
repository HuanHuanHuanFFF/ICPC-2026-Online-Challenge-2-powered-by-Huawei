#pragma once
// Reversible nonsequential 5-edge neighborhoods around a seam.
// Gather: ABCD -> BDAC, Scatter: ABCD -> CADB, all packets nonempty.
// Offsets are cuts after the indexed vertex. The two kernels are inverses.
namespace braid {
using twin::tile;
using twin::gumbel;
using twin::beta;
using twin::temperature;
struct Packet {
    int l,r,port;
    ll o,p;
    float score;
    unsigned long long avoid;
};
Packet left[N],right[N];
unsigned long long forbid[N];
int gAll,gWins,sAll,sWins;
inline ll X(int a,int b,int c,int d) {
    return (sumLen[d]-sumLen[c])*(sumPrice[b]-sumPrice[a])
         - (sumPrice[d]-sumPrice[c])*(sumLen[b]-sumLen[a]);
}
template<bool gather>
inline void take(int l,int i,int t,int k,int r) {
    ll cost;
    if constexpr(gather) cost=X(l,i,i,t)+X(l,i,k,r)+X(t,k,k,r);
    else cost=X(l,i,t,k)+X(i,t,t,k)+X(i,t,k,r);
    if(cur.cost+cost>budget)return;
    auto &a=cur.a;
    int g=0,s=0;
    auto add=[&](int b,int c,int d) {
        Edge e=edge[a[b]][a[c+1]],old=edge[a[d]][a[d+1]];
        g+=e.gain-old.gain;s+=e.risk-old.risk;
    };
    int buf[N],z=0;
    auto place=[&](int u,int v){while(u<v)buf[z++]=a[++u];};
    if constexpr(gather) {
        add(l,i,l);add(t,k,t);add(r,l,r);add(i,t,i);add(k,r,k);
        place(i,t);place(k,r);place(l,i);place(t,k);
        ++gAll;
    } else {
        add(l,t,l);add(k,l,k);add(i,k,i);add(r,i,r);add(t,r,t);
        place(t,k);place(l,i);place(k,r);place(i,t);
        ++sAll;
    }
    copy_n(buf,z,a.begin()+l+1);
    cur.cost+=cost;
    cur.quality+=g;
    cur.risk+=s;
    refresh(l+1,r);
#ifdef ASSEMBLE_VERIFY
    Route verify=cur;verify.measure();
    assert(verify.cost==cur.cost&&verify.quality==cur.quality&&verify.risk==cur.risk);
    assert(rescue13::valid(cur));
#endif
    if(cur.value()>bestValue) {
        if constexpr(gather)++gWins;else ++sWins;
    }
    record(cur);
}
// A and D are taken from free slots. Their destination intervals touch and
// are fixed once |A| and |D| are given. Only A->D and X(A,D) couple arms,
// in addition to the new adjacency D.last -> A.first.
inline bool gather(int t,int h,int q,int radius) {
    const auto &a=cur.a;
    if(t<=h || t+q>=n)return false;
    int m=0,z=0;
    int first=max(0,t-h-radius),last=min(n,t+q+radius);
    for(int j=t+1;j<=last;++j)forbid[a[j]]=0;
    float reject=gumbel()+gumbel()+tile[a[t]][a[t+1]];
    for(int i=t-1;i>=first+h;--i) {
        if(i+1-h<lo[a[i+1]])break;
        int l=i-h;
        bool ok=true;
        for(int j=l+1;j<=i&&ok;j++) {
            int x=a[j];
            if(hi[x]<j+t-i+q)ok=false;
            for(int y:succ[x])if(pos[y]>i&&pos[y]<=t)ok=false;
        }
        if(!ok)continue;
        for(int j=l+1;j<=i;++j)for(int y:succ[a[j]])if(pos[y]>t&&pos[y]<=last)
            forbid[y]|=1ULL<<m;
        float v=tile[a[l]][a[i+1]]+tile[a[i]][a[t+1]]-tile[a[l]][a[l+1]]-tile[a[i]][a[i+1]]
               -beta*X(l,i,i,t)+gumbel();
        left[m++]={l,i,a[l+1],sumLen[i]-sumLen[l],sumPrice[i]-sumPrice[l],v,0};
    }
    if(!m)return false;
    for(int k=t+1;k<=last-q;++k) {
        if(k+q>hi[a[k]])break;
        int r=k+q;
        bool ok=true; unsigned long long ban=0;
        for(int j=k+1;j<=r&&ok;++j) {
            int x=a[j];
            if(lo[x]>j-(k-t+h))ok=false;
            ban|=forbid[x];
            for(int y:pred[x])if(pos[y]>t&&pos[y]<=k)ok=false;
        }
        if(!ok)continue;
        float v=tile[a[t]][a[k+1]]+tile[a[k]][a[r+1]]-tile[a[k]][a[k+1]]-tile[a[r]][a[r+1]]
               -beta*X(t,k,k,r)+gumbel();
        right[z++]={k,r,a[r],sumLen[r]-sumLen[k],sumPrice[r]-sumPrice[k],v,ban};
    }
    int u=-1,v=-1;
    for(int j=0;j<z;++j) {
        const auto &b=right[j];
        auto row=tile[b.port];
        for(int i=0;i<m;++i) {
            if(b.avoid>>i&1)continue;
            const auto &c=left[i];
            float val=b.score+c.score+row[c.port]-beta*(b.o*c.p-b.p*c.o);
            if(val>reject)reject=val,u=i,v=j;
        }
    }
    if(u<0)return false;
    take<true>(left[u].l,left[u].r,t,right[v].l,right[v].r);
    return true;
}
// Eject both adjacent packets toward opposite sides. Fixed lengths split the
// remaining problem into two unconstrained 1D searches plus a single seam.
inline bool scatter(int t,int h,int q,int radius) {
    const auto &a=cur.a;
    int i=t-h,k=t+q;
    if(i<1||k>=n)return false;
    int lb=max(0,i-radius),rb=min(n,k+radius);
    for(int j=t+1;j<=k;++j) {
        int x=a[j];
        lb=max(lb,lo[x]-j+t);
        for(int y:pred[x])if(pos[y]<=t)lb=max(lb,pos[y]);
    }
    if(lb>=i)return false;
    for(int j=i+1;j<=t;++j) {
        int x=a[j];
        rb=min(rb,hi[x]-j+t);
        for(int y:succ[x])if(pos[y]>t)rb=min(rb,pos[y]-1);
    }
    if(rb<=k)return false;
    float L=-1e30f,R=-1e30f;
    int u=-1,v=-1;
    for(int l=i-1;l>=lb;--l) {
        if(l+1+q>hi[a[l+1]])break;
        float w=tile[a[l]][a[t+1]]+tile[a[k]][a[l+1]]-tile[a[l]][a[l+1]]-beta*X(l,i,t,k)+gumbel();
        if(w>L)L=w,u=l;
    }
    if(u<0)return false;
    for(int r=k+1;r<=rb;++r) {
        if(r-h<lo[a[r]])break;
        float w=tile[a[r]][a[i+1]]+tile[a[t]][a[r+1]]-tile[a[r]][a[r+1]]-beta*X(i,t,k,r)+gumbel();
        if(w>R)R=w,v=r;
    }
    if(v<0)return false;
    if(L+R+tile[a[i]][a[k+1]]-beta*X(i,t,t,k)
       <=gumbel()+gumbel()+tile[a[t]][a[t+1]]+tile[a[i]][a[i+1]]+tile[a[k]][a[k+1]])return false;
    take<false>(u,i,t,k,v);
    return true;
}
void run(double until,int replace=30) {
    cur=best;refresh(1,n);
    for(int i=0;i<32768;++i)twin::jit[i]=float(-log(-log((i+.5)/32768.)));
    twin::price();
    int spread=0;
    for(int i=1;i<=n;++i)spread+=hi[i]-lo[i];
    const double openness=spread/double(n*n);
    double start=elapsed(),offset=0;
    twin::hits=0;
    int samples=0,tries=0;
    for(double now=start;now<until;now=elapsed()) {
        double t=(now-start)/(until-start);
        if(abs(twin::ref-max(1,cur.quality))>.009*max(1,cur.quality))twin::price();
        if(samples>=4096){
            double target=(.28+.20*openness)*exp(-3.8*t);
            offset=clamp(offset*.975+clamp(log(target*samples/(twin::hits+.1))*.11,-.11,.11),-1.3,1.);
            twin::hits=samples=0;
        }
        temperature=float(12.5*exp(-1.9*t+offset));
        for(int q=0;q<128;++q){
            int j=1+rnd(n-1),v=rnd(20);
            if(rnd(100)<replace) {
                int h=rnd(8),k=rnd(8);
                h=h<4?1:h<6?2:h<7?3:4+rnd(6);
                k=k<4?1:k<6?2:k<7?3:4+rnd(6);
                if(rnd(3))gather(j,h,k,v<6?6:v<14?13:v<18?24:48);
                else scatter(j,h,k,v<6?12:v<14?23:v<18?43:95);
                ++tries;
            } else {
                int r=v<5?5:v<11?11:v<16?22:v<19?40:85;
                twin::draw(j,r,v>=16&&rnd(2)?5:r);
                ++samples;
            }
        }
    }
#ifdef ASSEMBLE_LOG
    cerr<<" tries="<<tries<<" gather="<<gAll<<"/"<<gWins<<" scatter="<<sAll<<"/"<<sWins;
#endif
}
}
