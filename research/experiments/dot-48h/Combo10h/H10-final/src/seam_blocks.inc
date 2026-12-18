namespace SeamBlocks {
constexpr int Max=6;
struct Swap{int i=0,j=0,k=0,deltaO=0,deltaP=0;ll cost=0;Edge g{};double rank=-1e90;};
struct Bag{Swap a[Max];int n=0;};
int polls,finished,winners,taken,proofPairs,overPair,peak,moved;
long long tried,links,rej;
double gain,paid;
void include(Bag& b,Swap x){
 int k=min(b.n,Max-1);if(b.n==Max&&x.rank<=b.a[k].rank)return;
 while(k&&x.rank>b.a[k-1].rank)b.a[k]=b.a[k-1],--k;
 b.a[k]=x;b.n=min(Max,b.n+1);
}
Edge left(const Plan&a,int i,int j){return E[a.a[i-1]][a.a[j]]-E[a.a[i-1]][a.a[i]];}
Edge right(const Plan&a,int i,int j,int w){return E[a.a[j+w-1]][a.a[i+w]]-E[a.a[i+w-1]][a.a[i+w]];}
Swap changes(const Plan&a,const ll*O,const ll*P,int i,int j,int w){
 ll q=O[i+w-1]-O[i-1],r=O[j+w-1]-O[j-1],p=P[i+w-1]-P[i-1],s=P[j+w-1]-P[j-1];
 ll fee=(r-q)*(P[j-1]-P[i+w-1])+(p-s)*(O[j-1]-O[i+w-1])+r*p-q*s;
 Edge e=left(a,i,j)+right(a,i,j,w)+left(a,j,i)+right(a,j,i,w);
 return {i,j,w,int(r-q),int(s-p),fee,e};
}
bool collide(Swap a,Swap b){
 for(int i:{a.i,a.j})for(int j:{b.i,b.j})if(i<j+b.k&&j<i+a.k)return true;
 return false;
}
pair<ll,Edge> mixed(const Plan&a,Swap x,Swap y){
 ll c=x.cost+y.cost;Edge e=x.g+y.g;int L[2]={x.i,x.j},R[2]={y.i,y.j};
 auto edge=[&](int a0,int a1,int b0,int b1){return E[a.a[a1]][a.a[b1]]-E[a.a[a1]][a.a[b0]]
                                                -E[a.a[a0]][a.a[b1]]+E[a.a[a0]][a.a[b0]];};
 for(int p=0;p<2;++p)for(int q=0;q<2;++q){
    const int i=L[p],j=R[q],sign=(p==q?1:-1);
    if(i<j){
       c+=ll(sign*x.deltaO)*y.deltaP;
       if(i+x.k==j)e=e+edge(i+x.k-1,L[p^1]+x.k-1,j,R[q^1]);
    }else{
       c+=ll(sign*y.deltaO)*x.deltaP;
       if(j+y.k==i)e=e+edge(j+y.k-1,R[q^1]+y.k-1,i,L[p^1]);
    }
 }
 return {c,e};
}
double merit(ll t,int g,int r){return (g?log(double(g)):-60.)-t*invB-.000002*r;}
bool run(Plan&out,const Plan&a,double stop){
 if(n<24||cpu()+.009>=stop)return false;
 ++polls;const double t=cpu(),until=t+.70*(stop-t),mass=max(1,a.g),rho=.000002*mass,pay=mass*invB;
 auto L=make_unique<array<array<Bag,2>,N>>(),R=make_unique<array<array<Bag,2>,N>>();
 ll O[N]{},P[N]{};
 for(int i=1;i<=n;++i){O[i]=O[i-1]+V[a.a[i]].o;P[i]=P[i-1]+V[a.a[i]].p;}
 auto quality=[&](Edge e){return e.g-rho*e.e;};
 for(int w:{7,1,13,3,21,5,34,9}){
    if(w*2+1>n||cpu()>=until)continue;
    int l[N],r[N];bitset<N> members[N],pred[N];
    for(int i=1;i+w-1<=n;++i){
       l[i]=1;r[i]=n-w+1;
       for(int j=0;j<w;++j){
          int x=a.a[i+j];l[i]=max(l[i],V[x].l-j);r[i]=min(r[i],V[x].r-j);
          members[i].set(x);pred[i]|=anc[x];
       }
    }
    for(int i=1;i+w*2<=n;++i){
       if((i&7)==0&&cpu()>=until)break;
       int z=w>=5?1:0;
       for(int j=max(i+w+1,l[i]);j<=r[i];++j){
          if(i<l[j]||i>r[j]||(pred[j]&members[i]).any())continue;
          ++tried;
          Swap q=changes(a,O,P,i,j,w);
          double v=quality(q.g)-pay*q.cost;
          q.rank=v-quality(left(a,i,j));include((*L)[i][z],q);
          q.rank=v-quality(left(a,j,i));include((*L)[j][z],q);
          q.rank=v-quality(right(a,i,j,w));include((*R)[i+w-1][z],q);
          q.rank=v-quality(right(a,j,i,w));include((*R)[j+w-1][z],q);
       }
    }
 }
 double old=a.value(),best=old+1.e-13;bool won=false;
 for(int k=1;k<n;++k){
    if((k&7)==0&&cpu()+.0007>=stop)break;
    for(auto& a0:(*R)[k])for(auto& a1:(*L)[k+1])for(int i=0;i<a0.n;++i)for(int j=0;j<a1.n;++j){
       Swap x=a0.a[i],y=a1.a[j];
       if(collide(x,y))continue;
       ++links;
       auto [fee,e]=mixed(a,x,y);const ll c=a.c+fee;
       if(c>B)continue;
       const bool m0=a.c+x.cost>B||merit(a.c+x.cost,a.g+x.g.g,a.e+x.g.e)<old+1.e-13;
       const bool m1=a.c+y.cost>B||merit(a.c+y.cost,a.g+y.g.g,a.e+y.g.e)<old+1.e-13;
       if(!m0&&!m1)continue;
       const double v=merit(c,a.g+e.g,a.e+e.e);if(v<=best)continue;
       Plan q=a;auto tack=[&](Swap z){for(int i=0;i<z.k;++i)swap(q.a[z.i+i],q.a[z.j+i]);};
       tack(x);tack(y);q.assess();
       if(q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;continue;}
       bitset<N> seen;bool valid=true;
       for(int i=1;i<=n;++i){
          int x=q.a[i];if(V[x].l>i||V[x].r<i||(anc[x]&~seen).any()){valid=false;break;}seen.set(x);
       }
       if(!valid)continue;
       const int width=max(x.k,y.k);peak=max(peak,width);
       moved=max(moved,2*(x.k+y.k));proofPairs+=m0&&m1;
       overPair+=a.c+x.cost>B||a.c+y.cost>B;
       best=v;out=q;won=true;
    }
 }
 ++finished;
 if(won){++winners;gain=max(gain,best-old);}
 paid+=cpu()-t;return won;
}
}
