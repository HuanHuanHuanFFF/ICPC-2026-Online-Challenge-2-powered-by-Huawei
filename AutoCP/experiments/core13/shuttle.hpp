// State: a path of size m and a floating string H of size h=n-m. Its
// virtual insertion gap g is used only for pricing. Intermediates need not
// admit a legal closure. Replacing an arbitrary substring B by H holds B
// next; the reference permutation is P,H,B,Q with B immediately after H.
namespace shuttle {
using namespace defect;
double value[N][N];
int ban[N][N],stamp;
struct Counters {
    long long roots,layers,valid,progress,multi,steps,accepted,attempts;
    double high,cum;
}logbook;
struct Core {
    int m,h,g;
    int a[N],f[N];
    // Paid seam gain & reference expense relative to the original order
    double gain;
    ll diff;
    void forget(int i){ban[a[i]][a[i+1]]=stamp;}
    void start(int p,int q,const Route &base,double v){
        h=q-p;m=n-h;g=p;gain=v;diff=0;
        for(int i=0;i<=m+1;++i)a[i]=base.a[i+(i>p?h:0)];
        for(int j=1;j<=h;++j)f[j]=base.a[p+j];
        const auto &r=base.a;
        ban[r[p]][r[p+1]]=ban[r[q]][r[q+1]]=stamp;
    }
    void expel(int l,int r,ll dc,double v){
        int t[N],b=r-l;
        forget(l);forget(r);
        copy(a+l+1,a+r+1,t);
        memmove(a+l+h+1,a+r+1,(m-r+1)*sizeof(int));
        copy(f+1,f+h+1,a+l+1);
        copy(t,t+b,f+1);
        g=l+h;m+=h-b;h=b;gain=v;diff=dc;
    }
    Route land(int j){
        Route out;
        for(int i=1;i<=j;++i)out.a[i]=a[i];
        copy(f+1,f+h+1,out.a.begin()+j+1);
        copy(a+j+1,a+m+1,out.a.begin()+j+h+1);
        out.measure();
        return out;
    }
};
inline void init(int quality){
    priceEdges(quality);
    float row[N],col[N];
    fill_n(row,n+1,-1e30f);fill_n(col,n+1,-1e30f);
    for(int x=0;x<=n;++x)for(int y=0;y<=n;++y){
        float v=tab[x][y].value;
        row[x]=max(row[x],v);col[y]=max(col[y],v);
    }
    for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)
        value[x][y]=tab[x][y].value-.5*(row[x]+col[y]);
}
bool runOne(double temp,int mode){
    ++stamp;++logbook.roots;
    const auto &a=cur.a;
    int k=mode==1?3:mode==2?6:mode==3?19:mode==4?40:mode==5?7:mode==6?16:mode==7?9:22;
    k=min(k,n/3);
    int p=choose(0,n),l=-1,r=-1;
    double z=-INF,opening=0.;
    for(int j=max(0,p-k);j<=min(n,p+k);++j)if(j!=p){
        int x=min(j,p),y=max(j,p);
        double v=value[a[x]][a[y+1]]-value[a[x]][a[x+1]]-value[a[y]][a[y+1]];
        double score=v+(.08+temp*.34)*rolls[rnd(16384)];
        if(score>z)z=score,opening=v,l=x,r=y;
    }
    if(l<0||opening< -2)return false;
    Core s;
    s.start(l,r,cur,opening);
    double high=-temp*noise[rnd(16384)];
    int depth=0;
    Route result;
    int code[N];
    for(int layer=1;layer<=(mode==5?18:9);++layer){
        ++logbook.layers;
        ll d[N],le=0,pr=0;
        int xy=0,yx=s.m;
        for(int i=1;i<=s.h;++i){
            int x=s.f[i];
            code[x]=-1;
            le+=len[x];pr+=price[x];
            xy=max(xy,lo[x]-i);yx=min(yx,hi[x]-i);
        }
        int first=0,last=s.m;
        d[0]=0;
        for(int i=1;i<=s.m;++i){
            int x=s.a[i];
            code[x]=i;
            d[i]=d[i-1]+len[x]*pr-price[x]*le;
            if(i+s.h>hi[x])first=i;
            if(i<lo[x])last=min(last,i-1);
            if(i>hi[x]||i+s.h<lo[x])last=-1;
        }
        int low=0,up=s.m;
        for(int j=1;j<=s.h;++j){
            int x=s.f[j];
            for(int y:pred[x])if(code[y]!=-1)low=max(low,code[y]);
            for(int y:succ[x])if(code[y]!=-1)up=min(up,code[y]-1);
        }
        double left[N],right[N];
        int A=s.f[1],B=s.f[s.h];
        int i0=max(0,max(low,xy)-k),i1=min(up,yx);
        ll zero=s.diff-d[s.g];
        for(int j=i0;j<=min(s.m,i1+k);++j){
            int x=s.a[j],y=s.a[j+1];
            double old=value[x][y],u=value[x][A],v=value[B][y];
            if(j>=max({low,first,xy})&&j<=min({up,last,yx})){
                ll dc=zero+d[j];
                double net=s.gain+u+v-old-dc*unitCost;
                if(net>high&&cur.cost+dc<=budget){
                    ++logbook.valid;
                    Route t=s.land(j);
#ifdef SHUTTLE_CHECK
                    assert(rescue13::valid(t)&&t.cost==cur.cost+dc);
                    double test=-dc*unitCost;
                    for(int i=0;i<=n;++i)test+=value[t.a[i]][t.a[i+1]]-value[a[i]][a[i+1]];
                    assert(abs(test-net)<1.e-6);
#endif
                    if(t.a!=a)result=t,high=net,depth=layer;
                }
            }
            left[j]=ban[x][A]==stamp?-INF:u-old;
            right[j]=ban[B][y]==stamp?-INF:v-old;
        }
        if(high>1e-6)break;
        double bestMove=-INF,paid=0.;
        int take=-1,to=-1;
        ll moved=0;
        double sigma=mode==6?.025:mode==7?.18:.073+temp*.3;
        int q[N],front=0,back=0,index=i0;
        double key[N];
        // Partial gain is separable. For l fixed, feasible r lie in
        // [max(l+1,low,xy),l+k]. Slide a deque of perturbed right arms.
        for(int i=i0;i<=i1;++i){
            for(;index<min(s.m,i+k);){
                ++index;
                key[index]=right[index]+sigma*rolls[rnd(16384)];
                while(back>front&&key[q[back-1]]<key[index])--back;
                q[back++]=index;
            }
            while(front<back&&q[front]<max({low,xy,i+1}))++front;
            if(front==back)continue;
            int j=q[front];
            ll dc=zero+d[i];
            double net=s.gain+left[i]+key[j]-dc*unitCost+sigma*rolls[rnd(16384)];
            if(net>bestMove)bestMove=net,paid=s.gain+left[i]+right[j],take=i,to=j,moved=dc;
        }
        if(take<0||bestMove< -1.8)break;
        ++logbook.attempts;
        s.expel(take,to,moved,paid);
    }
    if(!depth)return false;
    ++logbook.accepted;logbook.steps+=depth;
    double trueGain=(result.value()-cur.value())/edgeScale;
    logbook.cum+=trueGain;
    if(trueGain>1.e-6){
        ++logbook.progress;logbook.multi+=depth>1;logbook.high+=trueGain;
    }
    cur=result;refresh(1,n);record(result);
    return true;
}
void run(double until,int width,int mode){
    double start=elapsed();
    cur=best;refresh(1,n);init(best.quality);
    for(double t=start;t<until;t=elapsed()){
        double stage=(t-start)/(until-start);
        double temp=.26*exp(-2.32*stage);
        if(mode>=8&&rnd(6)<(mode==8?3:5)){
            int p=choose(0,n),k=rnd(10);
            descend(p,12,k<3?-1-rnd(5):k<6?19:10,.7+.03*rnd(11),.038+.14*temp,temp,width);
        }else runOne(temp,mode);
    }
}
}
