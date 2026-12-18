namespace DependentSwap {
struct Move{int l,r,x,y,v=-1,direction=0;ll o,p,c;Edge e;};
int generated,missing,large,oneDebt,bothDebt,finishes,applied;
long long tried,feasiblePairs,over,adjacent,nonzero;
double gain,used;
struct Finder{
 const Plan&a;int pos[N]{};ll O[N]{},P[N]{};vector<Move> groups;
 vector<int> entry[N];
 Finder(const Plan& root):a(root){
    for(int i=1;i<=n;++i){int x=a.a[i];pos[x]=i;O[i]=O[i-1]+V[x].o;P[i]=P[i-1]+V[x].p;}
 }
 static int position(int u,const Move&x,int before){
    return u==x.x?x.r:u==x.y?x.l:before;
 }
 int who(int t,const Move& x)const{
    return a.a[t==x.l?x.r:t==x.r?x.l:t];
 }
 int who(int t,const Move& x,const Move& y)const{
    return a.a[t==x.l?x.r:t==x.r?x.l:t==y.l?y.r:t==y.r?y.l:t];
 }
 static bool has(const Move& x,int u){return u<0||x.x==u||x.y==u;}
 bool measure(int l,int r,Move& q)const{
    int x=a.a[l],y=a.a[r];
    if(V[x].l>r||V[x].r<r||V[y].l>l||V[y].r<l)return false;
    if(anc[y].test(x))return false;
    q={l,r,x,y,-1,0,0,0,0,{}};
    auto add=[&](int u,int direction){
       if(u==x||u==y)return false;
       if(q.v<0){q.v=u;q.direction=direction;return true;}
       if(u==q.v&&direction==q.direction)return true;
       ++large;return false;
    };
    // Only a crossing pair can repair an isolated original-DAG violation.
    // Only one endpoint of its helper can lie inside [l,r]; that endpoint
    // must move toward the open side, not cross to the wrong extremity.
    for(int u:V[x].pre)if(position(u,q,pos[u])>=r)return false;
    for(int u:V[x].suc)if(position(u,q,pos[u])<=r&&!add(u,1))return false;
    for(int u:V[y].pre)if(position(u,q,pos[u])>=l&&!add(u,-1))return false;
    for(int u:V[y].suc)if(position(u,q,pos[u])<=l)return false;
    q.o=V[y].o-V[x].o;q.p=V[y].p-V[x].p;
    q.c=q.o*(P[r-1]-P[l])-q.p*(O[r-1]-O[l])+1LL*V[y].o*V[x].p-1LL*V[x].o*V[y].p;
    int p[]={l-1,l,r-1,r};sort(p,p+4);
    for(int k=0;k<4;++k){int j=p[k];if((k&&j==p[k-1])||j<=0||j>=n)continue;
       q.e=q.e+E[who(j,q)][who(j+1,q)]-E[a.a[j]][a.a[j+1]];
    }
    return true;
 }
 bool generate(double stop){
    groups.reserve(min(52400,n*n/10));
    for(int i=1;i<n;++i){
       if(cpu()+.001>=stop)return false;
       for(int j=i+1;j<=n;++j){
          if(!(j&47)&&cpu()+.0005>=stop)return false;
          Move q;if(!measure(i,j,q))continue;
          int k=groups.size();
          if(k>=89200)return false;
          entry[q.x].push_back(k);entry[q.y].push_back(k);
          groups.push_back(q);++generated;
          if(q.v>=0)++missing;
       }
    }
    return true;
 }
 static ll cross(const Move& u,const Move& v){
    if(v.l<u.l)return cross(v,u);
    return u.l<v.l&&v.l<u.r&&u.r<v.r?u.o*v.p-v.o*u.p:0;
 }
 static bool supports(const Move& x,const Move& y){
    if(x.v<0)return true;
    return x.direction>0?(y.x==x.v&&y.r>x.r):(y.y==x.v&&y.l<x.l);
 }
 bool examine(const Move& x,const Move& y,Plan& out,double& best)const{
    if(!supports(x,y)||!supports(y,x)||has(x,y.x)||has(x,y.y))return false;
    ++tried;
    int u[]={x.x,x.y};int v[]={y.x,y.y};int p[]={x.r,x.l};int q[]={y.r,y.l};
    for(int i=0;i<2;++i)for(int j=0;j<2;++j){
       if(p[i]>q[j]&&anc[v[j]].test(u[i]))return false;
       if(p[i]<q[j]&&anc[u[i]].test(v[j]))return false;
    }
    ++feasiblePairs;
    ll extra=cross(x,y);nonzero+=extra!=0;
    ll fee=a.c+x.c+y.c+extra;if(fee>B){++over;return false;}
    Edge e=x.e+y.e;
    bool near=abs(x.l-y.l)==1||abs(x.l-y.r)==1||abs(x.r-y.l)==1||abs(x.r-y.r)==1;
    if(near){
       ++adjacent;e=Edge{};
       int f[]={x.l-1,x.l,x.r-1,x.r,y.l-1,y.l,y.r-1,y.r};sort(f,f+8);
       for(int k=0;k<8;++k){int j=f[k];if((k&&j==f[k-1])||j<=0||j>=n)continue;
          e=e+E[who(j,x,y)][who(j+1,x,y)]-E[a.a[j]][a.a[j+1]];
       }
    }
    if(a.g+e.g<=0)return false;
    double s=log(double(a.g+e.g))-fee*invB-.000002*(a.e+e.e);
    if(s<=best+1.e-13)return false;
    Plan z=a;swap(z.a[x.l],z.a[x.r]);swap(z.a[y.l],z.a[y.r]);z.assess();
    if(z.c!=fee||z.g!=a.g+e.g||z.e!=a.e+e.e)return false;
    bitset<N> seen;
    for(int i=1;i<=n;++i){
       int x=z.a[i];if(i<V[x].l||i>V[x].r||(anc[x]&~seen).any())return false;
       seen.set(x);
    }
    if(y.v>=0)++bothDebt;else ++oneDebt;
    out=z;best=s;return true;
 }
 bool solve(Plan& out,double stop){
    double begin=cpu();
    bool all=generate(begin+.58*(stop-begin));bool got=false;
    double best=a.value();
    unsigned lim=0;
    for(size_t i=0;i<groups.size();++i){
       if(!(i&127)&&cpu()+.001>=stop){all=false;break;}
       const Move& x=groups[i];if(x.v<0)continue;
       for(int j:entry[x.v]){
          if(!(++lim&511)&&cpu()+.0008>=stop){all=false;break;}
          if(size_t(j)>i||groups[j].v<0)got=examine(x,groups[j],out,best)||got;
       }
       if(!all&&cpu()+.001>=stop)break;
    }
    if(all)++finishes;
    if(got)gain=max(gain,best-a.value());
    used+=cpu()-begin;return got;
 }
};
}
