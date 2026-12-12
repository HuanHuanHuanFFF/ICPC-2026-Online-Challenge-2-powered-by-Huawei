// Simultaneous reinsertion of two arbitrary segments into a fixed backbone.
// For the order A < B: before A, backbone jobs require zero shift; between
// A,B they require shift |A|; after B the shift is |A|+|B|. A violation of
// the middle shift clears the current prefix maximum. Thus a linear scan
// suffices for the unrestricted two-gap tangent maximum (before budget).
namespace twoGaps {
using defect::tab;
struct Block{
    int l,r,d,first,last;
    ll o,p;
    int left,right,low,high;
    bool afterOther;
};
struct Choice{
    int first,i,j;
    double value;
    ll cost;
};
int seq[N],where[N],m,cap,endAt;
Block b[2];
ll ol[N],pr[N];
double unit;
long long tries,changes,swaps,far,hasBoth,better;
inline double val(int x,int y){return tab[x][y].value;}
inline bool init(int l1,int d1,int l2,int d2){
    if(l2<l1)swap(l1,l2),swap(d1,d2);
    if(l1+d1>l2||l1<1||l2+d2>n+1)return false;
    m=0;cap=n;endAt=0;
    for(int i=1;i<=n;++i){
        int x=cur.a[i];
        if(i>=l1&&i<l1+d1)where[x]=-1;
        else if(i>=l2&&i<l2+d2)where[x]=-2;
        else{
            seq[++m]=x;where[x]=m;
            if(lo[x]>m)cap=min(cap,m-1);
            if(hi[x]<m+d1+d2)endAt=m;
            ol[m]=ol[m-1]+len[x];pr[m]=pr[m-1]+price[x];
        }
    }
    cap=min(m,cap);
    seq[m+1]=0;
    for(int a=0;a<=1;++a){
        int l=a?l2:l1,d=a?d2:d1;
        Block &t=b[a];
        t={l,l+d-1,d,cur.a[l],cur.a[l+d-1],0,0,0,m,0,n,false};
        for(int i=l;i<l+d;++i){
            int x=cur.a[i];
            t.o+=len[x];t.p+=price[x];
            t.low=max(t.low,lo[x]-1-(i-l));
            t.high=min(t.high,hi[x]-1-(i-l));
            for(int y:pred[x]){
                if(where[y]==a-2)t.afterOther=true;
                t.left=max(t.left,where[y]);
            }
            for(int y:succ[x])if(where[y]>0)t.right=min(t.right,where[y]-1);
        }
    }
    return true;
}
struct Term{
    double gain;
    ll extra;
};
inline Term single(const Block &x,int i){
    int l=seq[i],r=seq[i+1];
    double g=val(l,x.first)+val(x.last,r)-val(l,r);
    return {g,ol[i]*x.p-pr[i]*x.o};
}
inline Term joint(const Block &a,const Block &c,int i,int j){
    Term u=single(a,i),v=single(c,j);
    double g=u.gain+v.gain;
    if(i==j)g+=val(a.last,c.first)+val(seq[i],seq[j+1])-val(a.last,seq[j+1])-val(seq[i],c.first);
    return {g,u.extra+v.extra+a.o*c.p};
}
void rebuild(Route &s,int first,int i,int j){
    int at=0;
    auto put=[&](const Block &x){
        for(int p=x.l;p<=x.r;++p)s.a[++at]=cur.a[p];
    };
    for(int p=0;p<=m;++p){
        if(p)s.a[++at]=seq[p];
        if(p==i)put(b[first]);
        if(p==j)put(b[first^1]);
    }
    s.measure();
}
Choice scan(double noiseLevel,bool forceBoth){
    Choice answer{-1,0,0,-INF,0};
    int home[2]={b[0].l-1,b[1].l-1-b[0].d};
    Term old=joint(b[0],b[1],home[0],home[1]);
    for(int e=0;e<2;++e){
        auto &a=b[e],&c=b[e^1];
        if(a.afterOther)continue;
        int l=max(a.left,a.low),r=min({cap,a.right,a.high});
        int l2=max({endAt,c.left,c.low-a.d}),r2=min(c.right,c.high-a.d);
        if(l>r||l2>r2||l>r2)continue;
        double price=-INF;
        int which=-1;
        Term previous{};
        for(int j=l;j<=r2;++j){
            if(j>l && (lo[seq[j]]>j+a.d||hi[seq[j]]<j+a.d))price=-INF,which=-1;
            if(j>=l2&&(!forceBoth||j!=home[e^1])){
                auto emit=[&](int i,Term curPair,double noiseA){
                    ll dc=curPair.extra-old.extra;
                    if(dc>budget-cur.cost)return;
                    double diff=curPair.gain-old.gain-dc*unit;
                    double z=diff+noiseA+noiseLevel*globalSearch::gumbel[rnd(16384)];
                    if(z>answer.value)answer={e,i,j,z,dc};
                };
                if(which>=0){
                    Term v=single(c,j);
                    emit(which,{previous.gain+v.gain,previous.extra+v.extra+a.o*c.p},
                         price-(previous.gain-previous.extra*unit));
                }
                if(j<=r&&(!forceBoth||j!=home[e]))emit(j,joint(a,c,j,j),0);
            }
            if(j<=r&&(!forceBoth||j!=home[e])){
                Term u=single(a,j);
                double v=u.gain-u.extra*unit+noiseLevel*globalSearch::gumbel[rnd(16384)];
                if(v>price)which=j,price=v,previous=u;
            }
        }
    }
    return answer;
}
void tryPair(int radius,int size,double temp,int partner,bool forceBoth){
    ++tries;
    int h=rnd(n+1),other=0;
    auto weak=[](int p){return tab[cur.a[p]][cur.a[p+1]].credit;};
    int t=rnd(6);
    for(int i=0;i<t;++i){int y=rnd(n+1);if(weak(y)>weak(h))h=y;}
    int d1=1+rnd(size),d2=1+rnd(size);
    int l1=clamp(h+1-(rnd(2)?d1:0),1,n-d1+1);
    if(!partner){
        other=clamp(h+rnd(radius*2+1)-radius,0,n);
    }else{
        bool rev=rnd(2);
        int x=cur.a[rev?l1:l1+d1-1];
        const auto &v=rev?goodPrev[x]:goodNext[x];
        if(v.empty())return;
        other=pos[v[rnd(min(12,int(v.size())))]]-int(!rev);
    }
    int l2=clamp(other+1-(rnd(2)?d2:0),1,n-d2+1);
    if(!init(l1,d1,l2,d2))return;
    Choice result=scan(temp*.40,forceBoth);
    if(result.first<0)return;
    Route x;
    rebuild(x,result.first,result.i,result.j);
#ifdef DOUBLE_CHECK
    assert(rescue13::valid(x)&&x.cost==cur.cost+result.cost);
#endif
    if(x.a==cur.a)return;
    double delta=(x.value()-cur.value())/edgeScale;
    if(delta>-temp*noise[rnd(16384)]){
        ++changes;
        swaps+=result.first;
        far+=abs(l1-l2)>24;
        hasBoth+=result.i!=b[result.first].l-1-result.first*b[0].d &&
                 result.j!=b[result.first^1].l-1-(result.first^1)*b[0].d;
        better+=x.value()>bestValue;
        cur=x;
        refresh(1,n);
        record(cur);
    }
}
void run(double until,int strategy,int length,double hot){
    cur=best;
    refresh(1,n);
    defect::priceEdges(best.quality);
    unit=defect::unitCost;
    double begin=elapsed();
    tries=changes=swaps=far=hasBoth=better=0;
    for(double t=begin;t<until;t=elapsed()){
        double temp=hot*exp(-3*(t-begin)/(until-begin));
        for(int i=0;i<64;++i)
            tryPair(19+rnd(55),length,temp,strategy&1,strategy&2);
    }
}
}
