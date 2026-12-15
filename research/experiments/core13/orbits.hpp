// A route as a backbone and k directed rings. Each ring can be opened at
// any arc and reinserted intact at any backbone gap, not only its old slot.
namespace orbits {
constexpr int Max=116, Rings=6, Ports=40;
struct Option {
    int first,last,low,high,start,turn,length,part;
    double gain;
    ll cost;
};
struct Segment {int l,r;};
struct Node {double score; short prev;};
Node dp[Max][1<<Rings][Ports];
ll lenMask[1<<Rings],out[Rings],in[Rings],pref[Max];
int num[1<<Rings],bk[Max],kind[N],req[Rings],wait[Rings],predMask[Max],offset[Rings+1];
Option alt[Ports];
double inv,rate;
inline double w(int x,int y){auto e=edge[x][y];return e.gain*inv-e.risk*2e-6;}
int arrange(int l,int h,const Segment* s,int k,bool rotating){
    const auto &p=cur.a;
    for(int i=l;i<=h;++i)kind[p[i]]=-1;
    for(int j=0;j<k;++j)
        for(int i=s[j].l;i<=s[j].r;++i)kind[p[i]]=j;
    int m=0;
    bk[0]=p[l-1];pref[0]=0;
    for(int i=l;i<=h;++i)if(kind[p[i]]<0){
        int x=p[i];
        bk[++m]=x;pref[m]=pref[m-1]+len[x];predMask[m]=0;
        for(int y:pred[x])if(pos[y]>=l && kind[y]>=0)predMask[m]|=1<<kind[y];
    }
    int count=1;
    int loc[N]{};
    for(int i=1;i<=m;++i)loc[bk[i]]=i;
    for(int j=0;j<k;++j){
        int a=s[j].l,b=s[j].r,d=b-a+1;
        req[j]=wait[j]=0;
        out[j]=sumLen[b]-sumLen[a-1];in[j]=sumPrice[b]-sumPrice[a-1];
        offset[j]=count;
        for(int v=a;v<=b;++v)for(int y:pred[p[v]])if(pos[y]>=l){
            if(kind[y]<0)wait[j]=max(wait[j],loc[y]);
            else if(kind[y]!=j)req[j]|=1<<kind[y];
        }
        for(int u=0;u<(rotating?d:1);++u){
            int low=l,high=h-d+1;
            ll cost=0,prev=0;
            double gain=0;
            int first=p[a+u],last=0;
            for(int z=0;z<d;++z){
                int v=a+(z+u)%d,x=p[v];
                if(u && v>=a+u)
                    for(int y:pred[x])if(pos[y]>=a && pos[y]<a+u)high=-1;
                low=max(low,lo[x]-z);
                high=min(high,hi[x]-z);
                if(low>high)break;
                cost+=prev*price[x];prev+=len[x];
                gain+=w(last,x);
                last=x;
            }
            if(low<=high)alt[count++]={first,last,low,high,a,u,d,j,gain,cost};
        }
    }
    offset[k]=count;
    int full=(1<<k)-1;
    for(int r=1;r<=full;++r){
        int j=__builtin_ctz(r),v=r&(r-1);
        num[r]=num[v]+s[j].r-s[j].l+1;
        lenMask[r]=lenMask[v]+out[j];
    }
    for(int i=0;i<=m;++i)for(int r=0;r<=full;++r)
        for(int z=0;z<count;++z)dp[i][r][z].score=-INF;
    dp[0][0][0].score=0;
    for(int i=0;i<=m;++i)for(int r=0;r<=full;++r){
        int at=l+i+num[r];
        ll pre=pref[i]+lenMask[r];
        int ix[Ports],live=0;
        auto &src=dp[i][r];
        for(int z=0;z<count;++z)if(src[z].score>-INF/2)ix[live++]=z;
        if(!live)continue;
        auto relax=[&](int x,double add,Node &dst){
            double bestVal=dst.score-add;
            int take=-1;
            for(int h=0;h<live;++h){
                int z=ix[h];
                double v=src[z].score+w(z?alt[z].last:bk[i],x);
                if(v>bestVal)bestVal=v,take=z;
            }
            if(take>=0)dst={bestVal+add,short(take)};
        };
        if(i<m && !(predMask[i+1]&~r)){
            int x=bk[i+1];
            if(lo[x]<=at&&at<=hi[x])relax(x,-rate*(pre*price[x]),dp[i+1][r][0]);
        }
        for(int b=full^r;b;b&=b-1){
            int j=__builtin_ctz(b);
            if((req[j]&~r)||i<wait[j])continue;
            int nr=r|(1<<j);
            for(int z=offset[j];z<offset[j+1];++z){
                auto &v=alt[z];
                if(v.low<=at&&at<=v.high)
                    relax(v.first,v.gain-rate*(pre*in[j]+v.cost),dp[i][nr][z]);
            }
        }
    }
    int right=p[h+1],z=0;
    double highest=-INF;
    for(int j=0;j<count;++j){
        double v=dp[m][full][j].score+w(j?alt[j].last:bk[m],right);
        if(v>highest)highest=v,z=j;
    }
    if(highest<=-INF/2)return 0;
    Route sol=cur;
    int at=h,r=full,i=m,turns=0;
    while(i||r){
        int prev=dp[i][r][z].prev;
        if(!z)sol.a[at--]=bk[i--];
        else {
            auto &v=alt[z];
            for(int t=v.length-1;t>=0;--t)sol.a[at--]=p[v.start+(t+v.turn)%v.length];
            r^=1<<v.part;turns+=v.turn!=0;
        }
        z=prev;
    }
    sol.measure();
#ifdef ORBIT_CHECK
    int position[N]{};
    for(int t=1;t<=n;++t){
        int x=sol.a[t];assert(x>0&&x<=n&&!position[x]&&lo[x]<=t&&t<=hi[x]);
        for(int y:pred[x])assert(position[y]);
        position[x]=t;
    }
    assert(at==l-1);
    ll prefix=0,fees=0;
    double val=0;
    for(int t=l;t<=h;++t){
        int x=sol.a[t];
        fees+=prefix*price[x];prefix+=len[x];val+=w(sol.a[t-1],x);
    }
    val+=w(sol.a[h],sol.a[h+1])-fees*rate;
    assert(abs(val-highest)<1.e-8);
#endif
    if(sol.cost>budget||sol.value()<=cur.value()+1.e-13)return 0;
    cur=sol;record(cur);refresh(l,h);
    return 1+turns;
}
long long calls,wins,reopened;
void run(double until,bool rotating,bool biased,int cnt=4){
    cur=best;refresh(1,n);
    rate=1./budget;
    while(elapsed()<until){
        inv=1./max(1,cur.quality);
        int size=min(n,24+rnd(75)),l=1+rnd(n-size+1),h=l+size-1;
        int k=min(cnt,size/3);
        Segment s[Rings];
        int bits[Max]{},placed=0;
        const auto &a=cur.a;
        for(int j=0;j<k;++j){
            double high=-INF;int left=-1,right=-1;
            for(int m=0;m<36;++m){
                int d=1+rnd(1+rnd(6)),u=l+rnd(size-d+1),v=u+d-1;
                bool valid=true;
                for(int b=u;b<=v;++b)if(bits[b-l])valid=false;
                if(!valid)continue;
                double score=w(a[u-1],a[v+1])-w(a[u-1],a[u])-w(a[v],a[v+1]);
                if(d>1)score+=.65*w(a[v],a[u]);
                score+=edgeScale*(.20+.15*rnd(4))*globalSearch::gumbel[rnd(16384)];
                if(score>high)high=score,left=u,right=v;
                if(!biased)break;
            }
            if(left<0)break;
            for(int b=left;b<=right;++b)bits[b-l]=1;
            s[placed++]={left,right};
        }
        if(placed){
            int result=arrange(l,h,s,placed,rotating);
            ++calls;
            wins+=result>0;
            reopened+=result>1;
        }
    }
}
}
