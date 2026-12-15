// CF2291A | legal directed relay chains | C++23, single thread
#include <algorithm>
#include <array>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
using namespace std;
using ll=long long;
using Clock=chrono::steady_clock;
constexpr int N=512;
using Tour=array<int,N>;
using Real=float;
constexpr Real BAD=-1e20f;

struct Input {
    char buf[65536]; int p=0,len=0;
    int next(){
        if(p==len){
            p=0;len=(int)fread(buf,1,sizeof buf,stdin);
            if(!len)return 0;
        }
        return buf[p++];
    }
    ll number(int scale=1){
        int c=next();while(c&&c<=32)c=next();
        ll x=0;
        while(c>='0'&&c<='9')x=x*10+c-'0',c=next();
        x*=scale;
        if(c=='.'){
            c=next();
            while(c>='0'&&c<='9')scale/=10,x+=(c-'0')*scale,c=next();
        }
        return x;
    }
} in;
struct RNG {
    uint64_t state=14358907243ULL;
    unsigned next(){
        state^=state<<7;
        state^=state>>9;
        return (unsigned)(state*0x9E3779B97F4A7C15ULL>>32);
    }
    int operator()(int n){return (uint64_t(n)*next())>>32;}
    double unit(){return (next()+0.5)*0x1p-32;}
} rng;
int n,m,O[N],P[N],L[N],H[N],Q=0,S[N][N],R[N][N];
ll B,C0=0;
vector<int> pred[N],succ[N];
void read(){
    n=in.number();ll l=in.number();B=in.number();
    for(int x=1;x<=n;x++){
        Q+=in.number(1000);O[x]=in.number();P[x]=in.number();
        C0+=l*P[x]+O[x]*in.number();
    }
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)S[i][j]=in.number(1000);
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)R[i][j]=in.number(1000);
    m=in.number();
    for(int j=0;j<m;j++){
        int x=in.number(),y=in.number();succ[x].push_back(y);pred[y].push_back(x);
    }
    for(int i=1;i<=n;i++)L[i]=in.number(),H[i]=in.number();
}
struct Value {
    ll c=C0;int d=Q,e=0;
    double f() const {return log(max(1e-30,double(d)))-double(c)/B-2e-6*e;}
    double points() const {
        int u=Q+100000*(n-1);
        return (u?100.*d/u:100.)*exp(-double(c)/B-2e-6*e);
    }
};
Value evaluate(const Tour &a){
    Value v;ll sum=0;
    for(int i=1;i<=n;i++){
        int x=a[i],y=a[i-1]; v.c+=sum*P[x];sum+=O[x];v.d+=S[y][x];v.e+=R[y][x];
    }
    return v;
}
bool legal(const Tour &a){
    int pos[N]={};
    for(int i=1;i<=n;i++){
        int x=a[i];if(x<1||x>n||pos[x]||i<L[x]||i>H[x])return false;
        for(int y:pred[x])if(!pos[y])return false;
        pos[x]=i;
    }
    return evaluate(a).c<=B;
}
struct Move {
    int i=0,j=0,k=0,h=0;
    void apply(Tour &a)const{rotate(a.begin()+i+1,a.begin()+j+1,a.begin()+k+1);}
};
double param(const char *name,double d){
    const char *p=getenv(name);return p?atof(p):d;
}
struct Solver {
    Clock::time_point start;
    double limit;
    double elapsed()const{return chrono::duration<double>(Clock::now()-start).count();}
    Tour base,cur,best,a,choice;
    Value v0,vcur,vbest;
    int pos[N],left[N],right[N];
    ll o[N],p[N];
    Real edge[N][N],w[N];
    uint64_t key[N][N],visited[1<<17],ph;
    Real mul,unit,noise;
    double D;
    long long rotations=0,nodes=0,chains=0,accepted=0,ups=0,deep=0;
    int maxdepth=0;
    Real wide=param("WIDTH",52),heat=param("HEAT",.40),amp=param("AMP",.42);
    int depth=param("DEPTH",84);
    Real balance=param("BAL",1.2);
    // Shift by row/column potentials. Closed moves have identical gain;
    // the price of leaving a particular incoming/outgoing end open changes.
    void potentials(){
        Real out[N]={},inc[N]={};
        for(int pass=0;pass<4;pass++){
            Real *row=pass%2?inc:out,*col=pass%2?out:inc;
            double avg=0;
            for(int i=1;i<=n;i++){
                int x=cur[i];
                Real first=BAD,second=BAD;
                for(int j=max(1,i-70);j<=min(n,i+70);j++){
                    if(j==i)continue;
                    int y=cur[j];
                    Real s=(pass%2?edge[y][x]:edge[x][y])-col[y]-unit*(.022f*abs(i-j));
                    if(s>first)second=first,first=s;
                    else second=max(second,s);
                }
                row[x]=clamp(.40f*(first+second),-2*unit,2*unit);
                avg+=row[x];
            }
            for(int i=1;i<=n;i++)row[i]-=avg/n;
        }
        for(int x=0;x<=n;x++)for(int y=0;y<=n;y++)edge[x][y]-=balance*(out[x]+inc[y]);
    }
    void initWeights(){
        D=max(1.,vcur.d*.001);mul=Real(D/B);
        double avg=((vcur.d-Q)*.001-2e-6*D*vcur.e)/max(n-1,1);
        double var=0;
        for(int x=0;x<=n;x++)for(int y=0;y<=n;y++)
            edge[x][y]=x&&y?S[x][y]*.001-2e-6*D*R[x][y]-avg:0;
        for(int i=1;i<n;i++){
            Real t=edge[cur[i]][cur[i+1]];var+=t*t;
        }
        unit=clamp(sqrt(var/max(1,n-1)),3.,32.);
        if(balance)potentials();
    }
    void index(int lo,int hi){
        for(int i=lo+1;i<=hi;i++){
            int x=a[i];pos[x]=i;left[i]=i-L[x];right[i]=H[x]-i;
            o[i]=o[i-1]+O[x];p[i]=p[i-1]+P[x];
        }
        for(int i=lo;i<=hi;i++)w[i]=edge[a[i]][a[i+1]];
    }
    static constexpr int KID=4,MAXD=128;
    struct Node {
        Real pri,sum;uint64_t hash;Move q;int parent,depth;
        bool operator<(const Node &r)const{return pri<r.pri;}
    } pool[KID*MAXD+2],child[KID];
    int worst,idx,level;Real gain,bound,running;
    Tour history[MAXD+1];
    Move close;
    inline ll delta(int i,int j,int k){
        return (o[k]-o[j])*(p[j]-p[i])-(o[j]-o[i])*(p[k]-p[j]);
    }
    inline void tryMove(int i,int j,int k){
        ++rotations;
        int x=a[i],y=a[j],z=a[k],u=a[i+1],v=a[j+1],t=a[k+1];
        Real e1=edge[x][v],e2=edge[y][t],e3=edge[z][u];
        Real c=-(w[i]+w[j]+w[k])-mul*delta(i,j,k);
        Real g=running+c+e1+e2+e3;
        if(g>gain&&fabs(g)>1e-3)gain=g,close={i,j,k};
        Real open=g-min(e1,min(e2,e3));
        if(open+noise<bound)return;
        open+=Real(rng.unit())*noise;
        if(open<bound)return;
        uint64_t hh=ph^key[x][u]^key[y][v]^key[z][t]^key[x][v]^key[y][t]^key[z][u];
        if(visited[hh&131071]==hh)return;
        int h=i;
        if(e2<e1)swap(e2,e1),h=k;
        if(e3<e1)swap(e3,e1),h=i+k-j;
        child[worst]={open,g,hh,{i,j,k,h},idx,level+1};
        for(int b=0;b<KID;b++)if(child[b].pri<child[worst].pri)worst=b;
        bound=child[worst].pri;
    }
    void expand(int h,int width){
        ++nodes;gain=bound=BAD;worst=0;
        for(auto &c:child)c.pri=BAD;
        int hi=min(n,h+width),lo=max(0,h-width);
        // i fixed. The left piece can move right only until a deadline
        // or its first successor. Test release times in the inner loop.
        bool blocked[N]={};
        int room=n;
        for(int j=h+1;j<hi;j++){
            room=min(room,right[j]);
            if(room==0)break;
            // A previous barrier can become internal to the left piece.
            for(int y:succ[a[j]])blocked[pos[y]]=true;
            int end=min(hi,j+room);
            for(int k=j+1;k<=end && left[k]>=j-h&&!blocked[k];k++)tryMove(h,j,k);
        }
        // k fixed: mirror image. Uses the untouched half of blocked[].
        room=n;
        for(int j=h-1;j>lo;j--){
            room=min(room,left[j+1]);
            if(room==0)break;
            for(int y:pred[a[j+1]])blocked[pos[y]]=true;
            int end=max(lo,j-room);
            for(int i=j-1;i>=end && right[i+1]>=h-j&&!blocked[i+1];i--)tryMove(i,j,h);
        }
        // j fixed. Legal rectangles form a staircase.
        int mx=hi;
        for(int i=h-1;i>=lo;i--){
            mx=min(mx,min(h+right[i+1],i+width));
            for(int y:succ[a[i+1]])mx=min(mx,pos[y]-1);
            if(mx<=h)break;
            for(int k=h+1;k<=mx;k++){
                if(left[k]<h-i){mx=k-1;break;}
                tryMove(i,h,k);
            }
        }
    }
    void chain(double t){
        ++chains;a=cur;index(0,n);
        int h=rng(n+1);
        for(int i=rng(6);i>0;i--){
            int j=rng(n+1);if(w[j]<w[h])h=j;
        }
        int width=clamp(int(wide*(0.35+1.1*rng.unit())),6,N-1);
        noise=amp*unit*(0.15+1.4*rng.unit());
        Real peak=BAD;
        int length=0;
        ph=0;
        for(int i=0;i<=n;i++)ph^=key[a[i]][a[i+1]];
        level=0;running=0;
        int size=0;
        Real tax=unit*(.02+.19*rng.unit());
        int lo=n,hi=0;
        for(idx=0;idx<min(depth,MAXD);idx++){
            visited[ph&131071]=ph;
            history[idx]=a;
            expand(h,width);
            if(peak<gain){
                peak=gain;length=level+1;choice=a;close.apply(choice);
            }
            if(peak>unit*.2f)break;
            for(auto c:child)if(c.pri>-4.f*unit){
                c.pri-=tax*c.depth;
                pool[size++]=c;push_heap(pool,pool+size);
            }
            while(size&&visited[pool[0].hash&131071]==pool[0].hash)
                pop_heap(pool,pool+size--);
            if(!size)break;
            pop_heap(pool,pool+size);
            Node nd=pool[--size];
            lo=min(lo,nd.q.i);hi=max(hi,nd.q.k);
            if(nd.parent!=idx)a=history[nd.parent];
            nd.q.apply(a);
            if(nd.parent==idx)index(nd.q.i,nd.q.k);
            else index(lo,hi);
            ph=nd.hash;level=nd.depth;running=nd.sum;h=nd.q.h;
        }
        if(!length)return;
        double temp=unit*heat*(1-t)*(1-t)*.6;
        double threshold=temp*log(rng.unit());
        if(peak<min(-1.,threshold-0.2))return;
        Value v=evaluate(choice);
        double diff=D*(v.f()-vcur.f());
        if(v.c>B||fabs(diff)<1e-8||diff<threshold)return;
        if(diff>0)note(length,v);
        cur=choice;vcur=v;accepted++;ups+=diff>0;deep+=length>=3;
        maxdepth=max(maxdepth,length);
        if(v.f()>vbest.f())vbest=v,best=cur;
    }
    // Prefix reconstruction. The cost change when appending vertex v is the
    // sum of its pairwise exchanges with unvisited earlier vertices.
    using Mask=uint64_t;
    static constexpr int K=64,MB=512;
    struct State {
        Mask mask;
        int last;
        Real score,rank;
        int par;
    } beam[K+1][MB];
    struct Cell { Mask mask;int last,id,idx; } hash[8192];
    int tick=0;
    int seq[K+2],src[K+1],low[K+1],high[K+1];
    Real g[K+2][K+2],ex[K][K];
    Mask allowedIn[K+1][5],allowedOut[K+1][5];
    Real orphan=param("ORPHAN",.75);
    Mask deps[K],can[K],due[K],bit[K+1];
    int breadth=param("BEAM",64),length=param("LEN",34);
    double bs=param("BS",-1),jitter=param("JITTER",.22);
    long long windows=0,leaves=0;
    long long beamNodes=0,beamTransitions=0;
    int beamUp=0,beamAccepted=0,recordEdges=0,recordSpan=0,recordDepth=0;
    double maxJump=0;
    void note(int chainDepth,Value v){
        int old[N]={},broken=0,dis=0;
        for(int i=1;i<=n;i++)old[cur[i]]=i;
        for(int i=1;i<=n;i++){
            if(i>1)broken+=old[choice[i-1]]+1!=old[choice[i]];
            dis=max(dis,abs(old[choice[i]]-i));
        }
        recordEdges=max(recordEdges,broken);
        recordSpan=max(recordSpan,dis);
        recordDepth=max(recordDepth,chainDepth);
        maxJump=max(maxJump,v.points()-vcur.points());
    }
    void reconstruct(double t){
        if(n<2)return;
        ++windows;
        const int len=clamp(int(length*(0.6+0.8*rng.unit())),2,min(63,n));
        const int sign=rng(2)?1:-1;
        const int off=rng(n-len+1)+(sign==1?0:len+1);
        const int b=clamp(breadth,2,MB);
        const Mask full=(1ULL<<len)-1;
        for(int i=0;i<=len+1;i++)seq[i]=cur[off+sign*i];
        for(int i=0;i<=len;i++)bit[i]=1ULL<<i;
        for(int i=0;i<len;i++){
            int x=seq[i+1];deps[i]=0;
            low[i]=sign==1?L[x]-off:off-H[x];
            high[i]=sign==1?H[x]-off:off-L[x];
            src[i]=x;
        }
        for(int i=0;i<len;i++)pos[src[i]]=i;
        for(int i=0;i<len;i++){
            int x=src[i];
            for(int y:(sign==1?pred[x]:succ[x])){
                if(pos[y]<i&&src[pos[y]]==y)deps[i]|=bit[pos[y]];
            }
            for(int j=0;j<i;j++){
                int y=src[j];
                ex[i][j]=mul*sign*(P[x]*O[y]-O[x]*P[y]);
            }
            can[i]=due[i]=0;
            for(int j=0;j<len;j++){
                if(low[j]<=i+1)can[i]|=bit[j];
                if(high[j]<=i+1)due[i]|=bit[j];
            }
        }
        auto profit=[&](int i,int j){
            return sign==1?edge[seq[i]][seq[j+1]]:edge[seq[j+1]][seq[i]];
        };
        Real alpha=.15+.7*rng.unit();
        for(int i=0;i<=len;i++)for(int j=0;j<=len;j++)
            g[i][j]=profit(i,j)-alpha*profit(i,i)-(1-alpha)*profit(j,j);
        Real penalty=unit*.55;
        for(int i=0;i<=len;i++)for(int k=0;k<5;k++)
            allowedIn[i][k]=allowedOut[i][k]=0;
        for(int i=0;i<=len;i++)for(int j=0;j<=len;j++){
            if(i>0&&j<len&&(i==j+1||(deps[i-1]&bit[j])||low[i-1]>=high[j]))continue;
            for(int k=0;k<5;k++)if(g[i][j]>-(k+.5f)*penalty){
                allowedIn[j][k]|=bit[i];allowedOut[i][k]|=bit[j];break;
            }
        }
        Real pen=orphan*penalty*(.30+.5*rng.unit());
        // At each layer merge identical (remaining set, tail) and keep a
        // bounded number of competing histories.
        int count=1;
        beam[0][0]={full,0,0,0,0};
        Real randmag=unit*jitter*(.3+1.4*rng.unit());
        int bestAt=0,bestWho=-1;
        Real bestGain=BAD;
        for(int depth=0;depth<len;depth++){
            ++tick;
            State *dst=beam[depth+1];
            int cnt=0,worst=0;
            Real cut=BAD;
            for(int r=0;r<count;r++){
                const State s=beam[depth][r];
                Mask todo=can[depth]&s.mask,urgent=due[depth]&s.mask;
                if(urgent)todo&=urgent;
                if(urgent&(urgent-1))continue;
                ++beamNodes;
                while(todo){
                    int x=countr_zero(todo);todo&=todo-1;
                    if(deps[x]&s.mask)continue;
                    ++beamTransitions;
                    Real profit=s.score+g[s.last][x];
                    Mask left=s.mask^bit[x],earlier=left&(bit[x]-1);
                    for(;earlier;earlier&=earlier-1)profit+=ex[x][countr_zero(earlier)];
                    if(left==(full&(-2ULL<<depth))){
                        ++leaves;
                        Real gain=profit+g[x+1][depth+1];
                        if(gain>bestGain&&fabs(gain)>1.e-3){
                            bestGain=gain;bestAt=depth;bestWho=r;
                            seq[len+1]=x;
                        }
                    }
                    Real rank=profit+randmag*Real(rng.unit());
                    if(rank<cut)continue;
                    Mask out=(left<<1)|bit[x+1],inc=left|bit[len];
                    int loss=0;
                    for(Mask q=out&~inc;q;q&=q-1){
                        Mask *t=allowedOut[countr_zero(q)];
                        int k=0;while(k<5&&!(t[k]&inc))k++;
                        loss+=k;
                    }
                    for(Mask q=inc&~out;q;q&=q-1){
                        Mask *t=allowedIn[countr_zero(q)];
                        int k=0;while(k<5&&!(t[k]&out))k++;
                        loss+=k;
                    }
                    rank-=loss*pen;
                    if(rank<cut)continue;
                    Cell &h=hash[((left*0x9E3779B97F4A7C15ULL)^(x*0x75af31859befd124ULL))>>51];
                    int id;
                    if(h.id==tick&&h.mask==left&&h.last==x&&dst[h.idx].mask==left&&dst[h.idx].last==x+1){
                        id=h.idx;
                        if(dst[id].score>=profit)continue;
                    }else{
                        id=cnt<b?cnt++:worst;
                        h={left,x,tick,id};
                    }
                    dst[id]={left,x+1,profit,rank,r};
                    if(cnt==b&&(cut==BAD||id==worst)){
                        worst=0;cut=dst[0].rank;
                        for(int j=1;j<b;j++)if(dst[j].rank<cut)cut=dst[j].rank,worst=j;
                    }
                }
            }
            if(!cnt)break;
            count=cnt;
        }
        Real peak=bestGain;
        int who=bestWho;
        double temp=unit*heat*(1-t)*(1-t)*.45;
        double threshold=temp*log(rng.unit());
        if(who<0||peak<threshold-.1)return;
        choice=cur;int changes=seq[len+1]!=bestAt;
        choice[off+sign*(bestAt+1)]=src[seq[len+1]];
        for(int i=bestAt;i>=1;i--){
            State s=beam[i][who];
            changes+=i!=s.last;
            choice[off+sign*i]=seq[s.last];who=s.par;
        }
        Value v=evaluate(choice);
        double diff=D*(v.f()-vcur.f());
        if(v.c>B||fabs(diff)<1e-8||diff<threshold)return;
        if(diff>0)note(0,v);
        cur=choice;vcur=v;beamAccepted++;beamUp+=diff>0;
        if(v.f()>vbest.f())vbest=v,best=cur;
    }
    void solve(){
        best=cur=base;vbest=vcur=v0=evaluate(base);
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)
            key[i][j]=(uint64_t(rng.next())<<32)|rng.next();
        initWeights();
        double progress=0,refresh=.16;bool back=false;
        double blocked=0;
        for(int i=1;i<=n;i++)blocked+=L[base[i]]==i||H[base[i]]==i;
        blocked/=n;
        double beamFraction=bs<0?(blocked>.15?.97:blocked>.05?.45:blocked>.025?.19:.035):bs;
        double beamTime=0;
        while((progress=elapsed()/limit)<1){
            if(progress>refresh)refresh+=.16,initWeights();
            if(!back&&progress>.83)back=true,cur=best,vcur=vbest;
            if(beamTime<beamFraction*progress*limit){
                double before=elapsed();
                reconstruct(progress);
                beamTime+=elapsed()-before;
            }
            else chain(progress);
        }
        if(!legal(best)){fprintf(stderr,"INTERNAL: infeasible result\n");abort();}
        int old[N]={},shared=0,changed=0,maxdis=0;
        for(int i=1;i<=n;i++)old[base[i]]=i;
        for(int i=1;i<=n;i++){
            int dis=abs(i-old[best[i]]);
            maxdis=max(maxdis,dis);changed+=dis!=0;
            if(i>1)shared+=old[best[i]]==old[best[i-1]]+1;
        }
        fprintf(stderr,"time=%.5f unit=%.2f base=%.9f end=%.9f gain=%.9f chains=%lld nodes=%lld rot=%lld acc=%lld up=%lld deep=%lld maxdepth=%d changed=%d span=%d edges=%d windows=%lld leaves=%lld ",
            elapsed(),unit,v0.points(),vbest.points(),vbest.points()-v0.points(),chains,nodes,rotations,accepted,ups,deep,maxdepth,changed,maxdis,n-1-shared,windows,leaves);
        fprintf(stderr,"beamsec=%.5f bnodes=%lld trans=%lld bacc=%d bup=%d jumpEdges=%d jumpSpan=%d jumpDepth=%d jumpPoints=%.8f\n",
                beamTime,beamNodes,beamTransitions,beamAccepted,beamUp,recordEdges,recordSpan,recordDepth,maxJump);
        for(int i=1;i<=n;i++)printf("%d%c",best[i],i==n?'\n':' ');
    }
} solver;
int main(int argc,char**argv){
    solver.start=Clock::now();if(argc!=3)return 2;
    solver.limit=max(1e-8,atof(argv[2]));
    read();FILE *f=fopen(argv[1],"r");if(!f)return 3;
    for(int i=1;i<=n;i++)if(fscanf(f,"%d",&solver.base[i])!=1)return 4;
    fclose(f);if(!legal(solver.base))return 5;
    solver.solve();
}
