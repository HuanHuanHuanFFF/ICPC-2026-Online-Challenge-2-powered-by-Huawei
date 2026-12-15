// Reconnection of two interlaced cut-transpositions. Each moving arm can
// itself close and reopen at a different directed cut. Exact skew interaction
// between the arms is the determinant of the two chord vectors.
namespace chord13 {
int steps,moves,good,flips;
struct Span {int lo,hi,limit;};
Span tab[N][N];
float t[N][N],beta;
ll det(int i,int j,int k,int l){
    return (sumLen[k]-sumLen[i])*(sumPrice[l]-sumPrice[j])
         - (sumPrice[k]-sumPrice[i])*(sumLen[l]-sumLen[j]);
}
inline void prepare(const Route &s){
    const auto &v=s.a;
    for(int j=1;j<=n;++j){
        int l=-n,r=n,z=n+1;
        for(int i=j-1;i>=0;--i){
            int x=v[i+1];
            l=max(l,lo[x]-i-1);r=min(r,hi[x]-i-1);
            for(int y:succ[x])if(pos[y]>j)z=min(z,pos[y]);
            tab[i][j]={l,r,z};
        }
    }
    beta=.001f*s.quality/budget;
    float f=s.quality*2.e-9f;
    for(int i=0;i<=n;++i)for(int j=1;j<=n+1;++j){
        auto e=edge[v[i]][v[j]];
        t[i][j]=.001f*e.gain-f*e.risk;
    }
}
struct Arm {
    int u,v,c;
    float bonus;
    int lo,hi;
};
struct Options {
    int count;
    Arm list[48];
};
Options arms[N][48];
inline void ready(int cap){
    for(int i=0;i<n;++i)for(int j=i+1;j<=min(n,i+cap);++j){
        auto &s=arms[i][j-i];
        Span z=tab[i][j];
        s.count=1;s.list[0]={i+1,j,i,0.f,z.lo,z.hi};
        float wrap=t[j][i+1];
        for(int k=i+1;k<j;++k){
            auto a=tab[i][k],b=tab[k][j];
            if(a.limit<=j)continue;
            int x=max(a.lo-j+k,b.lo+k-i),y=min(a.hi-j+k,b.hi+k-i);
            if(x>y)continue;
            float g=wrap-t[k][k+1]+beta*float(det(i,k,k,j));
            s.list[s.count++]={k+1,k,k,g,x,y};
        }
    }
}
struct Best {float q;int c;};
inline Best orientation(int i,int j,int shift,int a,int b){
    auto &s=arms[i][j-i];Best best{-1.e20f,-1};
    for(int h=0;h<s.count;++h){
        auto &x=s.list[h];
        if(x.lo>shift||x.hi<shift)continue;
        float z=t[a][x.u]+t[x.v][b]+x.bonus;
        if(z>best.q)best={z,x.c};
    }
    return best;
}
struct Take {int i,j,k,l,x,y;};
void apply(Route &s,Take u){
    auto [i,j,k,l,x,y]=u;
    auto p=s.a.begin()+1;
    rotate(p+i,p+x,p+j);
    rotate(p+k,p+y,p+l);
    rotate(p+i,p+k,p+l);
    rotate(p+i+l-k,p+j+l-k,p+l);
}
bool scan(int cap,int radius,double until){
    cur=best;refresh(1,n);
    prepare(cur);ready(cap);
    ++steps;
    auto &v=cur.a;
    float most=1e-4f;Take win{};
    for(int i=0;i+3<=n;++i){
        if(!(i&7)&&elapsed()>until)break;
        for(int k=i+2;k<=min(n-1,i+radius);++k){
            int lim=min(cap,n-k);
            for(int j=i+1;j<=min(k-1,i+cap);++j){
                int last=min({k+lim,tab[i][j].limit-1,tab[j][k].limit-1,k+j-i+tab[j][k].hi});
                int from=max(k+1,k+j-i+tab[j][k].lo);
                for(int l=from;l<=last;++l){
                    Best b=orientation(k,l,i-k,i,j+1);
                    if(b.c<0)continue;
                    Best a=orientation(i,j,l-j,k,l+1);
                    if(a.c<0)continue;
                    float z=a.q+b.q-t[i][i+1]-t[j][j+1]-t[k][k+1]-t[l][l+1]
                            +beta*float(det(i,j,k,l));
                    if(z>most)most=z,win={i,j,k,l,a.c,b.c};
                }
            }
        }
    }
    if(!win.l)return false;
    Route s=cur;
    apply(s,win);s.measure();
    assert(abs((s.value()-cur.value())*cur.quality*.001-most)<1.+.1*most);
    assert(rescue13::valid(s));
    if(s.value()<=bestValue||s.cost>budget)return false;
    record(s);
    ++moves;
    flips+=win.x!=win.i||win.y!=win.k;
    return true;
}
void run(double until,int argc=0,char**argv=nullptr){
    int cap=argc>0?atoi(argv[0]):8;
    int radius=argc>1?atoi(argv[1]):75;
    while(elapsed()<until){
        if(!scan(cap,radius,until)){
            if(cap>=24)break;
            radius=min(n,radius*2);
            cap=min(24,cap*2);
        }
    }
    cerr<<flips<<" ";
}
}
