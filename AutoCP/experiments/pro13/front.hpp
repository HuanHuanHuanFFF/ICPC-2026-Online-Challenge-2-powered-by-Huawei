// Cost repair on a subsequence of slots, including non-consecutive slots.
// Each key is the exact set of remaining tasks. Rank a prefix by the cost
// of placing that set in its original relative order on the remaining slots.
// The completion can violate a window; its cost is a ranking, NOT a bound.
namespace front13 {
using Mask=uint64_t;
struct State {Mask rem;ll fee;int parent;};
Route solve(const Route &s,vector<int> slots,int width,bool rev){
    int k=slots.size();
    if(k<2||k>63||width<1||width>128)return s;
    if(rev)reverse(slots.begin(),slots.end());
    int job[64],at[N]{},lo2[64],hi2[64];
    ll o[64],p[64],ext[64][64],os[N]{},ps[N]{};
    Mask need[64]{},id[N]{},allowed[64]{},due[64]{};
    auto pos2=[&](int i){return rev?n+1-i:i;};
    for(int j=0;j<k;++j){
        int x=job[j]=s.a[slots[j]];id[x]=Mask(1)<<j;
        o[j]=rev?price[x]:len[x];p[j]=rev?len[x]:price[x];
    }
    for(int i=1;i<=n;++i){
        int x=s.a[pos2(i)];at[x]=i;
        os[i]=os[i-1]+(id[x]?0:(rev?price[x]:len[x]));
        ps[i]=ps[i-1]+(id[x]?0:(rev?len[x]:price[x]));
    }
    for(int i=0;i<k;++i){
        int x=job[i];
        lo2[i]=rev?n+1-hi[x]:lo[x];hi2[i]=rev?n+1-lo[x]:hi[x];
        for(int y:(rev?succ[x]:pred[x])){
            if(id[y])need[i]|=id[y];
            else lo2[i]=max(lo2[i],at[y]+1);
        }
        for(int y:(rev?pred[x]:succ[x]))if(!id[y])hi2[i]=min(hi2[i],at[y]-1);
        for(int t=0;t<k;++t){
            int loc=pos2(slots[t]);
            ext[t][i]=p[i]*os[loc]+o[i]*(ps[n]-ps[loc]);
            if(lo2[i]<=loc&&loc<=hi2[i])allowed[t]|=id[x];
            if(t+1==k||pos2(slots[t+1])>hi2[i])due[t]|=id[x];
        }
    }
    const Mask all=(Mask(1)<<k)-1;
    vector<State> memo((k+1)*width),pool;
    pool.reserve(width*k);
    memo[0]={all,0,-1};
    int live=1;
    constexpr int cap=1<<14;
    static int key[cap],epoch[cap];
    static int stamp;
    for(int t=0;t<k;++t){
        pool.clear();
        if(stamp==INT_MAX){fill_n(epoch,cap,0);stamp=0;}
        ++stamp;
        for(int h=0;h<live;++h){
            auto &u=memo[t*width+h];
            Mask can=u.rem&allowed[t],must=u.rem&due[t];
            if(must){
                if(must&(must-1))continue;
                can&=must;
            }
            ll O=0,P=0,shift=0;
            int idx=t;
            for(Mask m=u.rem;can&&m;m&=m-1,++idx){
                int j=__builtin_ctzll(m);
                Mask bit=m&-m;
                if((can&bit)&&!(u.rem&need[j])){
                    Mask rest=u.rem^bit;
                    ll f=u.fee+shift+o[j]*P-p[j]*O+ext[t][j]-ext[idx][j];
                    Mask mix=rest*0x9e3779b97f4a7c15ULL;
                    int z=int((mix^(mix>>23))>>(64-14));
                    while(epoch[z]==stamp&&pool[key[z]].rem!=rest)z=(z+1)&(cap-1);
                    if(epoch[z]!=stamp){
                        key[z]=int(pool.size());epoch[z]=stamp;
                        pool.push_back({rest,f,h});
                    }else if(pool[key[z]].fee>f)pool[key[z]]={rest,f,h};
                }
                can&=~bit;
                O+=o[j];P+=p[j];
                // Earlier remaining tasks move back one free slot when j is pulled forward.
                if(idx+1<k)shift+=ext[idx+1][j]-ext[idx][j];
            }
        }
        live=min(width,int(pool.size()));
        if(!live)return s;
        if(live<int(pool.size()))nth_element(pool.begin(),pool.begin()+live,pool.end(),
            [](auto &a,auto &b){return a.fee<b.fee;});
        copy_n(pool.begin(),live,&memo[(t+1)*width]);
    }
    ll dc=memo[k*width].fee;
    if(dc>=0)return s;
    Route z=s;
    for(int i=k,j=0;i>0;--i){
        auto &v=memo[i*width+j];j=v.parent;
        z.a[slots[i-1]]=job[__builtin_ctzll(v.rem^memo[(i-1)*width+j].rem)];
    }
    z.measure();
    if(z.cost!=s.cost+dc||!rescue13::valid(z))return s;
    return z;
}
// Freeze jobs currently on a position bound on some passes. Other passes
// release them again. Never change constraints in the original problem.
template<class Dice> Route draw(const Route &s,Dice &dice,int pass){
    int style=dice(6);
    vector<int> slots;
    for(int i=1;i<=n;++i){
        int x=s.a[i];
        if(lo[x]==hi[x])continue;
        bool border=lo[x]==i||hi[x]==i;
        if((style<3&&border)||(style==3&&border&&dice(3)))continue;
        slots.push_back(i);
    }
    int w=min(int(slots.size()),pass%4==1?58:17+dice(27));
    if(w<2)return s;
    int start=dice(int(slots.size())-w+1);
    return solve(s,vector<int>(slots.begin()+start,slots.begin()+start+w),
                 pass%5==0?96:32,(pass&1)!=0);
}
}
