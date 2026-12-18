// T45. Exact fixed-root four cuts including end cuts. Upper table stores 40x scaled support.
namespace Chords{
using namespace Junction;
constexpr int W=8,GR=18;
constexpr int mul=5*W;
constexpr int LIM=24;
L calls,leaves,qualified,visited,admissible,profitable,bound0,clip0,pivots,loop0;
int AMin[N][N],DMax[N][N],tl[N][N],tr[N][N],cross[N][N];
int Rmax[N];
struct Record{
    int a,b,p,o,limit,ds,dr;
    L income;
};
Record cell(int x,int y,int limit){
    int i=root[x],j=root[y],u=root[x+1],v=root[y+1];
    int dg=S[i][v]+S[j][u]-S[i][u]-S[j][v];
    int de=R[i][v]+R[j][u]-R[i][u]-R[j][v];
    H nom=H(cap)*(500000LL*dg-L(d)*de),den=500000LL*d;
    H g=(nom+(nom>0?den-1:0))/den;
    return {x,y,sumP[y]-sumP[x],sumO[y]-sumO[x],limit,dg,de,L(min<H>(g,2*cap+1000000000000000LL))};
}
struct Node{
    int al,ar,bl,br,mini,sl,sr,l,r,u,v;
    L ub[GR][W+1];
};
vector<Node> tree;
vector<Record> rec;
int mass[GR];
int construct(int l,int r,int h,int axes){
    int idx=tree.size();tree.emplace_back();
    Node &x=tree[idx];x.l=l;x.r=r;
    x.al=x.bl=x.sl=x.mini=n+1;x.ar=x.br=x.sr=-1;
    for(int v=l;v<r;v++){
        auto &f=rec[v];x.al=min(x.al,f.a);x.ar=max(x.ar,f.a);x.bl=min(x.bl,f.b);x.br=max(x.br,f.b);
        x.sl=min(x.sl,f.b-f.a);x.sr=max(x.sr,f.b-f.a);x.mini=min(x.mini,f.limit);
    }
    if(r-l<=LIM){
        x.u=x.v=-1;
        for(int m=0;m<GR;m++)for(int k=0;k<=W;k++)x.ub[m][k]=-(1LL<<62);
        for(int j=l;j<r;j++){
            auto &y=rec[j];
            for(int m=0;m<GR;m++){
                L a=mul*y.income-L(mass[m])*W*y.o,step=L(mass[m])*(5*y.p+y.o);
                for(int k=0;k<=W;k++,a+=step)x.ub[m][k]=max(x.ub[m][k],a);
            }
        }
    }else{
        int g=(l+r)/2;
        auto key=[&](const Record &z)->L{
            if(axes==1&&h%3==2)return z.income;
            if(axes==2&&h%3==2)return z.o-5*z.p;
            return (h%2==0)?z.a:z.b;
        };
        nth_element(rec.begin()+l,rec.begin()+g,rec.begin()+r,[&](const Record &a,const Record &b){return key(a)<key(b);});
        x.u=construct(l,g,h+1,axes);x.v=construct(g,r,h+1,axes);
        for(int m=0;m<GR;m++)for(int k=0;k<=W;k++)x.ub[m][k]=max(tree[x.u].ub[m][k],tree[x.v].ub[m][k]);
    }
    return idx;
}
struct Direction{
    int i,j,s,q,up,down;
    L lb;
    void set(const Record &u){
        s=5*u.p+u.o;i=0;
        while(mass[i+1]<s)++i;
        j=W*u.o/s;q=W*u.o-j*s;
        up=s-mass[i];down=mass[i+1]-s;
        lb=-mul*u.income;
    }
    inline bool dead(const Node &x) const{
        L a=x.ub[i][j]-lb,b=x.ub[i][j+1]-lb,c=x.ub[i+1][j]-lb,d=x.ub[i+1][j+1]-lb;
        if(max(max(a,b),max(c,d))<=0)return true;
        if(min(min(a,b),min(c,d))>0)return false;
        return (H(a)*(s-q)+H(b)*q)*down+(H(c)*(s-q)+H(d)*q)*up<=0;
    }
};
int winner[4];double peak;
inline bool allowed(const Record &u,const Record &v){
    int a=u.a,b=v.a,c=u.b,z=v.b;
    if(!(a<b&&b<c&&c<z)||v.limit>a||z>u.limit)return false;
    int shift=z-b-(c-a);
    return -tl[b+1][c]<=shift&&shift<=tr[b+1][c];
}
inline void probe(const Record &u,const Record &v){
    ++visited;
    if(!allowed(u,v))return;
    ++admissible;
    L dc=L(u.p)*v.o-L(u.o)*v.p;
    if(c0+dc>cap||u.income+v.income<=dc)return;
    ++qualified;
    int dg=u.ds+v.ds,de=u.dr+v.dr;
    H change=H(cap)*(500000LL*dg-L(d)*de)-H(500000)*d*dc;
    if(change<=0)return;
    ++profitable;
    double score=100.*(d+dg)/(Q+100000.*(n-1))*exp(-double(c0+dc)/cap-2.e-6*(r0+de));
    if(score>peak){
        peak=score;winner[0]=u.a;winner[1]=v.a;winner[2]=u.b;winner[3]=v.b;
    }
}
void query(int k,const Record &e,const Direction &dir){
    ++calls;
    auto& x=tree[k];int a=e.a,c=e.b;
    if(x.ar<=a||x.al>=c||x.bl>e.limit||x.br<=c||x.mini>a)return;
    int i=min(c-1,x.ar)+1;
    if(x.sl>c-a+tr[i][c]||x.sr<c-a-tl[i][c])return;
    if(dir.dead(x)){++bound0;return;}
    if(x.u<0){
        ++leaves;
        for(int j=x.l;j<x.r;j++)probe(e,rec[j]);
    }else{
        query(x.u,e,dir);query(x.v,e,dir);
    }
}
void make_order(int *p,int a,int b,int c,int z){
    int u=0;p[0]=0;
    auto put=[&](int x,int y){for(int j=x+1;j<=y;++j)p[++u]=root[j];};
    put(0,a);put(c,z);put(b,c);put(a,b);put(z,n);
}
void gates(){
    for(int i=1;i<=n;i++){
        int l=n,r=n;
        for(int j=i;j<=n;j++){
            l=min(l,-leftwin[j]);r=min(r,rightwin[j]);tl[i][j]=l;tr[i][j]=r;
        }
    }
    fill(Rmax,Rmax+n+1,0);
    for(int b=1;b<=n;b++){
        for(int y=rightwin[b]+1;y<=n;y++)Rmax[y]=b;
        int a=0;
        for(int t=b+1;t<=n;t++){
            for(int k:pre0[t])if(k<=b)a=max(a,k);
            cross[b][t]=a;
            AMin[b][t]=max(a,Rmax[t-b]);
        }
    }
    for(int c=2;c<=n;c++){
        int t=c;
        for(int a=0;a+1<c;a++){
            while(t<n&&cross[c][t+1]<=a&&tl[c+1][t+1]>=c-a)++t;
            DMax[a][c]=t;
        }
    }
    mass[0]=0;
    for(int j=1;j<GR;j++)mass[j]=1<<(j+9);
    assert(mass[GR-1]>=sumO[n]+5*sumP[n]);
}
void literal(const Solution& got){
    L found=0,all=0;
    double best=100.*d/(Q+100000.*(n-1))*exp(-double(c0)/cap-2.e-6*r0);
    for(int a=0;a<n;a++)for(int b=a+1;b<n;b++)for(int c=b+1;c<n;c++)for(int z=c+1;z<=n;z++){
        Solution q;make_order(q.plan,a,b,c,z);int ix[N];
        for(int i=1;i<=n;i++)ix[q.plan[i]]=i;
        bool ok=true;
        for(int i=1;i<=n;i++){
            if(ix[i]<lo[i]||ix[i]>hi[i])ok=false;
            for(int k:pred[i])if(ix[k]>=ix[i])ok=false;
        }
        auto u=cell(a,c,DMax[a][c]);auto v=cell(b,z,AMin[b][z]);
        assert(ok==allowed(u,v));
        if(!ok)continue;
        ++all;q.price();
        assert(q.cost==c0+L(u.p)*v.o-L(u.o)*v.p&&q.g==d+u.ds+v.ds&&q.e==r0+u.dr+v.dr);
        if(q.cost<=cap){found+=q.delta>0;best=max(best,q.val);}
    }
    loop0=all;
    assert(found==profitable&&abs(best-got.val)<1.e-9);
}
void optimize(int axis,bool check,Solution& out){
    calls=visited=leaves=qualified=admissible=profitable=bound0=clip0=pivots=loop0=0;
    gates();tree.clear();rec.clear();
    for(int b=1;b<n;b++)for(int v=b+2;v<=n;v++)if(AMin[b][v]<b)rec.push_back(cell(b,v,AMin[b][v]));
    tree.reserve(4*((rec.size()+LIM-1)/LIM)+8);
    if(!rec.empty())construct(0,int(rec.size()),0,axis);
    peak=100.*d/(Q+100000.*(n-1))*exp(-double(c0)/cap-2.e-6*r0);
    fill(winner,winner+4,0);
    if(!rec.empty()){
        for(int a=0;a+2<n;a++)for(int c=a+2;c<n;c++)if(c<DMax[a][c]){
            auto u=cell(a,c,DMax[a][c]);Direction q;q.set(u);pivots++;query(0,u,q);
        }
    }
    if(winner[3])make_order(out.plan,winner[0],winner[1],winner[2],winner[3]);
    else copy(root,root+n+1,out.plan);
    out.price();
    assert(abs(out.val-peak)<1.e-9&&out.cost<=cap);
    if(check)literal(out);
}
}
