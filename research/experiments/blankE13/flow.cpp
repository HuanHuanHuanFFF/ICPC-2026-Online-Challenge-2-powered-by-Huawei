// Left-to-right bounded transshipment DP. A state describes unfinished pulls
// in the next 64 jobs and a live directed end. No intermediate route required.
#define RIBBON
#include "port.cpp"
namespace flow{
constexpr int HT=65536;
struct Node {
    U mask;
    int last,base,par;
    float score,rank,plain;
};
struct Ptr {short last,par;};
int leftW[N],rightW[N],byDue[N],nextAt[N],heads[N],pos[N];
float reward[N][N],cheapOut[N],cheapIn[N],salary[N];
int cP[N],cO[N];
U need[N];
int seen[HT],stamp;
int memo[HT];
vector<Ptr> path;
vector<Node> cur,tmp;
int kth[N][64];
int maxspan,prices,idle;
bool rev;
int WID;
struct Strand{
    U mask;
    int last,idx;
    float profit;
};
inline U reverseBits(U);
int team;
vector<Strand> halves[2][N];
vector<Ptr> fpath;
void keep(int step){
    if(!team)return;
    auto& h=halves[rev][step];
    h.clear();h.reserve(team+1);
    for(int i=0;i<int(cur.size());i++){
        auto& s=cur[i];
        int d=step+1-s.base;
        if(d>27)continue;
        U m=(s.mask << (32-d))|((1ULL<<(32-d))-1);
        if((m>>(32-d))!=s.mask)continue;
        int last=rev?n+1-s.last:s.last;
        h.push_back({rev?reverseBits(m):m,last,i,s.plain});
    }
    if(h.size()>size_t(team)){
        nth_element(h.begin(),h.begin()+team,h.end(),[](auto& a,auto& b){return a.profit>b.profit;});
        h.resize(team);
    }
}
int spread,age,fwd,globalpay,tilt;
float ramp[N][N],openEnd[N][N],scarcity[N];
int bestEnd[N][N];
long long expanded,generated;
void setup(const Perm& perm, const Eval& e, float bias){
    old=perm;
    if(rev)reverse(old.begin()+1,old.begin()+n+1);
    for(int i=0;i<=n;i++)pos[old[i]]=i;
    float mean=0,w=Q+e.gain;
    unit=w/B*(rev?-1.f:1.f);
    auto edge=[&](int x,int y){
        if(rev)swap(x,y);
        return float(100-S[x][y]+.002*w*R[x][y]);
    };
    for(int i=1;i<n;i++)mean+=(salary[i]=edge(old[i],old[i+1]));
    mean/=max(1,n-1);
    scale=0;
    for(int i=1;i<n;i++)scale+=abs(salary[i]-mean);
    scale=max(1.f,scale/n);
    salary[n]=salary[0]=mean;
    for(int i=1;i<=n;i++){
        int x=old[i];
        cP[i]=cP[i-1]+P[x];cO[i]=cO[i-1]+O[x];
        leftW[i]=rev?n+1-H[x]:L[x];
        rightW[i]=rev?n+1-L[x]:H[x];
        byDue[i]=0;
        need[i]=0;
        for(int q:rev?succ[x]:pred[x]){
            if(i-pos[q]<64)need[i]|=1ULL<<(i-pos[q]);
        }
    }
    for(int i=1;i<=n;i++){
        int x=old[i];
        for(int q:rev?succ[x]:pred[x])leftW[i]=max(leftW[i],leftW[pos[q]]+1);
    }
    for(int i=n;i>=1;i--){
        int x=old[i];
        for(int q:rev?pred[x]:succ[x])rightW[i]=min(rightW[i],rightW[pos[q]]-1);
        byDue[i]=i;
    }
    sort(byDue+1,byDue+n+1,[](int a,int b){return rightW[a]<rightW[b];});
    for(int i=0;i<=n;i++){
        cheapOut[i]=cheapIn[i]=-1.e8f;
    }
    for(int i=0;i<=n;i++){
        pair<float,int> list[N];
        for(int j=0;j<=n;j++){
            int x=old[i],y=old[j+1];
            float v=.5f*(salary[i]+salary[j])-(x&&y?edge(x,y):mean);
            reward[i][j]=v;
            int dx=i-j;
            float key=v-scale*bias*.00045f*dx*dx;
            if(i==j||x==y||abs(dx)>=maxspan||(x&&y&&(leftW[i]+1>rightW[j+1]||rightW[i]+1<leftW[j+1])))key=-1.e7f;
            if(y==0)key=-1.e7f;
            list[j]={-key,j+1};
            cheapOut[i]=max(cheapOut[i],key);
            cheapIn[j]=max(cheapIn[j],key);
        }
        nth_element(list,list+K,list+n+1);
        for(int z=0;z<K;z++)kth[i][z]=list[z].second;
    }
    for(int i=0;i<=n;i++){
        cheapOut[i]=clamp(cheapOut[i],-3*scale,2*scale);
        cheapIn[i]=clamp(cheapIn[i],-3*scale,2*scale);
        scarcity[i]=.5f*(cheapOut[i]-cheapIn[i]);
    }
    if(tilt)for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)reward[i][j]+=.1f*tilt*(scarcity[j]-scarcity[i]);
    auto ship=[&](int step,int t){
        if(step>=t)return 0.f;
        return unit*(1LL*O[old[t]]*(cP[t-1]-cP[step-1])-1LL*P[old[t]]*(cO[t-1]-cO[step-1]));
    };
    if(fwd){
        for(int s=1;s<=n;s++){
            float transit[N];
            for(int j=max(1,s-64);j<=min(n,s+64);j++)transit[j]=ship(s,j);
            for(int j=max(0,s-64);j<=min(n,s+64);j++){
                float h=-4*scale;
                for(int z=0;z<K;z++){
                    int y=kth[j][z];
                    if(abs(s-y)>63||y>n||leftW[y]>s+6||rightW[y]<s)continue;
                    h=max(h,reward[j][y-1]-transit[y]);
                }
                openEnd[s][j]=min(2*scale,h);
                if(j<n && leftW[j+1]<=s && rightW[j+1]>=s)
                    h=max(h,-ship(s,j+1));
                ramp[s][j]=min(h,2*scale);
            }
        }
    }
}
inline U reverseBits(U x){
    x=((x>>1)&0x5555555555555555ULL)|((x&0x5555555555555555ULL)<<1);
    x=((x>>2)&0x3333333333333333ULL)|((x&0x3333333333333333ULL)<<2);
    x=((x>>4)&0x0F0F0F0F0F0F0F0FULL)|((x&0x0F0F0F0F0F0F0F0FULL)<<4);
    return __builtin_bswap64(x);
}
Result solve(const Perm& a,const Eval& e,float bias,float rent,float dual,float jitter){
    sweeps++;
    setup(a,e,bias);
    path.resize((n+1)*WID);
    cur={{0,0,1,0,0,0,0}};
    if(team)for(int i=1;i<=n;i++)halves[rev][i].clear();
    float best=0;
    int end=0,link=-1;
    float debt=rent*scale;
    Result ret{a,e,0,0};
    int endDue=0,startDue=1;
    int cap[128][128];
    for(int step=1;step<=n;step++){
        if(!(step&15) && elapsed()>seconds)break;
        ++stamp;
        tmp.clear();
        while(endDue<n && rightW[byDue[endDue+1]]<=step)endDue++;
        while(startDue<=endDue && byDue[startDue]<step-64)startDue++;
        U due=0;
        for(int d=startDue;d<=endDue;d++){
            int j=byDue[d];
            if(step-j<64)due|=1ULL<<(step-j);
        }
        int root=-1;
        if(spread)memset(cap,0,sizeof(cap));
        for(int id=0;id<(int)cur.size();id++){
            const auto& s=cur[id];
            int l=s.last,b=s.base;
            U mask=s.mask;
            U toTry=(mask<<1)|1;
            if(l+1>=b && l+1-b<64)toTry|=1ULL<<(l+1-b);
            for(int k=0;k<K;k++){
                unsigned dz=kth[l][k]-b;
                if(dz<64)toTry|=1ULL<<dz;
            }
            toTry&=~mask;
            if(n-b<63)toTry&=(1ULL<<(n+1-b))-1;
            U must=reverseBits(due)>>(63-step+b);
            must&=~mask;
            if(must){
                if(must&(must-1))continue;
                toTry=must;
            }
            U rm=reverseBits(mask);
            expanded++;
            for(U q=toTry;q;q&=q-1){
                int d=countr_zero(q),z=b+d;
                if(step<leftW[z])continue;
                if((need[z] & ((1ULL<<d)-1+(1ULL<<d))) & ~(rm>>(63-d)))continue;
                U m=mask|(1ULL<<d);
                int jump=countr_one(m);
                int nb=b+jump;
                m=jump==64?0:m>>jump;
                int holes=popcount(m&~(m<<1));
                float profit=s.score+reward[l][z-1];
                if(d){
                    int x=old[z],p=0,o=0;
                    U low=(1ULL<<d)-1;
                    U prior=mask&low;
                    if(popcount(prior)*2<=d){
                        p=cP[z-1]-cP[b-1];o=cO[z-1]-cO[b-1];
                        for(U v=prior;v;v&=v-1){
                            int y=old[b+countr_zero(v)];
                            p-=P[y];o-=O[y];
                        }
                    }else{
                        for(U v=~prior&low;v;v&=v-1){
                            int y=old[b+countr_zero(v)];
                            p+=P[y];o+=O[y];
                        }
                    }
                    profit-=unit*(1LL*O[x]*p-1LL*P[x]*o);
                }
                float rank=profit-debt*holes;
                if(dual!=0){
                    float h=0;
                    if(z+1!=nb)h+=cheapIn[nb-1];
                    for(U v=m&~(m<<1);v;v&=v-1)h+=cheapOut[nb+countr_zero(v)-1];
                    for(U v=m&~(m>>1);v;v&=v-1){
                        int y=nb+countr_zero(v);
                        if(y!=z)h+=cheapIn[y];
                    }
                    rank+=dual*h;
                }
                if(fwd && step<n && abs(step+1-z)<=64){
                    bool free=z+1>=nb && (z+1-nb>=64 || !(m>>(z+1-nb)&1));
                    rank+=.1f*fwd*(free?ramp[step+1][z]:openEnd[step+1][z]);
                }
                if(age && m){
                    int ds=step+1-nb;
                    int far=64-countl_zero(m);
                    rank-=scale*age*.0001f*(ds*ds+far*far);
                }
                if(!m && profit+reward[z][step]>best){
                    best=profit+reward[z][step];end=step;link=id;
                    ret.a[0]=z;
                }
                if(jitter)rank+=jitter*scale*frnd();
                bool home=m==0 && z==step;
                U hash=(m^(m>>27)^(U(z)*0x85ebca6bULL))*0x9e3779b97f4a7c15ULL;
                int idx=hash>>48;
                while(seen[idx]==stamp){
                    auto& t=tmp[memo[idx]];
                    if(t.mask==m && t.last==z)break;
                    idx=(idx+1)&(HT-1);
                }
                int at;
                if(seen[idx]!=stamp){
                    seen[idx]=stamp;
                    at=memo[idx]=tmp.size();
                    tmp.emplace_back();
                }else{
                    at=memo[idx];
                    if(tmp[at].score>=profit)continue;
                }
                if(home)root=at;
                tmp[at]={m,z,nb,id,profit,rank,s.plain+profit-s.score-.1f*tilt*(scarcity[z-1]-scarcity[l])};
                generated++;
            }
        }
        if(root<0)break;
        tmp[root].rank=1e30;
        if(spread && tmp.size()>size_t(WID)){
            for(int z=0;z<int(tmp.size());z++){
                auto& t=tmp[z];
                int& r=cap[t.base&127][t.last&127];
                if(!r || tmp[r-1].rank<t.rank){
                    if(r)tmp[r-1].rank-=scale*spread*.1f;
                    r=z+1;
                }else t.rank-=scale*spread*.1f;
            }
        }
        if(tmp.size()>size_t(WID)){
            nth_element(tmp.begin(),tmp.begin()+WID,tmp.end(),[](auto& a,auto& b){return a.rank>b.rank;});
            tmp.resize(WID);
        }
        cur.swap(tmp);
        keep(step);
        for(int z=0;z<int(cur.size());z++)path[step*WID+z]={(short)cur[z].last,(short)cur[z].par};
    }
    if(team && !rev)fpath=path;
    if(end){
        Perm p=old;
        p[end]=old[ret.a[0]];
        for(int step=end-1;step>=1;step--){
            Ptr h=path[step*WID+link];
            p[step]=old[h.last];link=h.par;
        }
        int changed=0;
        for(int i=0;i<=n;i++)if(old[pos[p[i]]+1]!=p[i+1])changed++;
        if(rev)reverse(p.begin()+1,p.begin()+n+1);
        Eval ne=evaluate(p);
        if(ne.f>e.f+1e-12)ret={p,ne,changed,best};
        else ret={a,e,0,0};
        if(trace)fprintf(stderr,"epoch %d score %.3f exact %.3f edges %d t %.4f\n",sweeps,best,(ne.f-e.f)*(Q+e.gain),changed,elapsed());
    }
    return ret;
}
// Join opposite prefixes plus a bridge of at most three unassigned tasks.
// Each half charged for A-before-B inversions, so refund them once.
Result meet(const Perm& a,const Eval& e,Result r){
    float W=Q+e.gain;
    float unit=W/B;
    auto price=[&](int i,int j){return float(100-S[a[i]][a[j]]+.002*W*R[a[i]][a[j]]);};
    auto edge=[&](int i,int j){return .5f*(price(i,i+1)+price(j-1,j))-price(i,j);};
    float best=r.linear;
    int found=0;
    for(int k=1;k<n;k++){
        if(!(k&31) && elapsed()>seconds)break;
        for(int d=0;d<=3 && k+d<n;d++){
            for(const auto& f:halves[0][k])for(const auto& b:halves[1][n-k-d]){
                U x=f.mask,y=b.mask<<d;
                if(x&y)continue;
                U rem=~(x|y);
                if(popcount(rem)!=d || (rem&31))continue;
                int todo[3]{},cnt=0;
                for(U z=rem;z;z&=z-1)todo[cnt++]=k-31+countr_zero(z);
                if(d && (todo[0]<1 || todo[d-1]>n))continue;
                int from=f.last,to=b.last;
                float gain=f.profit+b.profit;
                int lastA=63-countl_zero(x);
                int firstB=countr_zero(y);
                if(firstB<lastA){
                    ll val=0;
                    int pa=0,oa=0;
                    for(int j=lastA;j>=firstB;j--){
                        int t=k-31+j;
                        if(t<1 || t>n)continue;
                        int z=a[t];
                        if(x>>j&1)pa+=P[z],oa+=O[z];
                        if(y>>j&1)val+=1LL*oa*P[z]-1LL*pa*O[z];
                    }
                    gain+=unit*val;
                }
                do{
                    float total=gain;
                    int v=from;
                    for(int i=0;i<d;i++){
                        total+=edge(v,todo[i]);
                        v=todo[i];
                        for(int j=0;j<i;j++)if(todo[j]>v){
                            int l=a[todo[j]],q=a[v];
                            total-=unit*(1LL*O[l]*P[q]-1LL*P[l]*O[q]);
                        }
                    }
                    total+=edge(v,to);
                    if(total<=best+.0001f)continue;
                    Perm p{};
                    int u=f.idx;
                    for(int i=k;i>=1;i--){
                        auto z=fpath[i*WID+u];p[i]=a[z.last];u=z.par;
                    }
                    u=b.idx;
                    for(int i=n-k-d;i>=1;i--){
                        auto z=path[i*WID+u];p[n+1-i]=a[n+1-z.last];u=z.par;
                    }
                    for(int i=0;i<d;i++)p[k+1+i]=a[todo[i]];
                    Eval ne=evaluate(p);
                    if(ne.f>r.e.f+1e-12){
                        int changed=0;
                        Perm succ{};
                        for(int j=0;j<=n;j++)succ[a[j]]=a[j+1];
                        for(int j=0;j<=n;j++)changed+=succ[p[j]]!=p[j+1];
                        r={p,ne,changed,total};
                        best=total;
                        found++;
                    }
                }while(next_permutation(todo,todo+d));
            }
        }
    }
    if(trace && found)fprintf(stderr,"meet %.4f edges %d\n",r.linear,r.changed);
    return r;
}
}
Perm runFlow(Perm a){
    using namespace flow;
    Eval e=evaluate(a),initial=e;
    K=clamp(env("KK",9),1,min(40,n));
    WID=clamp(env("WW",200),2,700);
    trace=env("TRACE",0);
    maxspan=env("SPAN",64);
    spread=env("SPREAD",20);
    age=env("AGE",5);
    fwd=env("FWD",6);
    tilt=env("TILT",4);
    team=clamp(env("JOIN",48),0,100);
    int cap=env("EP",1000),rent0=env("RENT",-1),dual0=env("DUAL",-99);
    Result hold;
    while(elapsed()<seconds && sweeps<cap){
        rev=sweeps&1;
        float bias=.3f+1.6f*frnd();
        float rent=rent0<0?.8f+frnd()*2.8f:rent0*.1f;
        float dual=dual0==-99?-.1f+frnd()*.7f:dual0*.1f;
        auto r=solve(a,e,bias,rent,dual,sweeps<2?0.f:frnd());
        if(team){
            if(!rev){hold=r;continue;}
            if(hold.e.f>r.e.f)r=hold;
            r=meet(a,e,r);
        }
        if(r.changed){
            a=r.a;e=r.e;
            ngood++;maxchange=max(maxchange,r.changed);
        }
    }
    if(team && sweeps%2 && hold.e.f>e.f){a=hold.a;e=hold.e;}
    fprintf(stderr,"flow t=%.4f epochs=%d states=%lld moves=%lld improvements=%d Kmax=%d dF=%.6f\n",elapsed(),sweeps,expanded,generated,ngood,maxchange,(e.f-initial.f)*1000);
    return a;
}
#ifndef PORTFOLIO
int main(int argc,char**argv){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    if(argc<3)return 1;
    read();
    Perm a{};ifstream src(argv[1]);
    for(int i=1;i<=n;i++)if(!(src>>a[i]))return 1;
    if(evaluate(a).f<-1.e20)return 1;
    seconds=atof(argv[2]);t0=Clock::now();
    a=runFlow(a);
    for(int i=1;i<=n;i++)cout<<a[i]<<(i==n?'\n':' ');
}
#endif
