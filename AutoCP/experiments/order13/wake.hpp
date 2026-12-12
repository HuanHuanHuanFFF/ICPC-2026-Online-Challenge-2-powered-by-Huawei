// V7 polishing pass: directed-prefix beam on a contracted incumbent.
namespace wake13 {
using M=uint64_t;
constexpr int K=64,W=192;
struct Frag {int head,tail,from,to,l,r;ll p,w;M req;};
struct Path {M rem; float real,rank; int last,at,prev;};
Path hist[K+1][W+1],buf[K*(W+1)];
int mark[32768],epoch,which[32768];
struct Pair {ll p,w;};
Pair sum[8][256];
Frag a[K+1];
float gain[K+1][K+1],op[K+1],out[K+1],jitter[K+1],old[K+1];
M cand[K+1],late[N+1],fit[N+1];
int visits,attempts,wins,nsteps,maxbreak;
double sq;
int direction,kk,span;
inline M bit(int j){return 1ULL<<j;}
inline M low(int j){return bit(j)-1;}
ll preP[K+1],preW[K+1];
inline float fee(int j,M r,float mult){
    auto &v=a[j];
    r&=low(j);if(!r)return 0;
    int q=__builtin_ctzll(r);
    if((r>>q)==low(j-q))
        return mult*float(v.p*(preW[j]-preW[q])-v.w*(preP[j]-preP[q]));
    if(!(r&(r-1)))return mult*float(v.p*a[q].w-v.w*a[q].p);
    ll p=0,w=0;
    while(r){
        int h=__builtin_ctzll(r)>>3;
        Pair x=sum[h][(r>>(h*8))&255];p+=x.p;w+=x.w;
        r&=~(255ULL<<(h*8));
    }
    return mult*float(v.p*w-v.w*p);
}
void optimize(int lo1,int hi1,int *cuts,int k,int width,bool rev,float pass,float jit){
    ++attempts;
    auto &v=best.a;
    int dist=hi1-lo1;
    auto value=[&](int i){return v[rev?hi1-i-1:lo1+i];};
    int id[N];fill(id,id+n+1,-1);
    for(int j=0;j<k;++j){
        auto &x=a[j];
        x={value(cuts[j]),value(cuts[j+1]-1),cuts[j],cuts[j+1],0,dist-1,0,0,0};
        for(int t=x.from;t<x.to;++t){
            int u=value(t);id[u]=j;
            x.l=max(x.l,(rev?hi1-1-hi[u]:lo[u]-lo1)-(t-x.from));
            x.r=min(x.r,(rev?hi1-1-lo[u]:hi[u]-lo1)-(t-x.from));
            for(int b:(rev?succ[u]:pred[u]))if(id[b]>=0&&id[b]!=j)x.req|=bit(id[b]);
            x.p+=rev?price[u]:len[u];x.w+=rev?len[u]:price[u];
        }
        preP[j+1]=preP[j]+x.p;preW[j+1]=preW[j]+x.w;
    }
    a[k].tail=value(-1);a[k].head=value(dist);
    for(int t=0;t<=dist;++t){
        M s=0,h=0;
        for(int j=0;j<k;++j){
            if(a[j].r<t)h|=bit(j);
            if(a[j].l<=t&&a[j].r>=t)s|=bit(j);
        }
        late[t]=h;fit[t]=s;
    }
    for(int b=0;b*8<k;++b)for(int i=1;i<1<<min(8,k-8*b);++i){
        auto &x=a[b*8+__builtin_ctz(i)];
        auto p=sum[b][i&(i-1)];sum[b][i]={p.p+x.p,p.w+x.w};
    }
    float unit=max(1,best.quality)*.001f;
    auto score=[&](int i,int j){
        int x=a[i].tail,y=a[j].head;
        auto e=rev?edge[y][x]:edge[x][y];
        return e.gain*.001f-unit*2.e-6f*e.risk;
    };
    float mean=0;
    for(int j=0;j<=k;++j)old[j]=score(j?j-1:k,j),mean+=old[j];
    mean/=k+1;
    for(int i=0;i<=k;++i){
        cand[i]=0;
        for(int j=0;j<=k;++j)if(i!=j){
            gain[i][j]=score(i,j)-old[j];
            if(j<k){
                if(gain[i][j]>-85.f||i+1==j||(i==k&&!j))cand[i]|=bit(j);
            }
        }
        op[i]=pass*(old[i]-mean);
    }
    float mult=unit/budget;
    M full=low(k);
    hist[0][0]={full,0,0,k,0,0};
    int cnt=1;
    for(int d=0;d<k&&cnt;++d){
        int size=0;
        ++epoch;
        for(int t=0;t<cnt;++t){
            auto &u=hist[d][t];int i=u.last;
            M rem=u.rem;
            if(late[u.at]&rem)continue;
            M choices=rem&fit[u.at]&cand[i];
            for(M s=choices;s;s&=s-1){
                int j=__builtin_ctzll(s);
                auto &x=a[j];if(x.req&rem)continue;
                M m=rem^bit(j);
                int end=u.at+x.to-x.from;
                if(m&late[end])continue;
                float w=u.real+gain[i][j]-fee(j,m,mult);
                if(d+1==k)w+=gain[j][k];
                float rank=w;
                if(m){
                    // Break one old successor, create a new free tail.
                    rank+=op[j+1];
                    int nbreak=__builtin_popcountll(m&~(m<<1));
                    if((j+1<k)&&(m&bit(j+1)))--nbreak;
                    rank-=sq*nbreak;
                    if(jit>0)rank+=jit*(rnd(1024)-512)*.001f;
                }
                unsigned h=unsigned(((m+0x9E3779B9ULL*(j+1))*0x9E3779B97F4A7C15ULL)>>49);
                int r=which[h];
                if(mark[h]!=epoch||buf[r].rem!=m||buf[r].last!=j)mark[h]=epoch,which[h]=r=size++;
                else if(buf[r].real>=w)continue;
                buf[r]={m,w,rank,j,end,t};
            }
        }
        visits+=size;
        int y=min(width,size);
        if(y<size)nth_element(buf,buf+y,buf+size,[](auto &x,auto &y){return x.rank>y.rank;});
        copy_n(buf,y,hist[d+1]);cnt=y;
        if(d+1==k)break;
        bool same=false;
        for(int j=0;j<cnt;++j)if(hist[d+1][j].rem==(full^low(d+1))&&hist[d+1][j].last==d)same=true;
        if(!same)hist[d+1][cnt++]={full^low(d+1),0,0,d,cuts[d+1],-1};
    }
    float top=0;int p=-1;
    for(int t=0;t<cnt;++t)if(hist[k][t].real>top)top=hist[k][t].real,p=t;
    if(p<0)return;
    Route trial=best;int at=dist;
    int breaks=0,prev=k;
    for(int d=k;d>0&&p>=0;--d){
        auto &z=hist[d][p];auto &x=a[z.last];
        breaks+=z.last+1!=prev;prev=z.last;
        for(int i=x.to-1;i>=x.from;--i){
            --at;trial.a[rev?hi1-1-at:lo1+at]=value(i);
        }
        p=z.prev;
    }
    trial.measure();
    if(trial.cost<=budget&&trial.value()>bestValue+1e-14){
        assert(rescue13::valid(trial));
        record(trial);++wins;maxbreak=max(maxbreak,breaks);
    }
}
void run(double until,int argc=0,char **argv=nullptr){
    int width=argc?atoi(argv[0]):48;
    int size=argc>1?atoi(argv[1]):42;
    for(int it=0;elapsed()<until;++it){
        int k=min(n,max(5,min(63,size+rnd(21)-10)));
        int span=min(n,k+(rnd(4)<2?0:rnd(k*2)));
        int l=rnd(n-span+1)+1;
        bool rev=rnd(2);
        int cuts[K+1]{},z=1;
        for(int i=1;i<span&&z<k;++i)if(rnd(span-i)<k-z)cuts[z++]=i;
        cuts[k]=span;
        sq=argc>2?atof(argv[2]):rnd(12)-3;
        float pass=argc>3?atof(argv[3]):.1f+rnd(9)*.1f;
        float jit=argc>4?atof(argv[4]):rnd(9);
        optimize(l,l+span,cuts,k,width,rev,pass,jit);
    }
#ifdef WAKE_DEBUG
    cerr<<"vis "<<visits<<" trials "<<attempts<<" wins "<<wins<<" depth "<<maxbreak<<" ";
#endif
}
}
