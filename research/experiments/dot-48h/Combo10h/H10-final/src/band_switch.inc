namespace BandSwitch {
constexpr int K=18;
using Bits=bitset<N>;
struct Choice{int l=0,r=0,w=0,m=0;double key=-1e90;};
int offered,complete,found,applied,big,changed,positive,monolithic;
long long visited,badFee,badPre,pairs;
double lift,paid;
struct Model{
 const Plan& a;
 const Choice x;
 int owner[N],at[N],alt[N],lo[N],hi[N],unary[K]{},bad[K][K][4]{};
 ll O[N]{},P[N]{},fee[K]{},extra[K][K]{},dO[K]{},dP[K]{};
 Edge e[K]{},join[K][K]{};
 Model(const Plan&q,Choice c):a(q),x(c){}
 bool get(double end){
    const int k=x.w,s=x.m;
    fill(owner,owner+N,-1);
    for(int t=1;t<=n;++t){
       int w=a.a[t];at[w]=alt[w]=t;
       O[t]=O[t-1]+V[w].o;P[t]=P[t-1]+V[w].p;
    }
    for(int u=0;u<s;++u){
       int l=x.l+u*k,r=x.r+u*k;
       for(int j=0;j<k;++j){
          int v=a.a[l+j],w=a.a[r+j];owner[v]=owner[w]=u;alt[v]=r+j;alt[w]=l+j;
          unary[u]+=alt[v]<V[v].l||alt[v]>V[v].r;
          unary[u]+=alt[w]<V[w].l||alt[w]>V[w].r;
       }
       ll a=O[l+k-1]-O[l-1],b=O[r+k-1]-O[r-1],c=P[l+k-1]-P[l-1],d=P[r+k-1]-P[r-1];
       dO[u]=b-a;dP[u]=d-c;
       fee[u]=dO[u]*(P[r-1]-P[l+k-1])-dP[u]*(O[r-1]-O[l+k-1])+b*c-a*d;
       for(int j=0;j<u;++j)extra[j][u]=extra[u][j]=dO[j]*dP[u]-dO[u]*dP[j];
    }
    for(int t=1;t<n;++t){
       int a0=a.a[t],b0=a.a[t+1],i=owner[a0],j=owner[b0];
       int a1=a.a[alt[a0]],b1=a.a[alt[b0]];
       const auto z=E[a0][b0];
       if(i==j){if(i>=0)e[i]=e[i]+E[a1][b1]-z;continue;}
       if(i>=0)e[i]=e[i]+E[a1][b0]-z;
       if(j>=0)e[j]=e[j]+E[a0][b1]-z;
       if(i>=0&&j>=0){
          const auto v=E[a1][b1]-E[a1][b0]-E[a0][b1]+z;
          join[i][j]=join[i][j]+v;join[j][i]=join[j][i]+v;
       }
    }
    for(int u=1;u<=n;++u){
       if(!(u&31)&&cpu()>=end)return false;
       for(int v:V[u].suc){
          int p=owner[u],q=owner[v];
          if(p<0&&q<0)continue;
          if(p<0){unary[q]+=at[u]>=alt[v];continue;}
          if(q<0){unary[p]+=alt[u]>=at[v];continue;}
          if(p==q){unary[p]+=alt[u]>=alt[v];continue;}
          for(int i=0;i<2;++i)for(int j=0;j<2;++j){
             int left=i?alt[u]:at[u],right=j?alt[v]:at[v];
             if(left>=right){
                ++bad[p][q][i+2*j];++bad[q][p][j+2*i];
             }
          }
       }
    }
    return true;
 }
 bool solve(Plan&out,double end){
    if(!get(end))return false;
    const unsigned cap=1u<<x.m;
    ll c=a.c;Edge g{a.g,a.e};
    unsigned state=0,saved=0;int violation=0;double mark=a.value()+1.e-13;
    bool done=true;
    for(unsigned t=1;t<cap;++t){
       if(!(t&1023)&&cpu()+.0005>=end){done=false;break;}
       int i=__builtin_ctz(t),v=state>>i&1,sign=v?-1:1;
       ll q=fee[i];Edge h=e[i];int b=sign*unary[i];
       for(int j=0;j<x.m;++j)if(j!=i){
          int m=2*(state>>j&1);
          if(m){q+=extra[i][j];h=h+join[i][j];}
          b+=bad[i][j][m+1-v]-bad[i][j][m+v];
       }
       c+=sign*q;g.g+=sign*h.g;g.e+=sign*h.e;violation+=b;state^=1u<<i;++visited;
       if(violation){++badPre;continue;}
       if(c>B){++badFee;continue;}
       if(g.g<=0)continue;
       double z=log(double(g.g))-c*invB-.000002*g.e;
       if(z>mark){mark=z;saved=state;}
    }
    complete+=done;
    if(!saved)return false;
    Plan q=a;
    for(int j=0;j<x.m;++j)if(saved>>j&1)for(int u=0;u<x.w;++u)
       swap(q.a[x.l+j*x.w+u],q.a[x.r+j*x.w+u]);
    q.assess();if(q.c>B||abs(q.value()-mark)>2.e-12)return false;
    Bits seen;for(int i=1;i<=n;++i){
       int y=q.a[i];if(i<V[y].l||i>V[y].r||(anc[y]&~seen).any())return false;
       seen.set(y);
    }
    int k=__builtin_popcount(saved);big=max(big,k);changed=max(changed,k*x.w*2);
    monolithic+=saved==cap-1;
    for(int i=0;i<x.m;++i)if(saved>>i&1){
       double point=log(double(max(1,a.g+e[i].g)))-(a.c+fee[i])*invB-.000002*(a.e+e[i].e);
       if(a.c+fee[i]<=B&&point>a.value()+1.e-13)++positive;
    }
    out=q;return true;
 }
};
vector<Choice> propose(const Plan&a,double stop){
 vector<Choice> best;
 const double mass=max(1,a.g),risk=.000002*mass;
 for(auto [k,m]:{pair<int,int>{1,14},{2,12},{3,10},{1,18},{5,8},{7,7}}){
    int span=k*m;if(2*span>n)continue;
    if(cpu()>=stop)break;
    int l[N],r[N];
    for(int t=1;t+k-1<=n;++t){l[t]=1;r[t]=n-k+1;
      for(int j=0;j<k;++j){int x=a.a[t+j];l[t]=max(l[t],V[x].l-j);r[t]=min(r[t],V[x].r-j);}
    }
    Choice pick;
    for(int z=1;z+2*span-1<=n;z+=k){
       if((z&7)==0&&cpu()>=stop)break;
       for(int y=z+span;y+span-1<=n;y+=k){
          unsigned use=0;
          for(int j=0;j<m;++j){int a=z+j*k,b=y+j*k;
             if(l[a]<=b&&b<=r[a]&&l[b]<=a&&a<=r[b])use|=1u<<j;
          }
          if(__builtin_popcount(use)<m/2)continue;
          auto who=[&](int t,bool flip){
             if(!flip)return a.a[t];
             if(z<=t&&t<z+span)return use>>((t-z)/k)&1?a.a[t+y-z]:a.a[t];
             if(y<=t&&t<y+span)return use>>((t-y)/k)&1?a.a[t+z-y]:a.a[t];
             return a.a[t];
          };
          double fast=0.,possible=0.;
          for(int j=0;j<=m;++j){
             for(int s:{z+j*k-1,y+j*k-1}){
                if(!s||s>=n||(s==z+span-1&&s==y-1))continue;
                auto v=[&](bool l,bool r){Edge e=E[who(s,l)][who(s+1,r)];return e.g-risk*e.e;};
                double z0=v(0,0),all=v(1,1);
                fast+=all-z0;possible+=max({z0,all,v(0,1),v(1,0)})-z0;
             }
          }
          double score=fast+.13*possible+.05*((y-z)*.001*n)+3200*__builtin_popcount(use);
          if(score>pick.key)pick={z,y,k,m,score};
       }
    }
    if(pick.l)best.push_back(pick);
 }
 sort(best.begin(),best.end(),[](auto a,auto b){return a.key>b.key;});
 return best;
}
bool run(Plan&out,const Plan&a,double end){
 if(n<47||cpu()+.013>=end)return false;
 const double start=cpu();bool ok=false;double v=a.value();
 auto q=propose(a,min(end-.012,start+.068));
 for(auto& s:q){
    if(cpu()+.0012>=end)break;
    ++offered;Model M(a,s);Plan p;
    if(M.solve(p,min(end,cpu()+.033))&&p.value()>v+1.e-13){ok=true;out=p;v=p.value();}
 }
 if(ok){++found;lift=max(lift,v-a.value());}
 paid+=cpu()-start;return ok;
}
}
