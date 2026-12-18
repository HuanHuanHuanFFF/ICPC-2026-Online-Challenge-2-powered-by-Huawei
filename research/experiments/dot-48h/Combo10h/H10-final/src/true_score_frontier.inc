namespace TrueFrontier {
using Wide=__int128;
constexpr ll scale=1LL<<56;
int tested,completed,issued,unknown,maxLayer;
long long compared,arcs;
double spent;
struct Interval{ll lo,hi;};
ll lower(ll a,ll b){return ll(Wide(a)*b/scale);}
ll upper(ll a,ll b){return ll((Wide(a)*b+scale-1)/scale);}
Interval logPart(ll a,ll b){
 if(a==b)return {0,0};
 const ll num=a-b,den=a+b;
 ll low=ll(Wide(num)*scale/den),high=ll((Wide(num)*scale+den-1)/den);
 const ll x=lower(low,low),y=upper(high,high);
 ll l=0,r=0;
 // z=(a-b)/(a+b) is in [0,1/3]; after 24 positive terms
 // 2*z^49/(49*(1-z*z)) is strictly smaller than one scaled unit.
 for(int i=0;i<24;++i){
    int d=i*2+1;l+=2*low/d;r+=(2*high+d-1)/d;
    low=lower(low,x);high=upper(high,y);
 }
 return {l,r+1};
}
Interval logQuality(int x){
 const int d=31-__builtin_clz(unsigned(x));
 static const auto z=logPart(2,1);auto q=logPart(x,1LL<<d);
 return {q.lo+d*z.lo,q.hi+d*z.hi};
}
int compare(ll c,int g,int r,ll d,int h,int s,bool stats=true){
 if(stats)++compared;
 if(!g||!h)return g==h?0:g>h?1:-1;
 const Wide diff=Wide(c-d)*500000+Wide(r-s)*B;
 if(g==h)return diff==0?0:(diff<0?1:-1);
 auto u=logQuality(g),v=logQuality(h);
 const Wide den=Wide(B)*500000,num=diff*scale;
 const ll L=ll(num/den-(num%den<0)),H=ll(num/den+(num%den>0));
 if(u.lo-v.hi>H)return 1;
 if(u.hi-v.lo<L)return -1;
 return 2;
}
struct Label{ll fee;int g,r;unsigned key,from;};
struct Group{unsigned key;vector<Label> v;};
bool solve(Plan&out,bool& cert,double until){
 if(n<2||cpu()+.0018>=until)return false;
 int d[N]{};for(int x=1;x<=n;++x)++d[V[x].l],--d[V[x].r+1];
 for(int t=1,s=0;t<=n;++t)if((s+=d[t])>11)return false;
 ++tested;
 const double now=cpu();
 auto F=make_unique<SlidingFees::Frame>();
 if(!F->prepare(min(until,now+.036),false))return false;
 const ll cap=B-F->floor;
 vector<vector<Label>> rows(n+1);rows[0].push_back({0,Q,0,0,0});
 vector<int> lookup(1<<16);
 unsigned long long work=0;ll kept=1;
 auto dominates=[](const Label&a,const Label&b){return a.fee<=b.fee&&a.g>=b.g&&a.r<=b.r;};
 for(int t=1;t<=n;++t){
    if(cpu()+.0007>=until)return false;
    const int in=F->active[t],removed=F->drop[t];
    fill(lookup.begin(),lookup.end(),0);
    vector<Group> g;
    const auto& cur=rows[t-1];g.reserve(min(size_t(1200),cur.size()*2));
    int pre[SlidingFees::K]{};
    for(int j=in;j;j&=j-1){
       int u=__builtin_ctz(unsigned(j)),x=F->ids[t][u];
       for(int y:V[x].pre)if(V[y].r>=t)pre[u]|=1<<(V[y].l<=t?F->slot[y]:SlidingFees::K);
    }
    int cells=0;
    vector<ll> charge((1<<F->number)*F->number,-1);
    for(size_t f=0;f<cur.size();++f){
       const auto& m=cur[f];const int s=m.key>>9,last=m.key&511;
       int rem=in&~s,due=rem&removed;if(due&(due-1))continue;
       if(due)rem=due;
       for(int j=rem;j;j&=j-1){
          if(!(++work&2047)&&cpu()+.0007>=until)return false;
          int u=__builtin_ctz(unsigned(j)),x=F->ids[t][u];
          if(pre[u]&~s)continue;
          ll& c=charge[s*F->number+u];
          if(c<0){
             c=F->gone[x][t];
             for(int k=s;k;k&=k-1)c+=F->fee[x][F->ids[t][__builtin_ctz(unsigned(k))]];
             auto before=[&](int y){return V[y].r<t||(V[y].l<=t&&(s>>F->slot[y]&1));};
             for(auto v:F->tri[x])if(before(v.first)&&!before(v.last))c+=v.fee;
          }
          if(m.fee+c>cap)continue;
          const unsigned key=(unsigned((s|1<<u)&~removed)<<9)|unsigned(x);
          const Edge e=E[last][x];
          Label z{m.fee+c,m.g+e.g,m.r+e.e,key,unsigned(f)};
          unsigned k0=(key*2654435761u)>>16;
          while(lookup[k0]&&g[lookup[k0]-1].key!=key)k0=(k0+1)&65535;
          if(!lookup[k0]){
             if(g.size()>=26000)return false;
             g.push_back({key,{}});lookup[k0]=g.size();
          }
          auto& v=g[lookup[k0]-1].v;
          bool ok=true;
          for(auto x:v){
             if(!(++work&2047)&&cpu()+.0007>=until)return false;
             if(dominates(x,z)){ok=false;break;}
          }
          if(!ok)continue;
          for(size_t i=0;i<v.size();)if(dominates(z,v[i])){v[i]=v.back();v.pop_back();--cells;}else ++i;
          v.push_back(z);if(++cells>21500)return false;
       }
    }
    if(!cells||(kept+=cells)>295000)return false;
    auto& next=rows[t];next.reserve(cells);maxLayer=max(maxLayer,cells);
    for(auto& v:g)next.insert(next.end(),v.v.begin(),v.v.end());
 }
 if(cpu()+.0012>=until)return false;
 const auto& end=rows[n];int pos=0;
 auto score=[&](Label v)->long double{
    return (v.g?logl(v.g):-100.L)-(long double)(F->floor+v.fee)/B-(long double)v.r/500000;
 };
 for(int i=1;i<int(end.size());++i){
    const auto& a=end[i];const auto& b=end[pos];
    int relation=compare(F->floor+a.fee,a.g,a.r,F->floor+b.fee,b.g,b.r);
    if(relation==1||(relation==2&&score(a)>score(b)))pos=i;
    if(!(i&255)&&cpu()+.00055>=until)return false;
 }
 cert=true;const auto z=end[pos];const ll cost=F->floor+z.fee;
 for(int i=0;i<int(end.size());++i)if(i!=pos){
    const auto& a=end[i];int r=compare(cost,z.g,z.r,F->floor+a.fee,a.g,a.r);
    if(r<0||r==2)cert=false;
    if(!(i&255)&&cpu()+.00055>=until){cert=false;break;}
 }
 Plan q;
 for(int t=n;t>0;--t){const auto& v=rows[t][pos];q.a[t]=v.key&511;pos=v.from;}
 q.assess();if(q.c!=cost||q.c>B||q.g!=z.g||q.e!=z.r)return false;
 bitset<N> seen;
 for(int t=1;t<=n;++t){
    int x=q.a[t];if(x<1||x>n||t<V[x].l||t>V[x].r||seen[x]||(anc[x]&~seen).any())return false;
    seen.set(x);
 }
 ++completed;issued+=cert;unknown+=!cert;
 arcs+=work;spent+=cpu()-now;out=q;return true;
}
}
