namespace RayPack {
const int maxMove=22;
struct Move{int l,r,u,v;ll dx,dy,c;Edge e;double merit;};
struct Menu{vector<Move> a;int hits=0;double key=0;};
int offers,menus,windows,decode,passed,adopted,maxSlots,positives,zeroMenus,bands;
long long states;
double gain,paid;
int ray(ll x,ll y){
 if(x==0)return y?1:0;
 if(y==0)return 0;
 ll d=gcd(abs(x),abs(y));if(x<0)d=-d;
 x/=d;y/=d;
 if(x>12||y< -12||y>12)return -1;
 return 2+int(x)*25+int(y+12);
}
struct Engine{
 const Plan&a;array<int,N> pos{};ll O[N]{},P[N]{};
 Engine(const Plan& x):a(x){
    for(int i=1;i<=n;++i){int u=a.a[i];pos[u]=i;O[i]=O[i-1]+V[u].o;P[i]=P[i-1]+V[u].p;}
 }
 int at(int j,int l,int r)const{return a.a[j==l?r:j==r?l:j];}
 bool bounds(int l,int r)const{
    const auto& x=V[a.a[l]];const auto& y=V[a.a[r]];
    return x.l<=r&&r<=x.r&&y.l<=l&&l<=y.r;
 }
 bool gen(int l,int r,Move& q)const{
    int u=a.a[l],v=a.a[r];
    if(!bounds(l,r))return false;
    for(int z:V[u].pre)if((z==v?l:pos[z])>=r)return false;
    for(int z:V[u].suc)if((z==v?l:pos[z])<=r)return false;
    for(int z:V[v].pre)if((z==u?r:pos[z])>=l)return false;
    for(int z:V[v].suc)if((z==u?r:pos[z])<=l)return false;
    ll dx=V[v].o-V[u].o,dy=V[v].p-V[u].p;
    ll c=dx*(P[r-1]-P[l])-dy*(O[r-1]-O[l])+1LL*V[v].o*V[u].p-1LL*V[u].o*V[v].p;
    Edge e{};int p[]={l-1,l,r-1,r};sort(p,p+4);
    for(int t=0;t<4;++t){int j=p[t];if((t&&j==p[t-1])||j<=0||j>=n)continue;
       e=e+E[at(j,l,r)][at(j+1,l,r)]-E[a.a[j]][a.a[j+1]];
    }
    q={l,r,u,v,dx,dy,c,e,(double)e.g/max(1,a.g)-c*invB-.000002*e.e};
    return true;
 }
 static bool compatible(const Move& x,const Move& y){
    if(abs(x.l-y.l)<=1||abs(x.l-y.r)<=1||abs(x.r-y.l)<=1||abs(x.r-y.r)<=1)return false;
    const int u[2]={x.u,x.v},v[2]={y.u,y.v},s[2]={x.r,x.l},t[2]={y.r,y.l};
    for(int i=0;i<2;++i)for(int j=0;j<2;++j){
       if(s[i]>t[j]&&anc[v[j]].test(u[i]))return false;
       if(s[i]<t[j]&&anc[u[i]].test(v[j]))return false;
    }
    return !((x.l<y.l&&y.l<x.r&&x.r<y.r)||(y.l<x.l&&x.l<y.r&&y.r<x.r))||x.dx*y.dy==y.dx*x.dy;
 }
 struct Label{ll c;int g,r;uint32_t mask;};
 static bool dominates(const Label& a,const Label& b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
 bool solve(const vector<Move>& x,Plan& out,double stop)const{
    if(x.empty()||x.size()>maxMove)return false;
    ll base=a.c;
    for(size_t i=0;i<x.size();++i){
       for(size_t j=0;j<i;++j)if(!compatible(x[i],x[j]))return false;
       base+=min(0LL,x[i].c);
    }
    maxSlots=max(maxSlots,(int)x.size());++decode;
    if(base>B)return false;
    const ll money=B-base;
    vector<Label> cur{{0,a.g,a.e,0}},other;
    unsigned it=0;
    for(size_t i=0;i<x.size();++i){
       if(cpu()+.0013>=stop)return false;
       other.clear();auto v=x[i];ll shift=min(0LL,v.c);
       for(auto q:cur)for(unsigned b:{0u,1u}){
          Label j{q.c+(b?v.c:0)-shift,q.g+(b?v.e.g:0),q.r+(b?v.e.e:0),q.mask|(b<<i)};
          if(j.c>money)continue;
          ++states;
          bool ok=true;
          for(auto t:other){
             if(!(++it&1023)&&cpu()+.001>=stop)return false;
             if(dominates(t,j)){ok=false;break;}
          }
          if(!ok)continue;
          for(size_t k=0;k<other.size();){
             if(dominates(j,other[k])){other[k]=other.back();other.pop_back();}
             else ++k;
          }
          other.push_back(j);
          if(other.size()>4100)return false;
       }
       swap(cur,other);
    }
    ++passed;
    double best=a.value()+1.e-13;Label chosen{};
    for(auto q:cur){
       if(!q.mask||q.g<=0)continue;
       double y=log(double(q.g))-(q.c+base)*invB-.000002*q.r;
       if(y>best){best=y;chosen=q;}
    }
    if(!chosen.mask)return false;
    Plan u=a;
    for(size_t i=0;i<x.size();++i)if(chosen.mask>>i&1)swap(u.a[x[i].l],u.a[x[i].r]);
    u.assess();
    if(u.c!=chosen.c+base||u.g!=chosen.g||u.e!=chosen.r||u.c>B)return false;
    bitset<N> seen;
    for(int i=1;i<=n;++i){
       int j=u.a[i];if(i<V[j].l||i>V[j].r||(anc[j]&~seen).any())return false;
       seen.set(j);
    }
    ++positives;out=u;return true;
 }
 vector<Menu> collect(double stop)const{
    vector<Menu> j(338);
    for(int l=1;l<n;++l){
       if(!(l&7)&&cpu()>=stop)break;
       for(int r=l+3;r<=n;++r){
          int u=a.a[l],v=a.a[r];if(!bounds(l,r))continue;
          ++windows;
          int g=ray(V[v].o-V[u].o,V[v].p-V[u].p);if(g<0)continue;
          Move x;if(!gen(l,r,x))continue;
          ++offers;
          auto& e=j[g];++e.hits;
          if(e.a.size()>=96){
             // Merit order does not make a move illegal. Reserve cheap moves
             // as donors and quality for spending even near the budget.
             auto min=std::min_element(e.a.begin(),e.a.end(),[](const Move& u,const Move& v){return u.merit<v.merit;});
             if(x.merit>min->merit)*min=x;
             else if(x.c<0){
                auto poor=std::max_element(e.a.begin(),e.a.end(),[](const Move& u,const Move& v){return u.c<v.c;});
                if(poor!=e.a.end()&&poor->merit<.003&&x.c<poor->c)*poor=x;
             }
          }else e.a.push_back(x);
       }
    }
    vector<Menu> keep;
    for(auto& e:j){
       if(e.hits<2)continue;
       for(auto q:e.a)e.key=max(e.key,q.merit);
       e.key+=.00006*min(100,e.hits);
       keep.push_back(move(e));
    }
    bands+=keep.size();
    if(keep.size()>7){
       nth_element(keep.begin(),keep.begin()+7,keep.end(),[](const Menu& a,const Menu& b){return a.key>b.key;});
       keep.resize(7);
    }
    sort(keep.begin(),keep.end(),[](const Menu& a,const Menu& b){return a.key>b.key;});
    return keep;
 }
};
bool run(Plan& out,const Plan&a,double stop){
 if(cpu()+.012>=stop||n<38)return false;
 double t=cpu();Engine e(a);auto v=e.collect(min(stop-.006,t+.023));
 bool did=false;double high=a.value();
 for(auto& set:v)for(int mode=0;mode<3;++mode){
    if(cpu()+.0028>=stop){paid+=cpu()-t;return did;}
    const double bias=mode==1?.8:(mode==2?-.6:0.);
    sort(set.a.begin(),set.a.end(),[&](const Move& x,const Move& y){
        const double u=x.merit-bias*x.c*invB,v=y.merit-bias*y.c*invB;
        if(u!=v)return u>v;
        return x.l==y.l?x.r<y.r:x.l<y.l;
    });
    vector<Move> pick;pick.reserve(maxMove);
    if(mode==2){
       auto cheap=std::min_element(set.a.begin(),set.a.end(),[](const Move& x,const Move& y){return x.c<y.c;});
       if(cheap!=set.a.end()&&cheap->c<0)pick.push_back(*cheap);
    }
    for(auto x:set.a){
       if((int)pick.size()==maxMove)break;
       if(none_of(pick.begin(),pick.end(),[&](const Move& y){return !Engine::compatible(x,y);}))pick.push_back(x);
    }
    if(pick.size()<2){++zeroMenus;continue;}
    ++menus;
    Plan q;
    if(e.solve(pick,q,min(stop,cpu()+.011))&&q.value()>high+1.e-13){
       did=true;out=q;high=q.value();gain=max(gain,high-a.value());
    }
 }
 paid+=cpu()-t;return did;
}
}
