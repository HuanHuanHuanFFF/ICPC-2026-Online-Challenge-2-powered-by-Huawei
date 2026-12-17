// T80. All simultaneous relocations of two disjoint contiguous pieces, six genuine cuts.
namespace Twin{
using namespace Junction;
int arc[N][N],lowerB[N][N],upperB[N][N];
struct Block{int a,b,p,o,from,to;};
struct Bid{H gain;L cost;int g,e,r;};
struct Piece{int a,b;};
struct Stats{
    L potential,moves,all,pairs,skip,alive,pass,admit,pos,joint,neither,coupled;
    int c[6],kind;double best;
} out;
inline int len(Block x){return x.b-x.a;}
inline int shift(Block x,int r){return r>x.b?r-x.b:r-x.a;}
inline int count(Piece u,Piece v){
    return arc[u.b][v.b]-arc[u.a][v.b]-arc[u.b][v.a]+arc[u.a][v.a];
}
inline bool target(int r,Block x){return r<x.a||r>x.b;}
inline int adjust(Block A,int r,Block B,int s){return shift(A,r)+len(B)*((s<r)-(B.b<r));}
inline bool within(Block b,int t){return b.from<=t&&t<=b.to;}
inline L area(Block x,Block y){return L(y.o)*x.p-L(x.o)*y.p;}
int make(Block A,int r,Block B,int s,Piece *p){
    int c[6]={A.a,A.b,B.a,B.b,r,s};sort(c,c+6);
    int h=0;
    for(int k=0;k<=6;k++){
        int a=k?c[k-1]:0,b=k==6?n:c[k];
        if(a<b&&a!=A.a&&a!=B.a)p[h++]={a,b};
        if(k<6&&b==r)p[h++]={A.a,A.b};
        if(k<6&&b==s)p[h++]={B.a,B.b};
    }
    return h;
}
bool legal(Block A,int r,Block B,int s){
    if(!within(A,adjust(A,r,B,s))||!within(B,adjust(B,s,A,r)))return false;
    Piece p[8];int h=make(A,r,B,s,p),t=0;
    for(int i=0;i<h;i++){
        auto [a,b]=p[i];int u=t-a;
        if(u<lowerB[a][b]||u>upperB[a][b])return false;
        t+=b-a;
        for(int j=0;j<i;j++)if(p[j].a>a&&count(p[i],p[j]))return false;
    }
    assert(t==n);return true;
}
Bid offer(Block x,int r){
    int a=x.a,b=x.b;
    int i=root[a],j=root[a+1],k=root[b],l=root[b+1],u=root[r],v=root[r+1];
    auto rew=[&](const int w[][N]){
        return w[i][l]+w[u][j]+w[k][v]-w[i][j]-w[k][l]-w[u][v];
    };
    int g=rew(S),e=rew(R);L cost=L(sumO[r]-sumO[a])*x.p-L(sumP[r]-sumP[a])*x.o;
    H gain=H(cap)*(500000LL*g-L(d)*e)-H(500000)*d*cost;
    return {gain,cost,g,e,r};
}
inline double score(L c,int g,int e){return 100.*g/(Q+100000.*(n-1))*exp(-double(c)/cap-e*.000002);}
void scan(int lim,bool audit){
    double start=score(c0,d,r0);
    out={};out.best=start;
    for(int i=1;i<=n;i++){
        fill(arc[i]+1,arc[i]+n+1,0);
        for(int x:pre0[i])arc[x][i]=1;
        lowerB[i-1][i-1]=-n;upperB[i-1][i-1]=n;
    }
    // The rows touched by a later predecessor above are already initialized.
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)arc[i][j]+=arc[i-1][j]+arc[i][j-1]-arc[i-1][j-1];
    for(int i=0;i<n;i++)for(int j=i+1;j<=n;j++){
        lowerB[i][j]=max(lowerB[i][j-1],leftwin[j]);
        upperB[i][j]=min(upperB[i][j-1],rightwin[j]);
    }
    vector<Block> block;vector<vector<Bid>> book;
    for(int a=0;a<n;a++)for(int b=a+1;b<=min(n,a+lim);b++){
        Block x{a,b,sumP[b]-sumP[a],sumO[b]-sumO[a],lowerB[a][b],upperB[a][b]};
        block.push_back(x);auto &row=book.emplace_back();
        for(int r=0;r<=n;r++)if(target(r,x)){
            out.potential++;
            int s=shift(x,r);
            if(s+lim<x.from||s-lim>x.to)continue;
            row.push_back(offer(x,r));out.moves++;
        }
        sort(row.begin(),row.end(),[](const Bid &a,const Bid &b){return a.gain>b.gain;});
    }
    for(int i=0;i<int(block.size());i++){
        auto A=block[i];const auto &p=book[i];
        for(int j=i+1;j<int(block.size());j++){
            auto B=block[j];if(B.a<=A.b)continue;
            const auto &q=book[j];
            L available=n+1-(len(A)+len(B)+2);
            out.all+=available*(available-1);out.pairs++;
            if(p.empty()||q.empty()){out.skip++;continue;}
            L D=area(A,B);H margin=H(500000)*d*abs(D);
            if(p[0].gain+q[0].gain+margin<=0){out.skip++;continue;}
            for(auto &x:p){
                if(x.gain+q[0].gain+margin<=0)break;
                int r=x.r;if(!target(r,B))continue;
                for(auto &y:q){
                    H g=x.gain+y.gain;if(g+margin<=0)break;
                    int s=y.r;if(!target(s,A)||s==r)continue;
                    out.alive++;
                    int z=(r>s)-(r>B.b)-(s<A.a);assert(z>=-1&&z<=1);
                    L dc=z*D;
                    if(g<=H(500000)*d*dc)continue;
                    out.pass++;
                    L c=c0+x.cost+y.cost+dc;
                    if(c>cap||!legal(A,r,B,s))continue;
                    out.admit++;
                    double t=score(c,d+x.g+y.g,r0+x.e+y.e);
                    if(t<=start+1.e-11)continue;
                    out.pos++;
                    out.joint+=x.gain<=0&&y.gain<=0;
                    out.coupled+=dc!=0;
                    out.neither+=g<=0;
                    if(t>out.best){
                        out.best=t;out.kind=z;
                        int v[6]={A.a,A.b,B.a,B.b,r,s};copy_n(v,6,out.c);
                    }
                }
            }
        }
    }
    if(!audit)return;
    L totals=0,admits=0,pos=0;double best=start;
    for(auto A:block)for(auto B:block)if(A.b<B.a)
      for(int r=0;r<=n;r++)if(target(r,A)&&target(r,B))for(int s=0;s<=n;s++)if(r!=s&&target(s,A)&&target(s,B)){
        totals++;
        Bid x=offer(A,r),y=offer(B,s);
        int z=(r>s)-(r>B.b)-(s<A.a);L dc=z*area(A,B);
        int old[N],t=0;bool ok=true;
        int u=0,h=0,w=Q,v=0;L c=C0;
        auto take=[&](int i){
            int b=root[i];old[i]=++t;
            if(t<lo[b]||t>hi[b])ok=false;
            c+=L(P[b])*h;h+=O[b];w+=S[u][b];v+=R[u][b];u=b;
        };
        for(int k=0;k<=n;k++){
            if(k&&!(A.a<k&&k<=A.b)&&!(B.a<k&&k<=B.b))take(k);
            if(k==r)for(int a=A.a+1;a<=A.b;a++)take(a);
            if(k==s)for(int a=B.a+1;a<=B.b;a++)take(a);
        }
        assert(t==n&&old[A.b]-A.b==adjust(A,r,B,s)&&old[B.b]-B.b==adjust(B,s,A,r));
        for(int k=1;k<=n;k++)for(int a:pre0[k])if(old[a]>=old[k])ok=false;
        assert(ok==legal(A,r,B,s));assert(w==d+x.g+y.g&&v==r0+x.e+y.e&&c==c0+x.cost+y.cost+dc);
        H gain=H(cap)*(500000LL*(w-d)-L(d)*(v-r0))-H(500000)*d*(c-c0);
        if(!ok||c>cap||gain<=0)continue;
        admits++;double f=score(c,w,v);if(f>start+1.e-11){pos++;best=max(best,f);}
    }
    assert(totals==out.all&&admits==out.admit&&pos==out.pos&&best==out.best);
}
}
