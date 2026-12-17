// T48. Exact, fixed-root five-port reconnection screen. Every reversal is
// charged either to a two-hop arm, to the fixed triple, or to one determinant.
namespace Pentagon{
using namespace Junction;
constexpr L NEG=-(1LL<<59);
constexpr int shape[8][4]={{2,1,4,3},{2,4,1,3},{2,4,3,1},{3,1,4,2},{3,2,4,1},{4,1,3,2},{4,2,1,3},{4,3,2,1}};
constexpr int arm[8][5]={{3,4,2,0,1},{0,1,2,3,4},{0,1,4,2,3},{3,0,2,4,1},{2,3,1,4,0},{4,0,3,1,2},{1,2,0,3,4},{2,0,3,1,4}};
L income[N][N],priced[N][N],area[N][N],tin[N][N],tp[N][N];
int windowL[N][N],windowR[N][N],countE[N][N],minZ[N][N],maxZ[N][N],z0[N];
int shift[8][4][5],inv[8][4],orderPos[8][4];
struct Data{
    L anchors,pass,nodes,leaves,checked,admitted,profitable,bruteForce,allowed;
    int cuts[5];double score;
} result[8];
constexpr int BK=8,BLOCKS=(N+BK-1)/BK;
int logs0[BLOCKS+1];
struct Line{
    L val[BK*BLOCKS];
    L layer[6][BLOCKS];
    inline void init(const L *a,const L *b,int size){
        for(int i=0;i<size;i++)val[i]=a[i]+b[i];
        int l=(size+BK-1)/BK;
        for(int i=size;i<l*BK;i++)val[i]=NEG;
        for(int i=0;i<l;i++){
            L v=val[i*BK];
            for(int j=1;j<BK;j++)v=max(v,val[i*BK+j]);
            layer[0][i]=v;
        }
        for(int k=1;(1<<k)<=l;k++)
            for(int i=0;i+(1<<k)<=l;i++)layer[k][i]=max(layer[k-1][i],layer[k-1][i+(1<<(k-1))]);
    }
    inline L bound(int l,int r) const {
        if(l==r)return val[l];
        int a=l/BK,b=r/BK,k=logs0[b-a+1];
        return max(layer[k][a],layer[k][b+1-(1<<k)]);
    }
};
Line from[N],to[N];
inline L det(int i,int j){return L(sumP[i])*sumO[j]-L(sumP[j])*sumO[i];}
struct Range{int l,h;};
inline int edges(int a,int b,int c,int d){
    return countE[b][d]-countE[b][c]-countE[a][d]+countE[a][c];
}
void init(){
    using Mask=std::bitset<N>;Mask anc[N],succ[N];
    int early[N],late[N];
    for(int i=1;i<=n;i++){
        early[i]=lo[root[i]];late[i]=hi[root[i]];
        for(int x:pre0[i]){
            anc[i]|=anc[x];anc[i].set(x);
            early[i]=max(early[i],early[x]+1);
        }
        early[i]=max(early[i],1+int(anc[i].count()));
    }
    for(int i=n;i>=1;i--){
        late[i]=min(late[i],n-int(succ[i].count()));
        for(int x:pre0[i]){
            succ[x]|=succ[i];succ[x].set(i);
            late[x]=min(late[x],late[i]-1);
        }
    }
    for(int i=0;i<=n;i++)fill(countE[i],countE[i]+n+1,0);
    for(int i=1;i<=n;i++)for(int x:pre0[i])countE[x][i]=1;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)
        countE[i][j]+=countE[i-1][j]+countE[i][j-1]-countE[i-1][j-1];
    int slope=(sumO[n]+sumP[n]/2)/sumP[n];
    for(int j=0;j<=n;j++)z0[j]=sumO[j]-slope*sumP[j];
    assert(cap>0&&cap<=10000000000000000LL);
    for(int i=0;i<=n;i++){
        int a=z0[i],b=z0[i],l=-n,r=n;
        for(int j=i;j<=n;j++){
            if(j>i){l=max(l,early[j]-j);r=min(r,late[j]-j);}
            windowL[i][j]=l;windowR[i][j]=r;
            minZ[i][j]=a=min(a,z0[j]);maxZ[i][j]=b=max(b,z0[j]);
        }
        int x=root[i],v=root[i+1];
        for(int j=0;j<=n;j++){
            int y=root[j+1],q=j+1;
            bool ok;
            if(i==0)ok=j<n&&early[q]==1;
            else if(j==n)ok=late[i]==n;
            else ok=i!=q&&early[i]+1<=late[q]&&early[q]<=late[i]+1&&!anc[i].test(q)&&!(succ[i]&anc[q]).any();
            H num=weight(x,y)-weight(x,v);
            L den=500000LL*d;
            L val=ok?L(min<H>(5*cap+1000000000000000LL,(num+(num>0?den-1:0))/den)):NEG;
            income[i][j]=tin[j][i]=val;
            area[i][j]=det(i,j);priced[i][j]=tp[j][i]=val-area[i][j];
        }
    }
    for(int i=1;i<=BLOCKS;i++)logs0[i]=31-__builtin_clz(i);
    for(int s=0;s<8;s++){
        int f[5],last=0;int cum[5]={1,0,0,0,0};
        for(int k=0;k<4;k++){
            int a=shape[s][k]-1;orderPos[s][a]=k;
            f[last]=a;last=a+1;
            copy(cum,cum+5,shift[s][a]);shift[s][a][a]--;
            cum[a]--;cum[a+1]++;
        }
        f[last]=4;
        for(int k=0;k<5;k++)assert(f[arm[s][k]]==arm[s][(k+1)%5]);
        for(int j=0;j<4;j++){
            inv[s][j]=0;
            for(int k=0;k<j;k++)if(orderPos[s][k]>orderPos[s][j])inv[s][j]|=1<<k;
        }
    }
}
inline void material(int s,const int *c,int *out){
    int w=0;out[0]=0;
    auto put=[&](int l,int h){for(int k=l+1;k<=h;k++)out[++w]=root[k];};
    put(0,c[0]);
    for(int r:shape[s])put(c[r-1],c[r]);
    put(c[4],n);assert(w==n);
}
template<int S0> inline bool box(const Range *r){
    for(int a=0;a<4;a++){
        int l=r[a].h,h=r[a+1].l;
        if(l>=h)continue;
        int mi=0,ma=0;
        for(int j=0;j<5;j++){
            int t=shift[S0][a][j];
            mi+=t*(t>0?r[j].l:r[j].h);
            ma+=t*(t>0?r[j].h:r[j].l);
        }
        if(ma<windowL[l][h]||mi>windowR[l][h])return false;
        for(int m=inv[S0][a];m;m&=m-1){
            int j=__builtin_ctz(m);
            if(r[j].h<r[j+1].l&&edges(r[j].h,r[j+1].l,l,h)>0)return false;
        }
    }
    return true;
}
inline L actualDC(int s,const int *c){
    L dc=0;
    for(int i=1;i<4;i++){
        L p=sumP[c[i+1]]-sumP[c[i]],o=sumO[c[i+1]]-sumO[c[i]];
        for(int k=inv[s][i];k;k&=k-1){
            int j=__builtin_ctz(k);
            dc+=o*(sumP[c[j+1]]-sumP[c[j]])-p*(sumO[c[j+1]]-sumO[c[j]]);
        }
    }
    return dc;
}
template<int s> inline void exact(Data &res,const Range *r){
    res.checked++;
    if(!box<s>(r))return;
    int c[5]={r[0].l,r[1].l,r[2].l,r[3].l,r[4].l};
    L dc=actualDC(s,c);
    if(c0+dc>cap)return;
    ++res.admitted;
    int ds=0,de=0;
    for(int j=0;j<5;j++){
        int i=c[arm[s][j]],y=c[arm[s][(j+1)%5]];
        int x=root[i],p=root[i+1],q=root[y+1];
        ds+=S[x][q]-S[x][p];de+=R[x][q]-R[x][p];
    }
    if(H(cap)*(500000LL*ds-L(d)*de)<=H(d)*500000*dc)return;
    ++res.profitable;
    double sc=100.*(d+ds)/(Q+100000.*(n-1))*exp(-double(c0+dc)/cap-2.e-6*(r0+de));
    if(sc>res.score)res.score=sc,copy(c,c+5,res.cuts);
}
template<int s> inline L base(int u,int m,int v){
    if(s==3)return priced[v][u];
    if(s==7)return priced[v][u]+area[v][m]+area[m][u];
    return income[v][u]-area[v][m]-area[m][u];
}
template<int s> inline L rest(int u,int x,int y,int v){
    if(s!=1&&s!=7)return 0;
    int l=min(u,x),h=max(u,x);
    return (L(sumP[h])-sumP[l])*(sumO[v]-sumO[y])-(L(sumO[h])-sumO[l])*(sumP[v]-sumP[y]);
}
template<int s> inline L remainderBound(int u,Range x,Range y,int v){
    if(s!=1&&s!=7)return 0;
    // In both shapes v>y. At s=1 x>u, at s=7 x<u.
    int za=s==1?maxZ[x.l][x.h]-z0[u]:z0[u]-minZ[x.l][x.h];
    int zb=z0[v]-maxZ[y.l][y.h];
    int pb=sumP[v]-sumP[za>0?y.l:y.h];
    int pa=s==1?sumP[zb<0?x.h:x.l]-sumP[u]:sumP[u]-sumP[zb<0?x.l:x.h];
    return L(za)*pb-L(zb)*pa;
}
template<int s> struct Pair{
    static constexpr int U=arm[s][0],X=arm[s][1],M=arm[s][2],Y=arm[s][3],V=arm[s][4];
    int u,m,v;L b;Range t[5];Data &res;
    Pair(Data &r):res(r){}
    static inline void shrink(Range &a,int z,int zpos,int apos){
        if(zpos<apos)a.l=max(a.l,z+apos-zpos);else a.h=min(a.h,z+apos-zpos);
    }
    void descend(Range x,Range y,bool first){
        if(X<Y)x.h=min(x.h,y.h+X-Y),y.l=max(y.l,x.l+Y-X);
        else y.h=min(y.h,x.h+Y-X),x.l=max(x.l,y.l+X-Y);
        if(x.l>x.h||y.l>y.h)return;
        auto &a=from[u];auto &e=to[v];
        L upper=b+remainderBound<s>(u,x,y,v);
        if(a.bound(x.l,x.h)+e.bound(y.l,y.h)+upper<=0)return;
        if(first)res.pass++;
        res.nodes++;
        t[X]=x;t[Y]=y;
        if(!box<s>(t))return;
        if(x.h-x.l<BK&&y.h-y.l<BK){
            ++res.leaves;
            L hi=e.bound(y.l,y.h)+upper;
            for(int i=x.l;i<=x.h;i++){
                if(a.val[i]+hi<=0)continue;
                t[X]={i,i};
                for(int j=Y>X?max(i+Y-X,y.l):y.l;j<=(Y<X?min(i+Y-X,y.h):y.h);j++){
                    if(a.val[i]+e.val[j]+upper<=0)continue;
                    if(a.val[i]+e.val[j]+b<=rest<s>(u,i,j,v))continue;
                    t[Y]={j,j};exact<s>(res,t);
                }
            }
        }else if(x.h-x.l>=y.h-y.l){
            int k=(x.l+x.h)/2;descend({x.l,k},y,false);descend({k+1,x.h},y,false);
        }else{
            int k=(y.l+y.h)/2;descend(x,{y.l,k},false);descend(x,{k+1,y.h},false);
        }
    }
    void run(int middle){
        m=middle;if(m<M||m>n-4+M)return;t[M]={m,m};
        Range a={U,n-4+U};shrink(a,m,M,U);
        for(u=a.l;u<=a.h;u++){
            t[U]={u,u};
            Range c={V,n-4+V};shrink(c,m,M,V);shrink(c,u,U,V);
            res.anchors+=max(0,c.h-c.l+1);
            for(v=c.l;v<=c.h;v++){
                if(income[v][u]==NEG)continue;
                b=base<s>(u,m,v);t[V]={v,v};
                Range x={X,n-4+X},y={Y,n-4+Y};
                shrink(x,u,U,X);shrink(x,m,M,X);shrink(x,v,V,X);
                shrink(y,u,U,Y);shrink(y,m,M,Y);shrink(y,v,V,Y);
                descend(x,y,true);
            }
        }
    }
};

template<int s> void brute(){
    Data &r=result[s];L seen=0;double peak=100.*d/(Q+100000.*(n-1))*exp(-double(c0)/cap-2.e-6*r0);
    for(int a=0;a<n;a++)for(int b=a+1;b<n;b++)for(int c=b+1;c<n;c++)for(int t=c+1;t<n;t++)for(int e=t+1;e<=n;e++){
        int cut[5]={a,b,c,t,e};Range ranges[5];for(int j=0;j<5;j++)ranges[j]={cut[j],cut[j]};
        Solution w;material(s,cut,w.plan);w.price();int ix[N];
        for(int j=1;j<=n;j++)ix[w.plan[j]]=j;
        bool ok=true;
        for(int j=1;j<=n;j++){
            ok&=lo[j]<=ix[j]&&ix[j]<=hi[j];
            for(int x:pred[j])ok&=ix[x]<ix[j];
        }
        r.bruteForce++;
        assert(ok==box<s>(ranges));
        int u=cut[arm[s][0]],x=cut[arm[s][1]],m=cut[arm[s][2]],y=cut[arm[s][3]],v=cut[arm[s][4]];
        L dc=actualDC(s,cut),bd;
        if(s==3)bd=area[v][u];
        else if(s==7)bd=area[v][u]-area[v][m]-area[m][u];
        else bd=area[v][m]+area[m][u];
        if(s!=7)bd+=area[u][x]+area[x][m]+area[m][y]+area[y][v];
        bd+=rest<s>(u,x,y,v);
        assert(w.cost==c0+dc&&dc==bd);
        if(!ok||w.cost>cap)continue;
        r.allowed++;
        assert(income[u][x]!=NEG&&income[x][m]!=NEG&&income[m][y]!=NEG&&income[y][v]!=NEG&&income[v][u]!=NEG);
        seen+=w.delta>0;peak=max(peak,w.val);
    }
    assert(seen==r.profitable&&abs(peak-r.score)<1.e-9);
}
template<int s=0> void descend(int m,int mask){
    if((mask>>s)&1)Pair<s>(result[s]).run(m);
    if constexpr(s<7)descend<s+1>(m,mask);
}
template<int s=0> void literal(int mask){
    if(mask>>s&1)brute<s>();
    if constexpr(s<7)literal<s+1>(mask);
}
void sweep(int mask,int check){
    init();
    for(auto &r:result){
        r={};r.score=100.*d/(Q+100000.*(n-1))*exp(-double(c0)/cap-2.e-6*r0);
    }
    for(int off=0;off<=1;off++){
        int bits=mask&(off?128:127);if(!bits)continue;
        auto &w=off?income:priced;
        auto &wt=off?tin:tp;
        for(int m=0;m<=n;m++){
            for(int i=0;i<=n;i++){
                from[i].init(w[i],wt[m],n+1);to[i].init(w[m],wt[i],n+1);
            }
            descend(m,bits);
        }
    }
    if(check)literal(mask);
}
}
