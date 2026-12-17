// T91. Oppositely moving blocks, at least one old stationary-window violation.
namespace Oppose{
using namespace Twin;
struct Box{
    int l,h,u,v;
    bool good()const{return l<=h&&u<=v;}
    L cells()const{return L(h-l+1)*(v-u+1);}
    bool owns(int r,int s)const{return l<=r&&r<=h&&u<=s&&s<=v;}
};
struct Line{
    Block part;
    int D,P;
    H score[N];
    uint16_t id[9][N];
    inline int better(int i,int j)const{return score[i]>=score[j]?i:j;}
    int arg(int i,int j)const{
        int h=31-__builtin_clz(j-i+1);
        return better(id[h][i],id[h][j+1-(1<<h)]);
    }
    void init(int a,int b){
        part={a,b,sumP[b]-sumP[a],sumO[b]-sumO[a],lowerB[a][b],upperB[a][b]};
        D=n+1;P=0;
        for(int i=a;i>0;--i)if(count({i-1,i},{a,b})){P=i;break;}
        for(int i=b+1;i<=n;i++)if(count({a,b},{i-1,i})){D=i;break;}
        for(int i=0;i<=n;i++){
            score[i]=target(i,part)?offer(part,i).gain:-INF;
            id[0][i]=i;
        }
        for(int k=1;(1<<k)<=n+1;k++){
            int stride=1<<(k-1);
            for(int i=0;i+2*stride<=n+1;i++)id[k][i]=better(id[k-1][i],id[k-1][i+stride]);
        }
    }
};
vector<Line> lines;
int alpha[N][N],beta[N][N];
struct Report{
    L ns0,blocks,pairs,rects,eligible,tests,maxima,positive,allowed,improved,both,brute,verified;
    H top;
    double highest;
    int c[6];
} log0;
void setup(int lim){
    log0={};log0.top=-INF;log0.highest=score(c0,d,r0);
    for(int i=1;i<=n;i++){
        fill(arc[i]+1,arc[i]+n+1,0);
        for(int x:pre0[i])arc[x][i]=1;
    }
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)arc[i][j]+=arc[i-1][j]+arc[i][j-1]-arc[i-1][j-1];
    for(int i=0;i<n;i++){
        lowerB[i][i]=-n;upperB[i][i]=n;
        for(int j=i+1;j<=n;j++){
            lowerB[i][j]=max(lowerB[i][j-1],leftwin[j]);
            upperB[i][j]=min(upperB[i][j-1],rightwin[j]);
        }
    }
    for(int p=1;p<=lim;p++){
        alpha[p][n]=n+1;beta[p][0]=0;
        for(int i=n;i>0;i--)alpha[p][i-1]=leftwin[i]>-p?i:alpha[p][i];
        for(int i=1;i<=n;i++)beta[p][i]=rightwin[i]<p?i:beta[p][i-1];
    }
    lines.resize(lim*(n+1)-lim*(lim+1)/2);
    int h=0;
    for(int i=0;i<n;i++)for(int j=i+1;j<=min(i+lim,n);j++)lines[h++].init(i,j);
    assert(h==int(lines.size()));log0.blocks=h;
}
int boxes(const Line &x,const Line &y,Box *dest){
    auto A=x.part,B=y.part;
    int a=A.a,b=A.b,c=B.a,d0=B.b,p=b-a,q=d0-c;
    if(count({a,b},{c,d0}))return 0;
    int L=max(b+1,beta[q][c]),R=min(x.D,alpha[p][d0])-1;
    int U=max(y.P,beta[q][a]),V=min(c,alpha[p][b])-1;
    if(p>q&&alpha[p-q][b]<=c)R=min(R,alpha[p-q][b]-1);
    if(q>p&&beta[q-p][c]>b)U=max(U,beta[q-p][c]);
    if(L>R||U>V)return 0;
    int ans=0;
    for(int e=0;e<2;e++){
        int r0=e?max(L,d0+1):L;
        int r1=min(e?R:min(R,c-1),b+A.to-q*(1-e));
        if(r0>r1)continue;
        for(int f=0;f<2;f++){
            int s0=max(f?U:max(U,b+1),c+B.from+p*(1-f));
            int s1=f?min(V,a-1):V;
            if(s0>s1)continue;
            int h=alpha[p][b],j=beta[q][c];
            if(r1>=h)dest[ans++]={max(r0,h),r1,s0,s1};
            if(r0<h&&s0<j)dest[ans++]={r0,min(h-1,r1),s0,min(j-1,s1)};
        }
    }
    return ans;
}
void visit(const Line &x,const Line &y,Box Q,L adjust,bool isroot){
    if(!Q.good())return;
    ++log0.tests;
    int r=x.arg(Q.l,Q.h),s=y.arg(Q.u,Q.v);
    H w=x.score[r]+y.score[s]-H(500000)*d*adjust;
    auto A=x.part,B=y.part;
    if(isroot)log0.top=max(log0.top,w);
    if(w<=0)return;
    log0.maxima+=isroot;
    ++log0.positive;
    Bid one=offer(A,r),two=offer(B,s);
    assert(r>s&&legal(A,r,B,s));
    log0.both+=r>=alpha[len(A)][A.b]&&s<beta[len(B)][B.a];
    L cost=c0+one.cost+two.cost+adjust;
    if(cost<=cap){
        ++log0.allowed;
        double v=score(cost,d+one.g+two.g,r0+one.e+two.e);
        log0.improved+=v>score(c0,d,r0)+1.e-11;
        if(v>log0.highest+1.e-11){
            log0.highest=v;
            int plan[]={A.a,A.b,B.a,B.b,r,s};copy_n(plan,6,log0.c);
        }
    }
    visit(x,y,{Q.l,r-1,Q.u,Q.v},adjust,false);
    visit(x,y,{r+1,Q.h,Q.u,Q.v},adjust,false);
    visit(x,y,{r,r,Q.u,s-1},adjust,false);
    visit(x,y,{r,r,s+1,Q.v},adjust,false);
}
struct Brute{L eligible,positive,ok,improve;double best;H high;};
void literal(Block A,Block B,Box *q,int h,Brute &z){
    for(int r=A.b+1;r<=n;r++)if(target(r,B))for(int s=0;s<B.a;s++)if(target(s,A)&&s!=r){
        log0.brute++;
        auto reconstruct=[&](int u,int v,bool full){
            int slot[N],t=0,prev=0,o=0,g=Q,e=0;L cost=C0;
            auto add=[&](int i){
                slot[i]=++t;int a=root[i];
                g+=S[prev][a];e+=R[prev][a];cost+=L(o)*P[a];o+=O[a];prev=a;
            };
            for(int i=0;i<=n;i++){
                if(i&&!(u&&A.a<i&&i<=A.b)&&!(v&&B.a<i&&i<=B.b))add(i);
                if(u&&r==i)for(int j=A.a+1;j<=A.b;j++)add(j);
                if(v&&s==i)for(int j=B.a+1;j<=B.b;j++)add(j);
            }
            assert(t==n);
            for(int i=1;i<=n;i++)if(slot[i]<lo[root[i]]||slot[i]>hi[root[i]])return false;
            if(!full)return true;
            for(int i=1;i<=n;i++)for(int a:pre0[i])if(slot[a]>=slot[i])return false;
            H w=H(cap)*(500000LL*(g-d)-L(d)*(e-r0))-H(500000)*d*(cost-c0);
            z.high=max(z.high,w);
            ++z.eligible;
            if(w>0){
                ++z.positive;
                if(cost<=cap){
                    ++z.ok;double v0=score(cost,g,e);
                    z.best=max(z.best,v0);z.improve+=v0>score(c0,d,r0)+1.e-11;
                }
            }
            return true;
        };
        bool bad=!reconstruct(1,0,false)||!reconstruct(0,1,false);
        bool valid=bad&&reconstruct(1,1,true);
        int covered=0;
        for(int t=0;t<h;t++)covered+=q[t].owns(r,s);
        assert(covered==int(valid));log0.verified+=valid;
    }
}
void scan(int lim,bool check){
    auto t=chrono::steady_clock::now();
    setup(min(n,lim));
    log0.ns0=chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now()-t).count();
    Brute z{};z.best=log0.highest;z.high=-INF;
    int w=int(lines.size());
    for(int i=0;i<w;i++){
        auto &x=lines[i];auto A=x.part;
        for(int j=i+1;j<w;j++){
            auto &y=lines[j];auto B=y.part;
            if(B.a<=A.b)continue;
            log0.pairs++;
            Box q[8];int h=boxes(x,y,q);log0.rects+=h;
            if(check)literal(A,B,q,h,z);
            for(int t0=0;t0<h;t0++){
                auto Q=q[t0];
                assert(Q.good()&&Q.l>Q.v);
                L adjust=(1-(Q.l>B.b)-(Q.u<A.a))*area(A,B);
                log0.eligible+=Q.cells();
                visit(x,y,Q,adjust,true);
            }
        }
    }
    if(check)assert(z.eligible==log0.eligible&&z.positive==log0.positive&&z.high==log0.top&&z.ok==log0.allowed&&z.improve==log0.improved&&abs(z.best-log0.highest)<1.e-9);
}
}
