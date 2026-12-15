// 对连续原区间同时保留两个开口，不在中途强迫两端立即接回原序。
// 原序两侧各可取一至三个任务，逐块从任一端并入。仅闭合时使用真实费用、收益与风险。
namespace Open {
constexpr int W=40, D=3;
struct Path {
    ll cost;
    int l,r,f,z,g,e,lo,hi;
    int parent,packet;
    double inside,key;
};
struct Packet {
    int f,z,o,p,lo,hi,g,e,minNext,maxPrev;
    ll c;
    double loss;
    int a[D],len;
    bool good;
};
static Packet pool[N*D*2];
static Path history[N*(W+1)];
static vector<Path> pend[D+1];
static int oldG[N],oldE[N];
static ll oldC[N];
static double oldLoss[N];
void decode(const Route& from,double until,int packetSize=D){
    if(seconds()>=until)return;
    Route t=from;
    int tot=0;
    for(auto& v:pend)v.clear();
    for(int j=1;j<=n;j++){
        int x=t.a[j-1],y=t.a[j];
        oldC[j]=oldC[j-1]+1LL*t.u[j-1]*P[y];
        oldG[j]=oldG[j-1]+S[x][y];
        oldE[j]=oldE[j-1]+R[x][y];
        oldLoss[j]=oldLoss[j-1]+original[x][y];
        pend[1].push_back({0,j,j,y,y,0,0,L[y],H[y],-1,-1,0,0});
        for(int cnt=1;cnt<=packetSize && j+cnt<=n+1;cnt++)for(int rev=0;rev<(cnt==1?1:2);rev++){
            Packet &p=pool[(j*D+cnt-1)*2+rev];
            p={};p.lo=1;p.hi=n-cnt+1;p.len=cnt;p.good=true;p.minNext=n+1;
            for(int h=0;h<cnt;h++){
                int id=p.a[h]=t.a[j+(rev?cnt-1-h:h)];
                p.lo=max(p.lo,L[id]-h);p.hi=min(p.hi,H[id]-h);
                for(int b:out[id]){
                    if(t.pos[b]>=j+cnt)p.minNext=min(p.minNext,t.pos[b]);
                    else if(rev)p.good=false;
                }
                for(int b:in[id])if(t.pos[b]<j)p.maxPrev=max(p.maxPrev,t.pos[b]);
                p.c+=1LL*p.o*P[id];p.o+=O[id];p.p+=P[id];
                if(h){
                    int a=p.a[h-1];
                    p.g+=S[a][id];p.e+=R[a][id];p.loss+=original[a][id];
                }
            }
            p.f=p.a[0];p.z=p.a[cnt-1];
        }
    }
    // 只合并完整摘要相同的路径。排序是启发式，受束宽限制可能丢弃全局最优。
    auto sig=[](const Path&x){return tuple{x.l,x.f,x.z,x.cost,x.g,x.e,x.lo,x.hi};};
    auto higher=[&](const Path&x,const Path&y){
        if(x.key!=y.key)return x.key>y.key;
        return sig(x)<sig(y);
    };
    for(int len=1;len<=n;len++){
        if(seconds()>=until)break;
        auto& layer=pend[len%(D+1)];
        if(len>1)sort(layer.begin(),layer.end(),higher);
        int first=tot;
        for(const Path &s:layer){
            if(len>1 && tot-first>=W)break;
            if(tot>first && len>1 && sig(s)==sig(history[tot-1]))continue;
            int id=tot++;
            history[id]=s;
            int l=s.l,r=s.r;
            if(len>1 && s.lo<=l && l<=s.hi){
                int a=t.a[l-1],b=t.a[r+1];
                ll c=t.c+s.cost-(oldC[r]-oldC[l-1]-1LL*t.u[l-1]*(t.v[r]-t.v[l-1]));
                int g=t.g+s.g+S[a][s.f]+S[s.z][b]-(oldG[r]-oldG[l-1])-S[t.a[r]][b];
                int e=t.e+s.e+R[a][s.f]+R[s.z][b]-(oldE[r]-oldE[l-1])-R[t.a[r]][b];
                if(c<=B && g*exp(-double(c)/B-.000002*e)>record){
                    Route answer=t;
                    int i=l,j=r,h=id;
                    while(history[h].parent>=0){
                        int k=history[h].packet;
                        auto &p=pool[k>>1];
                        int dest=k&1?i:j-p.len+1;
                        if(k&1)i+=p.len;else j-=p.len;
                        for(int a=0;a<p.len;a++)answer.a[dest+a]=p.a[a];
                        h=history[h].parent;
                    }
                    answer.a[i]=history[h].f;
                    answer.count();
                    if(i==j && answer.c==c && answer.g==g && answer.e==e && legal(answer))keep(answer);
                }
            }
            for(int cnt=1;cnt<=packetSize;cnt++)for(int left:{0,1}){
                int start=left?l-cnt:r+1;
                if(start<1 || start+cnt>n+1)continue;
                int L0=min(l,start),R0=max(r,start+cnt-1);
                ll old=oldC[R0]-oldC[L0-1]-1LL*t.u[L0-1]*(t.v[R0]-t.v[L0-1]);
                for(int rev=0;rev<(cnt==1?1:2);rev++){
                    int k=(start*D+cnt-1)*2+rev;
                    auto &p=pool[k];
                    if(!p.good)continue;
                    for(int head:{0,1}){
                        if(left && !head && p.minNext<=r)continue;
                        if(!left && head && p.maxPrev>=l)continue;
                        int lo=head?max(p.lo,s.lo-cnt):max(s.lo,p.lo-len);
                        int hi=head?min(p.hi,s.hi-cnt):min(s.hi,p.hi-len);
                        if(lo>hi)continue;
                        int a=head?p.z:s.z,b=head?s.f:p.f;
                        ll cost=s.cost+p.c+(head?1LL*p.o*(t.v[r]-t.v[l-1]):1LL*p.p*(t.u[r]-t.u[l-1]));
                        double loss=s.inside+p.loss+original[a][b];
                        double key=oldLoss[R0]-oldLoss[L0]-loss-slope*(cost-old);
                        pend[(len+cnt)%(D+1)].push_back({cost,L0,R0,head?p.f:s.f,head?s.z:p.z,
                            s.g+p.g+S[a][b],s.e+p.e+R[a][b],lo,hi,id,k*2+head,loss,key});
                    }
                }
            }
        }
        layer.clear();
    }
}
}

