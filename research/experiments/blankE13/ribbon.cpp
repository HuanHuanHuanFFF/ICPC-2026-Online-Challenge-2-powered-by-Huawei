#define RIBBON
#include "port.cpp"
namespace ribbon {
int twins;
int constrained[N],nc;
bool sparse;
struct Node:State{
    int x,y; // -1 = one gap
    int bad;
    float tabu;
    U dirty[8];
    // The live part of every array is overwritten by the parent copy below.
    Node() {}
    void mark(){
        if(!sparse)return;
        memset(dirty,0,sizeof(dirty));
        for(int q=0;q<nc;q++){
            int j=loc[constrained[q]];
            dirty[j>>6]|=U(1)<<(j&63);
        }
    }
    bool legal(int i,int j,int k)const{
        if(!sparse)return feasible(*this,i,j,k);
        if(!nc)return true;
        int chunk=(i+1)>>6;
        U v=dirty[chunk]&(~U(0)<<((i+1)&63));
        while(true){
            while(v){
                int p=(chunk<<6)+countr_zero(v);
                if(p>k)return true;
                int x=old[at[p]];
                if(p<=j){
                    if(p+k-j>H[x])return false;
                    for(int y:succ[x]){
                        int t=loc[oldpos[y]];
                        if(t>j&&t<=k)return false;
                    }
                }else if(p-j+i<L[x])return false;
                v&=v-1;
            }
            if(++chunk>(k>>6))return true;
            v=dirty[chunk];
        }
    }
    void fromParent(const Node& s,int i,int j,int k){
        copyrot(at,s,i,j,k);
        memcpy(loc.data(),s.loc.data(),(n+1)*sizeof(int));
        memcpy(so.data(),s.so.data(),(n+1)*sizeof(int));
        memcpy(sp.data(),s.sp.data(),(n+1)*sizeof(int));
        for(int p=i+1;p<=k;p++){
            int z=at[p];
            loc[z]=p;
            so[p]=so[p-1]+O[old[z]];
            sp[p]=sp[p-1]+P[old[z]];
        }
        mark();
    }
};
struct Step {
    int id,i,j,k,a,b,u,v,x,y,bad;
    float profit,merit,tabu;
    U key;
};
bool byMerit(const Step& a,const Step& b){return a.merit>b.merit;}
struct Bank{
    vector<Step> buf;
    int capacity;
    float lim;
    void init(int count){
        capacity=count;
        lim=capacity?-25*scale:1.e15f;
        buf.clear();
    }
    void add(const Step& t){
        buf.push_back(t);
        if(int(buf.size())>=4*capacity){
            int h=2*capacity;
            nth_element(buf.begin(),buf.begin()+h,buf.end(),byMerit);
            lim=buf[h].merit;
            buf.resize(h);
        }
    }
} one,two;
vector<Node> src,dst;
int lo[N],hi[N],tab[N][N];
int maxBad,penalty;
float tabs[N][N];
constexpr int TABSIZE=1<<16;
U dupe[TABSIZE];
int combine,shadow,haul;
float sal[N];
void setup(const Perm& a,const Eval& e,float bias,float shake){
    old=a;
    float W=Q+e.gain;
    unit=W/B;
    float mean=0;
    for(int i=0;i<=n;i++)oldpos[a[i]]=i;
    nc=0;
    for(int i=1;i<=n;i++){
        int x=a[i];
        if(L[x]>1 || H[x]<n || !succ[x].empty())constrained[nc++]=i;
        lo[x]=L[x];hi[x]=H[x];
        for(int y:pred[x])lo[x]=max(lo[x],oldpos[y]+1);
        for(int y:succ[x])hi[x]=min(hi[x],oldpos[y]-1);
    }
    sparse=nc*3<n;
    auto price=[&](int x,int y){return float(100-S[x][y]+.002*W*R[x][y]);};
    float own[N];
    for(int i=1;i<n;i++)mean+=(own[i]=price(a[i],a[i+1]));
    mean/=max(n-1,1);
    scale=0;
    for(int i=1;i<n;i++)scale+=abs(own[i]-mean);
    scale=max(1.f,scale/n);
    own[0]=own[n]=mean;
    for(int i=0;i<=n;i++){
        port[i].out[K-1]={1e20f,0};
        port[i].in[K-1]={1e20f,0};
        for(int h=0;h<K-1;h++)port[i].out[h]=port[i].in[h]={1e20f,0};
    }
    auto put=[](Arc* h,float p,int y){
        if(p>=h[K-1].profit)return;
        int k=K-1;
        for(;k && p<h[k-1].profit;k--)h[k]=h[k-1];
        h[k]={p,y};
    };
    int so[N]={},sp[N]={};
    for(int i=1;i<=n;i++){
        so[i]=so[i-1]+O[a[i]];
        sp[i]=sp[i-1]+P[a[i]];
    }
    for(int i=0;i<=n;i++){
        int x=a[i];
        for(int j=0;j<=n;j++){
            int y=a[j+1];
            g[i][j]=.5f*(own[i]+own[j])-(x&&y?price(x,y):mean);
            tabs[i][j]=tab[x][y]>=sweeps?scale*3.f:0.f;
            if(i==j||x==y)continue;
            if(x&&y&&(L[x]+1>H[y] || H[x]+1<L[y]))continue;
            int dz=i-j;
            float q=-g[i][j]+tabs[i][j]+scale*bias*min(14.f,.00025f*dz*dz);
            if(x&&y && (lo[x]+1>hi[y]||hi[x]+1<lo[y]))q+=3*scale;
            if(haul && q<8*scale && x&&y){
                // Cost of making i -> j+1 by moving either endpoint alone.
                // Typical cargo shares that price between two long links.
                int p=sp[j]-sp[i],o=so[j]-so[i];
                float cx=unit*(1LL*o*P[x]-1LL*p*O[x]);
                float cy=unit*(1LL*p*O[y]-1LL*o*P[y]);
                int tx=j+(i>j),ty=i+(i<j);
                if(hi[x]<tx || lo[x]>tx)cx+=4*scale;
                if(hi[y]<ty || lo[y]>ty)cy+=4*scale;
                q+=.05f*haul*clamp(min(cx,cy),-3*scale,7*scale);
            }
            if(shake>0 && q<scale*12)q+=shake*scale*frnd();
            put(port[i].out,q,j);
            put(port[j].in,q,i);
        }
    }
    for(int i=0;i<=n;i++)sal[i]=(clamp(port[i].in[0].profit,-2*scale,3*scale)
        -clamp(port[i].out[0].profit,-2*scale,3*scale))*.05f*shadow;
}
Result best,alt;
float bestValue,altValue,noise;
struct Patch {
    Perm a;float value;
    int i,j;
};
vector<Patch> patches;
float prevBest[N];
int prevFrom[N];
void pack(){
    if(patches.size()<2)return;
    sort(patches.begin(),patches.end(),[](const Patch& a,const Patch& b){return a.j<b.j;});
    int h=0;
    for(int j=0;j<=n;j++){
        prevBest[j]=j?prevBest[j-1]:0;prevFrom[j]=-1;
        for(;h<int(patches.size()) && patches[h].j==j;h++){
            auto& q=patches[h];
            float value=q.value+(q.i?prevBest[q.i-1]:0);
            if(value>prevBest[j]){
                prevBest[j]=value;
                prevFrom[j]=h;
            }
        }
    }
    if(prevBest[n]<=bestValue+.00001f)return;
    Perm merged=old;
    for(int j=n;j>=0;){
        if(prevFrom[j]==-1){j--;continue;}
        auto& p=patches[prevFrom[j]];
        copy(p.a.begin()+p.i+1,p.a.begin()+p.j+1,merged.begin()+p.i+1);
        j=p.i-1;
    }
    Eval ne=evaluate(merged);
    if(ne.f>best.e.f){
        int changes=0;
        for(int i=0;i<=n;i++)changes+=old[oldpos[merged[i]]+1]!=merged[i+1];
        if(trace)fprintf(stderr,"pack best=%.3f merge=%.3f edges=%d\n",bestValue,prevBest[n],changes);
        bestValue=prevBest[n];
        best={merged,ne,changes,bestValue};
    }
}
int nrot;
int spl=1;
inline void act(int id,const Node& s,int a,int b,int w,int h){
    // x0 -> y0, x1 -> y1, x2 -> y2 rotate their destinations.
    // Exactly the chosen *paid* edges contribute profit; any other connection
    // merely defines the tentative order used for transport and feasibility.
    int p=s.loc[s.u],l=s.loc[a],r=s.loc[b];
    int i,j,k;
    if(p<l && l<r)i=p,j=l,k=r;
    else if(l<r && r<p)i=l,j=r,k=p;
    else if(r<p && p<l)i=r,j=p,k=l;
    else return;
    int u=s.u,v=s.v;
    float c=s.profit-unit*s.delta(i,j,k);
    float g0=g[u][w], g1=g[a][h], g2=g[b][v];
    float close=c+g0+g1+g2;
    float hi1=close-min({g0,g1,g2});
    float hi2=c+max({g0,g1,g2});
    if(close<=altValue && close<=(combine?0.f:bestValue) && hi1<=one.lim && hi2<=two.lim)return;
    int bad=s.bad;
    if(!maxBad){
        if(!s.legal(i,j,k))return;
    }else{
        for(int z=i+1;z<=k;z++){
            int x=old[s.at[z]];
            auto invalid=[&](int p){return p<L[x]||p>H[x];};
            bad+=invalid(z<=j?z+k-j:z-j+i)-invalid(z);
            for(int y:succ[x]){
                int p=s.loc[oldpos[y]];
                if(z<=j)bad+=(p>j&&p<=k);
                else bad-=(p>i&&p<=j);
            }
            if(bad>maxBad+s.bad)return;
        }
        if(bad>maxBad)return;
    }
    float debt=bad*scale*penalty*.1f;
    nrot++;
    float f0=tabs[u][w],f1=tabs[a][h],f2=tabs[b][v];
    float f=s.tabu+f0+f1+f2;
    if(!bad && (close>(combine?0.f:bestValue) || close-f>altValue)){
        Perm slot,sol{};
        copyrot(slot,s,i,j,k);
        int changes=0;
        for(int z=1;z<=n;z++){
            sol[z]=old[slot[z]];
            changes+=slot[z]!=slot[z-1]+1;
        }
        changes+=slot[n]!=n;
        if(changes){
            if(combine && close>0 && patches.size()<4096){
                int l=0,r=n;
                while(l<n && slot[l+1]==l+1)l++;
                while(r>0 && slot[r]==r)r--;
                patches.push_back({sol,close,l,r});
            }
            if(close>bestValue || close-f>altValue){
                Eval val=evaluate(sol);
                if(val.f>best.e.f){
                    best={sol,val,changes,close};
                    bestValue=close;
                }
                if(close-f>altValue && val.f>-1.e30){
                    alt={sol,val,changes,close};
                    altValue=close-f;
                }
            }
        }
    }
    U z0=tag[u][w], z1=tag[a][h], z2=tag[b][v];
    U all=s.key^z0^z1^z2;
    auto pay2=[&](int x,int y,float gp,float ft,U ky){
        if(x==y)return;
        float q=close-gp,tabu=f-ft;
        float cost=q-tabu-debt+sal[x]-sal[y];
        if(cost<=one.lim)return;
        U hash=all^ky;
        if(dupe[hash&(TABSIZE-1)]==hash)return;
        dupe[hash&(TABSIZE-1)]=hash;
        one.add({id,i,j,k,a,b,x,y,-1,-1,bad,q,cost+(noise?noise*frnd():0),tabu,hash});
    };
    if(hi1>one.lim){
        pay2(u,w,g0,f0,z0);
        pay2(a,h,g1,f1,z1);
        pay2(b,v,g2,f2,z2);
    }
    if(hi2<=two.lim)return;
    auto pay1=[&](int x,int y,int ex,int ey,float gp,float ft,U ky){
        if(x==y||ex==ey)return;
        float q=c+gp,tabu=s.tabu+ft;
        float cost=q-tabu-debt+sal[x]-sal[y]+sal[ex]-sal[ey];
        if(cost<=two.lim)return;
        U hash=all^ky;
        if(dupe[hash&(TABSIZE-1)]==hash)return;
        dupe[hash&(TABSIZE-1)]=hash;
        two.add({id,i,j,k,a,b,x,y,ex,ey,bad,q,cost+(noise?noise*frnd():0),tabu,s.key^ky});
    };
    if(u!=w)pay1(a,h,b,v,g0,f0,z0);
    if(a!=h)pay1(b,v,u,w,g1,f1,z1);
    if(b!=v)pay1(u,w,a,h,g2,f2,z2);
}
void advance(Bank& p){
    sort(p.buf.begin(),p.buf.end(),byMerit);
    gen++;
    int count=0;
    for(auto& t:p.buf){
        if(t.x<0){
            if(gapstamp[t.u][t.v]==gen)continue;
            gapstamp[t.u][t.v]=gen;
        }else{
            int u=t.u+t.x,v=t.v+t.y;
            if(gapstamp[u%N][v%N]==gen)continue;
            gapstamp[u%N][v%N]=gen;
        }
        const Node& s=src[t.id];
        Node& q=dst.emplace_back();
        q.u=t.u;q.v=t.v;q.x=t.x;q.y=t.y;
        q.key=t.key;q.profit=t.profit;
        q.tabu=t.tabu;q.bad=t.bad;
        q.used=s.used;
        q.used[t.a]=q.used[t.b]=1;
        q.fromParent(s,t.i,t.j,t.k);
        if(++count==p.capacity)break;
    }
}
void scan(const Perm& a,const Eval& e,float bias,float pert,float shake){
    sweeps++;
    setup(a,e,bias,shake);
    best={a,e,0,0};bestValue=0;
    patches.clear();
    alt=best;altValue=-scale*4;
    noise=pert*scale;
    src.resize(n+1);
    for(int i=0;i<=n;i++){
        Node& s=src[i];
        s.u=s.v=i;s.x=s.y=-1;s.profit=s.tabu=0;
        s.used.reset();s.used[i]=1;s.key=0;s.bad=0;
        if(i==0){
            iota(s.at.begin(),s.at.end(),0);
            s.loc.fill(0);s.so.fill(0);s.sp.fill(0);
            s.rebuild(old);
        }else{
            s.at=src[0].at;s.loc=src[0].loc;s.so=src[0].so;s.sp=src[0].sp;
        }
        s.mark();
    }
    if(trace)fprintf(stderr,"pass %d t=%.4f\n",sweeps,elapsed());
    for(int d=1;d<=depth && !src.empty();d++){
        one.init(d<depth?width:0);two.init(d<depth?twins:0);
        memset(dupe,0,sizeof(dupe));
        nrot=0;
        for(int id=0;id<(int)src.size();id++){
            if(!(id&127) && elapsed()>=seconds)return;
            const Node& s=src[id];
            states++;
            int u=s.u,v=s.v;
            if(s.x<0){
                for(int k=0;k<K;k++){
                    int a=port[u].out[k].to;
                    if(s.used[a])continue;
                    for(int h=0;h<K;h++){
                        int b=port[v].in[h].to;
                        if(!s.used[b])act(id,s,a,b,a,b);
                        if(d>1){
                            b=port[a].out[h].to;
                            if(!s.used[b])act(id,s,a,b,a,b);
                        }
                    }
                    if(twins && spl){
                        for(int h=1;h<=spl;h++)for(int b:{a+h,u-h,a-h,u+h}){
                            if(b>=0 && b<=n && !s.used[b])act(id,s,a,b,a,b);
                        }
                    }
                }
                if(d>1)for(int k=0;k<K;k++){
                    int b=port[v].in[k].to;
                    if(s.used[b])continue;
                    for(int h=0;h<K;h++){
                        int a=port[b].in[h].to;
                        if(!s.used[a])act(id,s,a,b,a,b);
                    }
                }
            }else{
                int x=s.x,y=s.y;
                auto visit=[&](int a){
                    if(s.used[a])return;
                    int z=s.loc[a]-s.loc[u];
                    int r=s.loc[x]-s.loc[u];
                    if(z<0)z+=n+1;
                    if(r<0)r+=n+1;
                    if(z<r)act(id,s,a,x,a,y);
                    else act(id,s,x,a,y,a);
                };
                for(int k=0;k<K;k++)for(int a:{port[u].out[k].to,port[v].in[k].to,port[x].out[k].to,port[y].in[k].to})visit(a);
                for(int j=1;j<=spl*2;j++)for(int z:{s.loc[u],s.loc[x]}){
                    if(z+j<=n)visit(s.at[z+j]);
                    if(z-j>=0)visit(s.at[z-j]);
                }
            }
        }
        dst.clear();
        advance(one); advance(two);
        src.swap(dst);
        if(trace)fprintf(stderr," d%2d rot %d legal %d + %d best %.3f alt %.3f t=%.4f\n",d,nrot,(int)one.buf.size(),(int)two.buf.size(),bestValue,altValue,elapsed());
    }
}
}
Perm runRibbon(Perm a){
    using namespace ribbon;
    Eval e=evaluate(a),first=e,bestEval=e;
    Perm result=a;
    width=clamp(env("WW",140),1,800);
    twins=clamp(env("TT",180),0,800);
    K=clamp(env("KK",8),1,min(KMAX,n));
    depth=clamp(env("DEP",12),1,100);
    trace=env("TRACE",0);
    int epochs=env("EP",100000),walk=env("WALK",1);
    spl=env("SPL",1);
    maxBad=env("BAD",0);
    penalty=env("PEN",15);
    combine=env("PACK",1);shadow=env("SHADOW",4);
    haul=env("HAUL",9);
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)tag[i][j]=rnd();
    dst.reserve(width+twins+n+1);src.reserve(width+twins+n+1);
    int stall=0;
    while(elapsed()<seconds && sweeps<epochs && n>2){
        float b=stall?.25f+frnd()*1.4f:.5f;
        float noise=stall?.2f+frnd()*1.6f:0;
        scan(a,e,b,noise,.25f*noise);
        pack();
        auto& r=best.e.f>e.f+1e-12?best:alt;
        if(r.e.f>bestEval.f+1e-12){
            ngood++;
            stall=0;
            bestEval=r.e;result=r.a;
            maxchange=max(maxchange,r.changed);
        }else stall++;
        if(trace)fprintf(stderr,"step %d +%.3f edges %d best %.6f\n",sweeps,r.linear,r.changed,(bestEval.f-first.f)*1000);
        if(!walk && r.linear<=0)continue;
        if(stall>10){
            a=result;e=bestEval;stall=1;
        }else{
            for(int i=0;i<=n;i++){
                if(old[oldpos[r.a[i]]+1]!=r.a[i+1])
                    tab[r.a[i]][old[oldpos[r.a[i]]+1]]=sweeps+4;
            }
            a=r.a;e=r.e;
        }
    }
    fprintf(stderr,"ribbon t=%.4f epochs=%d states=%lld improvements=%d Kmax=%d dF=%.6f\n",elapsed(),sweeps,states,ngood,maxchange,(bestEval.f-first.f)*1000);
    return result;
}
#ifndef PORTFOLIO
int main(int argc,char** argv){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    if(argc<3)return 1;
    read();
    Perm a{};
    ifstream in(argv[1]);
    for(int j=1;j<=n;j++)if(!(in>>a[j]))return 1;
    if(evaluate(a).f<-1e30)return 2;
    seconds=atof(argv[2]);
    t0=Clock::now();
    Perm result=runRibbon(a);
    for(int i=1;i<=n;i++)cout<<result[i]<<(i==n?'\n':' ');
}
#endif
