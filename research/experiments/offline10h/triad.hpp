// T36. Three simultaneous, independent permutations at new directed seams.
// Order and position indices in this file are one-based, cut indices are 0..n.
namespace Triad {
using namespace Junction;
constexpr int MAX_R=3;
struct Pick {
    H w;
    unsigned code;
};
struct Table {
    H best,raw;
    unsigned code;
};
struct EdgeWindow {
    int l,r;
    unsigned code;
    H w;
};
struct Move {
    H w;
    int a,b,c;
    unsigned first,middle,last;
    bool direct;
};
int Rmin[N][N],Lmin[N][N],prev0[N][N];
bool direct[N][N];
L credit[N][N];
int band,arm[N],open0;
L count0,legal0,joined0,checked0,tries0;
Table alpha[MAX_R+1][N][N],omega[MAX_R+1][N][N];
vector<Move> ends[N],walk;
H value[N];int prevStep[N],take[N];
Move single;
inline H area(int i,int j){
    return H(500000)*d*(L(sumP[i])*sumO[j]-L(sumO[i])*sumP[j]);
}
inline H plain(int i,int j){
    return H(cap)*(credit[root[i]][root[j+1]]-credit[root[i]][root[i+1]])-area(i,j);
}
inline int makeList(int i,int j,int u,int v,int *s){
    assert(i>=u&&j+v<=n);
    for(int q=0;q<u;q++)s[q]=root[i-u+1+q];
    for(int q=0;q<v;q++)s[u+q]=root[j+1+q];
    return u+v;
}
inline unsigned identity(int k){
    unsigned code=0;for(int t=0;t<k;t++)code|=unsigned(t)<<(3*t);
    return code;
}
struct Catalogue {
    EdgeWindow items[720];
    int count;
    H upper;
    void build(int i,int j,int u,int v,int begin,int end){
        int a[6],z[6];int k=makeList(i,j,u,v,a);
        int h=root[i-u],tail=root[j+v+1];
        count=0;upper=-INF;++tries0;
        // Delta versus the macro-order. Unperturbed window already includes i -> j.
        H constant=plain(i,j);
        L old=0,paid=0;
        int x=h,o=0;unsigned need[6]={};
        for(int t=0;t<k;t++){
            int y=a[t];z[t]=t;old+=credit[x][y];paid+=L(o)*P[y];o+=O[y];x=y;
            for(int p=0;p<k;p++)if(direct[a[p]][y])need[t]|=1u<<p;
        }
        old+=credit[x][tail];
        int id=0;
        do{
            ++checked0;
            int l=begin,r=end;unsigned used=0,code=0;
            L income=0,cost=0;int prev=h,mass=0;
            for(int t=0;t<k;t++){
                int q=z[t],y=a[q];
                if(need[q]&~used){l=r+1;break;}
                int off=t-u+1;
                l=max(l,lo[y]-off);r=min(r,hi[y]-off);
                if(l>r)break;
                used|=1u<<q;code|=unsigned(q)<<(3*t);
                income+=credit[prev][y];prev=y;
                cost+=L(mass)*P[y];mass+=O[y];
            }
            if(l<=r){
                income+=credit[prev][tail];
                H profit=constant+H(cap)*(income-old)-H(500000)*d*(cost-paid);
                assert(id||profit==constant);
                items[count++]={l,r,code,profit};
                upper=max(upper,profit);
            }
            id++;
        }while(next_permutation(z,z+k));
    }
    Table get(int t,unsigned keep)const{
        Table b={-INF,-INF,0};
        for(int i=0;i<count;i++){
            const auto &e=items[i];
            if(e.l<=t&&t<=e.r){
                if(e.code==keep)b.raw=e.w;
                if(e.w>b.best)b.best=e.w,b.code=e.code;
            }
        }
        return b;
    }
};
inline Table anchored(int i,int j,int u,int v,int t,Catalogue& cat){
    cat.build(i,j,u,v,t,t);
    return cat.get(t,identity(u+v));
}
void setup(int r){
    count0=legal0=joined0=checked0=tries0=0;
    band=r;
    for(int i=0;i<=n;i++){
        arm[i]=min(band,max(0,(i-1)/2));
        ends[i].clear();
        for(int j=0;j<=n;j++){
            credit[i][j]=500000LL*S[i][j]-L(d)*R[i][j];
            direct[i][j]=false;
        }
    }
    for(int i=1;i<=n;i++)for(int j:pred[i])direct[j][i]=true;
    for(int i=0;i<=n;i++){
        int last=0;prev0[i][i]=0;
        for(int j=i+1;j<=n;j++){
            for(int t:pre0[j])if(t<=i)last=max(last,t);
            prev0[i][j]=last;
        }
    }
    for(int i=1;i<=n;i++){
        int left=n,right=n;
        for(int j=i;j<=n;j++){
            left=min(left,-leftwin[j]);right=min(right,rightwin[j]);
            Lmin[i][j]=left;Rmin[i][j]=right;
        }
    }
}
void table(){
    Catalogue cat;
    for(int i=0;i<n;i++)for(int j=i+1;j<=n;j++){
        for(int z=0;z<=band;z++){
            if(j+2*z+1<=n)alpha[z][i][j]=anchored(i,j,min(i,band),z,i,cat);
            if(i>=2*z+1)omega[z][i][j]=anchored(i,j,z,min(n-j,band),j,cat);
        }
    }
}
inline bool outside(int x,int y,int z,int l,int r){
    if(prev0[y][z]>x+l||prev0[y][z-r]>x)return false;
    return Rmin[x+l+1][y-l]>=z-y && Lmin[y+r+1][z-r]>=y-x;
}
inline Move combine(int a,int b,int c,int p,int q,const Table &x,const Table &y,const Table &z,int limit){
    Move v{-INF,a,b,c,0,0,0,false};
    if(x.best==-INF||y.best==-INF||z.best==-INF)return v;
    bool plainOK=x.raw!=-INF&&y.raw!=-INF&&z.raw!=-INF;
    v.direct=plainOK;
    if(limit==3){
        v.w=x.best+y.best+z.best;v.first=x.code;v.middle=y.code;v.last=z.code;
        return v;
    }
    unsigned A=identity(min(band,a)+q),B=identity(q+p),C=identity(p+min(n-c,band));
    if(plainOK)v={x.raw+y.raw+z.raw,a,b,c,A,B,C,true};
    if(limit==0)return v;
    if(y.raw!=-INF&&z.raw!=-INF&&x.best+y.raw+z.raw>v.w)v={x.best+y.raw+z.raw,a,b,c,x.code,B,C,plainOK};
    if(x.raw!=-INF&&z.raw!=-INF&&x.raw+y.best+z.raw>v.w)v={x.raw+y.best+z.raw,a,b,c,A,y.code,C,plainOK};
    if(x.raw!=-INF&&y.raw!=-INF&&x.raw+y.raw+z.best>v.w)v={x.raw+y.raw+z.best,a,b,c,A,B,z.code,plainOK};
    return v;
}
inline int beginSlot(int a){return max(0,a-band-1);}
inline int endSlot(int c){return min(n,c+band);}
inline void change(int i,int j,int u,int v,int t,unsigned code,int *s){
    int a[6];int k=makeList(i,j,u,v,a);
    for(int h=0;h<k;h++)s[t-u+1+h]=a[(code>>(3*h))&7u];
}
void apply(const Move &e,int*s){
    int a=e.a,b=e.b,c=e.c,p=arm[b-a],q=arm[c-b];
    int k=a;
    for(int i=b+1;i<=c;i++)s[++k]=root[i];
    for(int i=a+1;i<=b;i++)s[++k]=root[i];
    change(a,b,min(a,band),q,a,e.first,s);
    change(c,a,q,p,a+c-b,e.middle,s);
    change(b,c,p,min(n-c,band),c,e.last,s);
}
void finish(Solution& out,H gain){
    out.price();
    assert(out.delta==gain);
    int rank[N]={};
    for(int i=1;i<=n;i++){int x=out.plan[i];assert(1<=x&&x<=n&&!rank[x]&&lo[x]<=i&&i<=hi[x]);rank[x]=i;}
    for(int i=1;i<=n;i++)for(int j:pred[i])assert(rank[j]<rank[i]);
}
void verify(const Move&);
void solve(int r,int limit,bool audit,Solution& one,Solution& many){
    setup(r);table();single={0,0,0,0,0,0,0,false};
    Catalogue cm,tmp;
    for(int a=0;a+2<=n;a++)for(int c=a+2;c<=n;c++){
        Move best={0,a,0,c,0,0,0,false};
        bool made=false;
        for(int b=a+1;b<c;b++){
            ++count0;
            int p=arm[b-a],q=arm[c-b];
            auto &x=alpha[q][a][b];auto &z=omega[p][b][c];
            if(!outside(a,b,c,p,q)||x.best==-INF||z.best==-INF){
                if(audit)verify({-INF,a,b,c,0,0,0,false});
                continue;
            }
            ++legal0;
            int t=a+c-b;Table y;
            if(p==band&&q==band){
                if(!made)cm.build(c,a,q,p,a+2*band+1,c-2*band-1),made=true;
                if(!audit&&x.best+z.best+cm.upper<=best.w)continue;
                y=cm.get(t,identity(p+q));
            }else{
                y=anchored(c,a,q,p,t,tmp);
            }
            auto v=combine(a,b,c,p,q,x,y,z,limit);
            if(audit)verify(v);
            ++joined0;
            if(v.w>best.w)best=v;
        }
        if(best.w>0){
            if(best.w>single.w)single=best;
            ends[endSlot(c)].push_back(best);
        }
    }
    // Weighted interval scheduling. One fixed vertex between consecutive touched regions.
    value[0]=0;
    for(int t=1;t<=n;t++){
        value[t]=value[t-1];prevStep[t]=t-1;take[t]=-1;
        for(int j=0;j<int(ends[t].size());j++){
            auto &e=ends[t][j];int k=beginSlot(e.a);
            if(value[k]+e.w>value[t])value[t]=value[k]+e.w,prevStep[t]=k,take[t]=j;
        }
    }
    memcpy(one.plan,root,(n+1)*sizeof(int));
    memcpy(many.plan,root,(n+1)*sizeof(int));
    if(single.w>0)Triad::apply(single,one.plan);
    walk.clear();
    for(int t=n;t;t=prevStep[t])if(take[t]>=0){
        auto &e=ends[t][take[t]];walk.push_back(e);Triad::apply(e,many.plan);
    }
    finish(one,single.w);finish(many,value[n]);
    assert(many.delta>=one.delta);
}
}
