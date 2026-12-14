// 仅在费用超支时启用。交换 A B C -> C B A，A、C 等长时可跳过任意固定槽。
namespace Fee {
Route t;
int *a=t.a,*u=t.u,*v=t.v,*p=t.pos;
double table[65536];
int freeCount, slot[N];
int jump;
void save() {
    if(t.c>=cheap.c) return;
    t.count();
    #ifdef CHECK
    if(!legal(t)) abort();
    #endif
    if(legal(t)) keep(t);
}
inline bool check(int l,int i,int j,int r) {
    for(int k=l;k<i;k++) {
        int x=a[k];
        if(H[x]-k<r-i+1) return false;
        for(int y:out[x]) if(p[y]<=r && p[y]>=i) return false;
    }
    for(int k=j;k<=r;k++) {
        int x=a[k];
        if(k-L[x]<j-l) return false;
        for(int y:in[x]) if(p[y]>=l && p[y]<j) return false;
    }
    int diff=r-j+1-(i-l);
    if(diff>0) {
        for(int k=i;k<j;k++) if(k+diff>H[a[k]]) return false;
    } else if(diff<0) {
        for(int k=i;k<j;k++) if(k+diff<L[a[k]]) return false;
    }
    return true;
}
inline ll delta(int l,int i,int j,int r) {
    ll oa=u[i-1]-u[l-1], ob=u[j-1]-u[i-1], oc=u[r]-u[j-1];
    ll pa=v[i-1]-v[l-1], pb=v[j-1]-v[i-1], pc=v[r]-v[j-1];
    return pa*(ob+oc)-oa*(pb+pc)+oc*pb-ob*pc;
}
inline void apply(int l,int i,int j,int r,ll d) {
    int b[40];
    int ka=i-l,kc=r-j+1;
    for(int k=0;k<ka;k++) b[k]=a[l+k];
    for(int k=0;k<kc;k++) b[ka+k]=a[j+k];
    if(kc!=ka) memmove(a+l+kc,a+i,(j-i)*sizeof(int));
    for(int k=0;k<ka;k++) a[r-ka+1+k]=b[k];
    for(int k=0;k<kc;k++) a[l+k]=b[ka+k];
    t.rebuild(l,r); t.c+=d;
    #ifdef CHECK
    Route cp=t; cp.count(); if(!legal(cp)||cp.c!=t.c) abort();
    #endif
}
int mark[N],shadow[N],where[N],tick;
// 顺次将一项向右推，碰到它仍在窗内的后继就一起携带。
// 扫到的其他任务可以不动，或填入前方任意合法空位。反向时交换先后关系。
template<int d>
void drag(int l,int len,double temp){
    constexpr int Max=7;
    int queue[Max]={a[l]},hole[Max]={0},k=1;
    mark[a[l]]=++tick;
    int extra=pick(5)?0:1+pick(2);
    int jump=pick(4)?0:1+pick(3);
    int skip=pick(16);
    if(skip>5) skip=0;
    int end=0;
    for(int s=1;s<len;s++) {
        int p0=l+d*s, x=a[p0];
        int low=d==1 ? L[x]-l:l-H[x];
        bool wait=s<=extra;
        for(int y:(d==1?in[x]:out[x])) {
            if(mark[y]==tick) {wait=true; break;}
            int pos=d*(p[y]-l);
            if(pos>=0) low=max(low,where[y]+1);
        }
        if(wait) {
            if(k==Max)break;
            queue[k]=x;hole[k++]=s;
            mark[x]=tick;
        } else {
            int z=0;
            while(z<k && hole[z]<low) ++z;
            if(z<k && (!skip || pick(8)>=skip)){
                if(jump && z+1<k) z+=pick(k-z);
                where[x]=hole[z]; shadow[hole[z]]=x;
                for(int h=z+1;h<k;h++) hole[h-1]=hole[h];
                hole[k-1]=s;
            } else where[x]=s,shadow[s]=x;
        }
        for(int h=0;h<k;h++){
            int q=l+d*hole[h];
            if(q<L[queue[h]] || q>H[queue[h]])return;
        }
        end=s;
    }
    if(!hole[0]) return;
    for(int h=0;h<k;h++) shadow[hole[h]]=queue[h];
    int r=l+d*end,lo=min(l,r),hi=max(l,r);
    ll diff=0,sz=0;
    for(int i=lo;i<=hi;i++) {
        int x=shadow[(i-l)*d];
        diff+=sz*P[x]-1LL*(u[i-1]-u[lo-1])*P[a[i]]; sz+=O[x];
    }
    if(diff>0 && diff>temp*table[rnd()&65535]) return;
    for(int h=0;h<=end;h++) a[l+d*h]=shadow[h];
    t.rebuild(lo,hi); t.c+=diff;
    #ifdef CHECK
    Route cp=t; cp.count(); if(!legal(cp)||cp.c!=t.c)abort();
    #endif
}

// 固定一路向右移动的 x，先跨至 i 再跨至 j，费用增量只与 i,j 有关。
// 原本在 i 的任务已被挪到更左，因此 y 在 i 的原前驱可以保留。
template<int d>
void path(int l) {
    int x=a[l],last=d==1?H[x]:L[x];
    for(int y:(d==1?out[x]:in[x]))
        if(d*(p[y]-last)<=0) last=p[y]-d;
    if(d*(last-l)<1)return;
    ll dist[N];int parent[N];
    dist[l]=0;
    int best=l;
    for(int j=l+d;j!=last+d;j+=d) {
        int y=a[j],first=d==1?max(l,L[y]):min(l,H[y]);
        for(int z:(d==1?in[y]:out[y])) if(d*(p[z]-first)>0) first=p[z];
        ll dx=(P[x]-P[y]),dy=(O[y]-O[x]);
        int io=d==1?j-1:j;
        ll base=dx*u[io]+dy*v[io]+d*(1LL*O[y]*P[x]-1LL*O[x]*P[y]);
        ll value=1LL<<58;
        int at=l;
        for(int i=first;i!=j;i+=d){
            int k=d==1?i:i-1;
            ll z=dist[i]-dx*u[k]-dy*v[k];
            if(z<value) value=z,at=i;
        }
        dist[j]=value+base;parent[j]=at;
        if(dist[j]<dist[best])best=j;
    }
    if(best==l)return;
    int y=x;
    for(int i=best;i!=l;i=parent[i])swap(a[i],y);
    a[l]=y;
    t.rebuild(min(l,best),max(l,best));
    t.c+=dist[best];
    #ifdef CHECK
    Route cp=t;cp.count();if(cp.c!=t.c||!legal(cp))abort();
    #endif
}
void paths(double end){
    Route init=cheap;
    for(int run=0;run<4;run++){
        ll c=t.c;
        for(int i=1;i<=n;i++){
            if(i%8==0 && seconds()>=end)return;
            if(run%2) path<-1>(i); else path<1>(n+1-i);
        }
        save();
        if(record>=0 || (run%2 && c==t.c))break;
    }
}


// 将区间按受窗限制程度和紧邻的依赖簇分成四条子序列，保留各子序列的相对顺序。
// 只需限制三条子序列相对原前缀的数量偏移，第四条由总长度决定。
void merge4(int lo,int hi,int mode) {
    constexpr int D=4, W=2*D+1, stride[]={W*W,W,1,0},M=W*W*W;
    static ll dp[2][M];
    static unsigned char from[N][M];
    int color[N],idx[N],len[4]={},q[4][N],s[4][N]={},req[N][4]={};
    int div=pick(8)+3,gap=pick(11)+2,slack=pick(4);
    for(int i=lo;i<=hi;i++) {
        int x=a[i],c=pick(div);
        if(mode==0) c=c<2?c:min(i-L[x],H[x]-i)<=slack?2:3;
        if(mode==1) c=c<2?c:2+pick(2);
        if(mode==2) c=c<2?c:2+(L[x]+H[x]>2*i);
        if(mode==3) c=pick(4);
        if(mode!=3) for(int y:in[x]) if(p[y]>=lo && i-p[y]<=gap && (color[y]<2 || !pick(2))) c=color[y];
        color[x]=c;
        idx[x]=++len[c];q[c][len[c]]=x;s[c][len[c]]=s[c][len[c]-1]+O[x];
        for(int y:in[x])if(p[y]>=lo)req[x][color[y]]=max(req[x][color[y]],idx[y]);
    }
    int goal=M/2,at[4]={};
    fill(dp[0],dp[0]+M,LLONG_MAX);
    dp[0][goal]=0;
    for(int j=lo;j<=hi;j++) {
        int t0=(j-lo)&1,ori=color[a[j]];
        auto old=dp[t0],cur=dp[t0^1];
        fill(cur,cur+M,LLONG_MAX);
        for(int z=0;z<M;z++)if(old[z]!=LLONG_MAX){
            int h[4]={z/(W*W)-D,z/W%W-D,z%W-D,0};
            int count[4]={at[0]+h[0],at[1]+h[1],at[2]+h[2],at[3]-h[0]-h[1]-h[2]};
            int sum=s[0][count[0]]+s[1][count[1]]+s[2][count[2]]+s[3][count[3]];
            for(int c=0;c<4;c++){
                if(count[c]==len[c] || (c!=ori&&(h[c]==D||h[ori]==-D)))continue;
                int x=q[c][count[c]+1];
                if(j<L[x] || j>H[x])continue;
                int *r=req[x];
                if(r[0]>count[0]||r[1]>count[1]||r[2]>count[2]||r[3]>count[3])continue;
                int id=z+stride[c]-stride[ori];
                ll val=old[z]+1LL*sum*P[x];
                if(val<cur[id])cur[id]=val,from[j][id]=c;
            }
        }
        ++at[ori];
    }
    ll old=0;
    for(int j=lo;j<=hi;j++) old+=1LL*(u[j-1]-u[lo-1])*P[a[j]];
    ll newC=dp[(hi-lo+1)&1][goal];
    if(newC>=old)return;
    int z=goal;
    for(int j=hi;j>=lo;j--) {
        int c=from[j][z];
        z+=stride[color[a[j]]]-stride[c];
        a[j]=q[c][at[c]--];
    }
    t.rebuild(lo,hi); t.c+=newC-old;
    #ifdef CHECK
    Route cp=t;cp.count();if(cp.c!=t.c||!legal(cp))abort();
    #endif
    save();
}
void localDP(int tries,double end) {
    for(int j=0;j<tries && record<0 && seconds()<end;j++) {
        int width=min(n,64+pick(168)),l=1+pick(n-width+1);
        int mode=pick(10);
        merge4(l,l+width-1,mode<5?0:mode<7?1:mode<9?2:3);
    }
}

// 两个局部解即使有任务相差上百个位置，每条前缀上的集合差仍可能很小。
// 取两位置的包络窗，给相交的窗分配不同颜色。状态只记已到达、尚未执行的颜色。
// 常数项和已选总长度由状态确定，故每种状态只需保存费用最低的一条前缀。
void fuse(const Route& x,const Route& y,double end) {
    constexpr int W=16, M=1<<W;
    static int list[2][M],sum[2][M],who[N][W],req[N][W];
    static ll dp[2][M];
    static unsigned char way[N][M];
    int L0[N],H0[N],color[N],enter[N],leave[N];
    for(int ext=2;ext>=0;ext--) {
        int cnt[N]={};
        for(int i=1;i<=n;i++){
            L0[i]=max(L[i],min(x.pos[i],y.pos[i])-ext);
            H0[i]=min(H[i],max(x.pos[i],y.pos[i])+ext);
            ++cnt[L0[i]];--cnt[H0[i]+1];
        }
        int peak=0;
        for(int i=1;i<=n;i++) peak=max(peak,cnt[i]+=cnt[i-1]);
        if(peak<=W)break;
        if(!ext)return;
    }
    fill(leave,leave+n+1,0);
    int free=M-1;
    for(int i=1;i<=n;i++){
        free|=leave[i-1];enter[i]=0;
        for(int j=1;j<=n;j++) if(L0[j]==i) {
            int c=color[j]=__builtin_ctz(free);
            enter[i]|=1<<c;leave[H0[j]]|=1<<c;
            free^=1<<c;
            for(int k=i;k<=H0[j];k++) who[k][c]=j,req[k][c]=0;
        }
    }
    for(int i=1;i<=n;i++) for(int j:in[i])
        for(int k=L0[i];k<=H0[j];k++)req[k][color[i]]|=1<<color[j];
    fill(dp[0],dp[0]+M,LLONG_MAX);
    fill(dp[1],dp[1]+M,LLONG_MAX);
    int size=1;
    dp[0][0]=c0; list[0][0]=sum[0][0]=0;
    for(int i=1;i<=n;i++){
        if((i%4==0 || size>1000) && seconds()>=end)return;
        int a=(i-1)&1,b=a^1,ns=0;
        for(int k=0;k<size;k++) {
            int m=list[a][k],live=m|enter[i],due=live&leave[i];
            ll val=dp[a][m];
            dp[a][m]=LLONG_MAX;
            if(due&(due-1))continue;
            for(int rem=due?due:live;rem;rem&=rem-1) {
                int c=__builtin_ctz(rem);
                if(live&req[i][c]) continue;
                int u=who[i][c],next=live^(1<<c);
                ll z=val+1LL*sum[a][m]*P[u];
                if(z>=dp[b][next])continue;
                if(dp[b][next]==LLONG_MAX)list[b][ns++]=next;
                dp[b][next]=z;way[i][next]=c;sum[b][next]=sum[a][m]+O[u];
            }
        }
        size=ns;
    }
    if(dp[n&1][0]>=cheap.c)return;
    Route ans{};
    int m=0;
    for(int i=n;i>0;i--){
        int c=way[i][m];
        ans.a[i]=who[i][c];
        m=(m|(1<<c))&~enter[i];
    }
    ans.count();
    #ifdef CHECK
    if(ans.c!=dp[n&1][0] || !legal(ans))abort();
    #endif
    if(legal(ans))keep(ans);
}

inline void step(double temp) {
    int f=pick(freeCount), e=pick(16);
    int k=e<4?2:e<9?7:e<13?24:e<15?67:freeCount-1;
    int g=f+1+pick(min(k,freeCount-1));
    if(g>=freeCount) g-=freeCount;
    if(!pick(32)){
        int z=slot[f],x=a[z],hop=pick(2)?33:n;
        if(rnd()&1) drag<1>(z,1+pick(min(n-z,hop)+1),temp);
        else drag<-1>(z,1+pick(min(z-1,hop)+1),temp);
        return;
    }
    if(f>g) swap(f,g);
    int l=slot[f],r=slot[g],len=r-l+1;
    int ka=1,kc=1,mode=pick(16);
    if(mode>=6) {
        int b=pick(10)<6?1:2+pick(5);
        if(mode<13) {
            b=min(b,len-1);
            if(rnd()&1) ka=b,kc=0; else kc=b,ka=0;
        } else if(mode<15) {
            ka=kc=min(b+1,len/2);
        } else {
            ka=min(b,len/2);kc=min(1+pick(5),len-ka);
        }
    }
    int i=l+ka,j=r-kc+1;
    if((ka && H[a[l]]<l+len-ka) || (kc && L[a[r]]>r+kc-len))return;
    ll d=delta(l,i,j,r);
    if(d>0 && d>temp*table[rnd()&65535]) return;
    if(!check(l,i,j,r))return;
    apply(l,i,j,r,d);
}
}
void cheapSearch(double end) {
    using namespace Fee; seed=487312721;
    for(int i=1;i<=n;i++) if(L[cheap.a[i]]<H[cheap.a[i]]) slot[freeCount++]=i;
    if(freeCount<2) return;
    for(int i=0;i<65536;i++) table[i]=-log((i+.5)/65536.);
    double mean=double(cheap.u[n])*cheap.v[n]/(n*n);
    Route init=cheap;
    for(int run=0;seconds()<end && record<0;run++){
        Route elite=cheap;
        bool fresh=run>=4 && run%3;
        if(fresh) cheap=init;
        t=cheap;
        int batches=(run==0?14:fresh?18:6)*n;
        double high=run==0?5.5:fresh?4.5+uniform01()*9:.35+uniform01()*2;
        for(int z=0;z<batches;z++) {
            if(seconds()>=end) {keep(elite);return;}
            double temp=high*mean*exp(-7.8*z/batches);
            for(int r=0;r<512;r++) step(temp);
            save();
            if(record>=0) return;
        }
        #ifdef REPORT
        fprintf(stderr," (%.3f,%lld)",seconds(),cheap.c-B);
        #endif
        t=cheap;
        paths(end);
        if(record<0) rescueSlots(end);
        t=cheap;
        localDP(run==0?160:72,end);
        Route local=cheap;
        keep(elite);
        if(record<0 && seconds()<end) {
            fuse(elite,local,end);
            t=cheap;
            paths(end);
        }
        #ifdef REPORT
        fprintf(stderr," (%.3f,%lld)",seconds(),cheap.c-B);
        #endif
    }
}
