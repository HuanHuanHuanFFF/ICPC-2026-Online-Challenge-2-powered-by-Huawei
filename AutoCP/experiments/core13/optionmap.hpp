// Save only the two other *tails* of promising circular triangles.
// A later query can select these even with new heads, a different order,
// or a different interval separating the three endpoints.
namespace remap {
struct Link{unsigned short u,v;};
struct Ring{
    Link a[32];
    int count;
    void push(int u,int v){
        for(int j=1;j<=min(4,count);++j){
            auto &e=a[(count-j)&31];
            if(e.u==u&&e.v==v)return;
        }
        a[count++&31]={(unsigned short)u,(unsigned short)v};
    }
};
int mode;
Ring tail[N],head[N];
long long seen,reused,hot,better,offered,total,steps,paid;
inline void notice(const Move &m){
    if(m.rank< -1.e15||m.gap)return;
    auto &a=cur.a;
    int x=a[m.p],y=a[m.q],z=a[m.r];
    tail[x].push(y,z);tail[y].push(z,x);tail[z].push(x,y);
    x=a[m.p+1];y=a[m.q+1];z=a[m.r+1];
    head[x].push(y,z);head[y].push(z,x);head[z].push(x,y);
}
template<bool reverse>
inline void offer(int h,Ring &b,Selector<true> &take,int limit){
    int size=min(b.count,limit);
    for(int j=1;j<=size;++j){
        auto [a,v]=b.a[(b.count-j)&31];
        int p=reverse?(a?pos[a]-1:n):pos[a],q=reverse?(v?pos[v]-1:n):pos[v];
        if(p==h||q==h||p==q)continue;
        if(q<p)swap(p,q);
        ++offered;
        if(q<h)take.trial<true>(p,q,h);
        else if(p>h)take.trial<true>(h,p,q);
        else take.trial<true>(p,h,q);
    }
}
inline void scan(int h,int extent,int style,int width,Selector<true>&take,int layer){
    ++seen;
    auto &f=tail[cur.a[h]],&g=head[cur.a[h+1]];
    int probability=mode==1?2:mode==2?5:mode==3?7:mode==4?6:mode==5?5:mode==6?0:mode==7?7:6;
    bool use=mode&&(layer==0||mode!=7)&&f.count+g.count>=12&&int(rnd(8))<probability;
    if(!use){
        if(style==1){
            neighbors(h,extent<0?6:min(12,extent),take);
            fillPorts(h,take,5,9,10);
        }else{
            neighbors(h,extent,take);
            if(width)others(h,extent,width,take);
        }
    }else{
        ++reused;
        if(mode!=3&&mode!=8)neighbors(h,mode==5?7:4,take);
        if(mode==9)fillPorts(h,take,1,4,3);
    }
    if(!mode)return;
    double maxBefore=take.branch[0].rank;
    if(use||mode==6||mode==5){
        int length=mode==2||mode==8?12:32;
        offer<false>(h,f,take,length);offer<true>(h,g,take,length);
        better+=take.branch[0].rank>maxBefore;
        hot+=take.close.rank>1.e-6;
    }
    if(!use||mode==4||mode==8){
        notice(take.close);
        notice(take.branch[0]);
        notice(take.branch[1]);
        if(mode!=1)notice(take.branch[2]);
    }
}
}
