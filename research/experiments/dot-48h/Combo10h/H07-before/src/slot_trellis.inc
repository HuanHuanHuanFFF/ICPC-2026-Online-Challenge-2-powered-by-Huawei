namespace SlotTrellis {
using Bits=bitset<N>;
constexpr int W=13,H=4;
struct Fixture {int slots[N][H]={},count[N]={},lo[N]={},hi[N]={};};
struct Label {ll c,tail;int g,r,path;};
struct Step{int parent;uint16_t item;};
struct Cell{vector<Label> h[H];};
struct Cover{ll o,p;Bits seen;};
int width,softEdges,ignored,contexts,expanded,completed,accepts,statesUsed,fullLayers,countExtra;
int horizonLo[N][H],horizonHi[N][H],extraDrop,arenaMax,arenaCollect;
double paid,witness;
int mn[N][N];
inline double value(Label a){return (a.g==0&&n>1?-60.:log(double(max(1,a.g))))-a.c*invB-.000002*a.r;}
bool addSource(Fixture&f,const Plan&base,const Plan&donor,int cap,double end){
 int pos[N]={},windows[N]={};
 for(int t=1;t<=n;++t){pos[base.a[t]]=t;for(int u=f.lo[t];u<=f.hi[t];++u)++windows[u];}
 Bits seen;vector<vector<int>> ciclos;
 for(int t=1;t<=n;++t)if(!seen[t]){
   vector<int> v;
   for(int j=t;!seen[j];j=pos[donor.a[j]]){seen.set(j);v.push_back(j);}
   if(v.size()>1)ciclos.push_back(move(v));
 }
 auto cost=[&](const vector<int>&v){int val=0;for(int t:v)val+=abs(t-pos[donor.a[t]]);return val;};
 sort(ciclos.begin(),ciclos.end(),[&](const auto&a,const auto&b){return cost(a)<cost(b);});
 for(const auto& row:ciclos){
   if(cpu()>=end)return false;
   int delta[N]={};bool room=true;
   for(int t:row){int x=donor.a[t];if(f.count[t]>=H){room=false;break;}
     if(t<f.lo[x]){++delta[t];--delta[f.lo[x]];}
     if(t>f.hi[x]){++delta[f.hi[x]+1];--delta[t+1];}
   }
   for(int p=1,d=0;p<=n&&room;++p){d+=delta[p];if(windows[p]+d>cap)room=false;}
   if(!room){++ignored;continue;}
   for(int t:row){int x=donor.a[t],k=0;while(k<f.count[t]&&f.slots[t][k]!=x)++k;
     if(k==f.count[t])f.slots[t][f.count[t]++]=x,++softEdges;
     f.lo[x]=min(f.lo[x],t);f.hi[x]=max(f.hi[x],t);
   }
   for(int p=1,d=0;p<=n;++p){d+=delta[p];windows[p]+=d;}
 }
 return true;
}
void neighborPorts(Fixture&f,const Plan&a,int width,int flavor,double end){
 int O[N]={},P[N]={},windows[N]={},delta[N]={};
 for(int t=1;t<=n;++t){int x=a.a[t];O[t]=O[t-1]+V[x].o;P[t]=P[t-1]+V[x].p;++delta[f.lo[x]];--delta[f.hi[x]+1];}
 for(int i=1,q=0;i<=n;++i){q+=delta[i];windows[i]=q;}
 const double g=max(1,a.g);
 struct Swap{int x,y;double v;};vector<Swap> v;
 auto has=[&](int p,int x){return find(f.slots[p],f.slots[p]+f.count[p],x)!=f.slots[p]+f.count[p];};
 for(int i=1;i<n;++i){
   if((i&7)==0&&cpu()>=end)break;
   int x=a.a[i];
   for(int j=i+1;j<=min(i+62,n);++j){int y=a.a[j];
     if(j>V[x].r||i<V[y].l||f.count[i]>=H||f.count[j]>=H||(has(i,y)&&has(j,x)))continue;
     const ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p+ll(V[y].o-V[x].o)*(P[j-1]-P[i])+ll(V[x].p-V[y].p)*(O[j-1]-O[i]);
     const auto item=[&](int p){return p==i?y:p==j?x:a.a[p];};
     auto seam=[&](int p){return E[item(p)][item(p+1)]-E[a.a[p]][a.a[p+1]];};
     auto e=seam(i-1)+seam(i)+seam(j);if(j>i+1)e=e+seam(j-1);
     double merit=e.g-g*(invB*d+.000002*e.e);
     if(flavor==2)merit=double((uint64_t(i)*898823662848723ULL^uint64_t(j)*36323586251963271ULL)%1000003ULL)-.6*abs(i-j);
     else merit+=190.*min(20,j-i);
     v.push_back({i,j,merit});
   }
 }
 if(v.size()>45){nth_element(v.begin(),v.begin()+45,v.end(),[](auto a,auto b){return a.v>b.v;});v.resize(45);}
 sort(v.begin(),v.end(),[](auto a,auto b){return a.v>b.v;});int done=0;
 for(auto [i,j,merit]:v){
   if(done>=14||cpu()>=end)break;
   int x=a.a[i],y=a.a[j];if(f.count[i]>=H||f.count[j]>=H||(has(i,y)&&has(j,x)))continue;
   bool room=true;
   for(int p=i;p<=j;++p)if(windows[p]+int(p>f.hi[x])+int(p<f.lo[y])>width){room=false;break;}
   if(!room)continue;
   for(int p=i;p<=j;++p)windows[p]+=int(p>f.hi[x])+int(p<f.lo[y]);
   if(!has(i,y))f.slots[i][f.count[i]++]=y,++countExtra;
   if(!has(j,x))f.slots[j][f.count[j]++]=x,++countExtra;
   f.lo[y]=min(f.lo[y],i);f.hi[x]=max(f.hi[x],j);++done;
 }
}
bool dominates(const Label&a,const Label&b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
bool above(const Label&a,const Label&b,int Lo,int Hi){
 if(dominates(a,b))return true;
#ifdef SLOT_CORRIDOR
 if(a.c>b.c)return false;
 using W=__int128_t;
 const W loss=W(a.c-b.c)*500000+W(a.r-b.r)*B,scale=W(B)*500000;
 if(a.g==b.g)return loss<=0;
 const ll s=a.g>b.g?Hi:Lo,x=a.g+s,y=b.g+s;
 if(!x)return false;
 if(!y)return true;
 const bool yes=a.g>b.g?2*W(x-y)*scale>=loss*(x+y):W(x-y)*scale>=loss*x;
 if(yes)++extraDrop;
 return yes;
#else
 return false;
#endif
}
void add(vector<Label>&a,Label q,int cap,double scale,int actor,vector<Step>&p,int Lo,int Hi){
 for(const auto& v:a)if(above(v,q,Lo,Hi))return;
 size_t w=0;for(size_t j=0;j<a.size();++j)if(!above(q,a[j],Lo,Hi))a[w++]=a[j];a.resize(w);
#ifndef SLOT_ARENA
 p.push_back({q.path,uint16_t(actor)});q.path=int(p.size())-1;a.push_back(q);
#else
 a.push_back(q);
#endif
 if(cap<1||a.size()<=size_t(2*cap))return;
 vector<pair<double,int>> xy;vector<Label> b;vector<unsigned char> seen(a.size());
 const double c=scale*invB,r=scale*.000002;
 for(int k=0;k<5;++k){
   const double v=k==0?0.52:k==1?1.43:k==2?3.4:1.;const double s=k==3?2.:k==4?.35:1.;xy.clear();
   for(int j=0;j<int(a.size());++j){auto f=a[j];xy.emplace_back(-(f.g-c*v*f.c-r*s*f.r),j);}
   sort(xy.begin(),xy.end());for(int i=0,x=0;i<int(xy.size())&&x<max(1,cap/5);++i)if(!seen[xy[i].second]){
     seen[xy[i].second]=1;b.push_back(a[xy[i].second]);++x;
   }
 }
 a.swap(b);
}
#ifdef SLOT_ARENA
bool collect(vector<Step>& p,vector<Cell>& a,const vector<int>& active,double end){
 if(cpu()+.003>=end)return false;
 vector<int> keep(p.size(),-1);keep[0]=0;
 for(int m:active)for(auto& v:a[m].h)for(auto u:v){
    for(int j=u.path;j>0&&keep[j]<0;j=p[j].parent)keep[j]=0;
 }
 size_t j=1;
 for(size_t i=1;i<p.size();++i)if(keep[i]==0){auto u=p[i];const int f=keep[u.parent];if(f<0)return false;
    p[j]={f,u.item};keep[i]=j++;
 }
 for(int m:active)for(auto& v:a[m].h)for(auto& q:v){if(keep[q.path]<0)return false;q.path=keep[q.path];}
 p.resize(j);++arenaCollect;return true;
}
#endif
bool run(Plan&out,const Plan&base,const Plan&b,const Plan&c,int w,int cap,double end,int mutant=0){
 const double arrival=cpu();if(w<2||w>W||end-arrival<.0048||n<3)return false;
 Fixture f;int side[N]={},slot[N]={},closing[N]={},lives[N]={};vector<int> opens[N],closes[N];
 for(int i=1;i<=n;++i){const int x=base.a[i];f.lo[x]=f.hi[x]=i;f.slots[i][0]=x;f.count[i]=1;}
 addSource(f,base,b,w,end);addSource(f,base,c,w,end);
 if(mutant&&cpu()+.0042<end)neighborPorts(f,base,w,mutant,min(end-.0028,cpu()+.0025));
 int alternatives=0;for(int i=1;i<=n;++i){opens[f.lo[i]].push_back(i);closes[f.hi[i]].push_back(i);alternatives+=f.count[i]-1;}
 if(alternatives<3||end-cpu()<.0028)return false;
#ifdef SLOT_CORRIDOR
 int sumLo=0,sumHi=0;
 for(int h=0;h<f.count[n];++h)horizonLo[n][h]=horizonHi[n][h]=0;
 for(int t=n-1;t>=1;--t){
   int baseLo=INT_MAX,baseHi=0;
   for(int i=0;i<f.count[t];++i){
     int l=INT_MAX,r=0;const int u=f.slots[t][i];
     for(int j=0;j<f.count[t+1];++j){const int e=E[u][f.slots[t+1][j]].g;l=min(l,e);r=max(r,e);}
     horizonLo[t][i]=sumLo+l;horizonHi[t][i]=sumHi+r;baseLo=min(baseLo,l);baseHi=max(baseHi,r);
   }
   sumLo+=baseLo;sumHi+=baseHi;
 }
#endif
 int mask=0,bits=0;
 for(int i=1;i<=n;++i){
   for(int x:opens[i]){int j=__builtin_ctz((unsigned)(mask+1)&~(unsigned)mask);slot[x]=j;mask|=1<<j;bits=max(bits,j+1);}
   if(bits>w)return false;
   lives[i]=mask;
   for(int x:closes[i])closing[i]|=1<<slot[x];mask&=~closing[i];
 }
 width=bits;
 const int M=1<<bits;vector<Cell> a(M),b0(M);vector<int> current{0},next,seen(M);
 vector<Step> path;path.reserve(2048);path.push_back({-1,0});
 ll totalP=0,floor=0,tail[N]={};
 for(int i=1;i<=n;++i){
    if(!(i&7)&&cpu()>=end)return false;
    totalP+=V[i].p;mn[i][i]=0;
    for(int j=1;j<i;++j){int v=min(V[i].o*V[j].p,V[j].o*V[i].p);mn[i][j]=mn[j][i]=v;tail[i]+=v;tail[j]+=v;floor+=v;}
 }
 Bits closed;ll closedO=0,closedP=0;double baseValue=max({base.value(),b.value(),c.value()}),best=baseValue;Label ans{};
 a[0].h[0].push_back({Cbase,floor,Q,0,0});f.count[0]=1;
 for(int t=1;t<=n;++t){
   if(cpu()>=end||path.size()>800000)break;
   arenaMax=max(arenaMax,int(path.size()));
#ifdef SLOT_ARENA
   if(path.size()>235000&&!collect(path,a,current,end))break;
#endif
   for(int x:opens[t])side[slot[x]]=x;
   for(int p:next)for(auto& v:b0[p].h)v.clear();next.clear();
   const int dro=closing[t];int tick=0;
   if(t>1&&current.empty())break;
   for(int m:current){
     if((++tick&7)==0&&(cpu()>=end||path.size()>800000))break;
     Bits used=closed;ll O=closedO,P=closedP;
     for(int f=m;f;f&=f-1){int x=side[__builtin_ctz((unsigned)f)];used.set(x);O+=V[x].o;P+=V[x].p;}
     ++contexts;
     for(int k=0;k<f.count[t];++k){
       const int x=f.slots[t][k],bit=1<<slot[x],chosen=m|bit;
       if((m&bit)||(chosen&dro)!=dro||(anc[x]&~used).any())continue;
       ll mind=tail[x];for(int m0=m;m0;m0&=m0-1)mind-=mn[x][side[__builtin_ctz((unsigned)m0)]];
       const ll fee=O*V[x].p,across=(O+V[x].o)*(totalP-P-V[x].p);
       const int j=chosen&~dro;if(seen[j]!=t){seen[j]=t;next.push_back(j);}
       for(int z=0;z<f.count[t-1];++z){
          const auto e=E[f.slots[t-1][z]][x];
          for(const auto& u:a[m].h[z]){
             Label q{u.c+fee,u.tail-mind,u.g+e.g,u.r+e.e,u.path};
             if(q.c+q.tail+across>B)continue;++expanded;
             if(t==n){double v=value(q);if(v>best+1.e-13){best=v;path.push_back({q.path,uint16_t(x)});q.path=int(path.size())-1;ans=q;++accepts;}}
             else add(b0[j].h[k],q,cap,max({base.g,b.g,c.g}),x,path,horizonLo[t][k],horizonHi[t][k]);
          }
       }
     }
   }
   if(cpu()>=end||path.size()>800000)break;
   if(t==n){++completed;break;}
#ifdef SLOT_ARENA
   for(int m:next)for(int k=0;k<f.count[t];++k)for(auto& q:b0[m].h[k]){
      path.push_back({q.path,uint16_t(f.slots[t][k])});q.path=int(path.size())-1;
   }
#endif
   for(int x:closes[t]){closed.set(x);closedO+=V[x].o;closedP+=V[x].p;for(int j=1;j<=n;++j)tail[j]-=mn[j][x];}
   a.swap(b0);current.swap(next);statesUsed=max(statesUsed,(int)current.size());
 }
 paid+=cpu()-arrival;
 if(best<=baseValue+1.e-13)return false;
 for(int i=n,h=ans.path;i>=1;--i){if(h<=0)return false;const auto u=path[h];out.a[i]=u.item;h=u.parent;}
 out.assess();if(out.c!=ans.c||out.g!=ans.g||out.e!=ans.r||ans.tail||out.c>B)return false;
 Bits t;for(int i=1;i<=n;++i){int x=out.a[i];if(x<1||x>n||t[x]||V[x].l>i||V[x].r<i||(anc[x]&~t).any())return false;t.set(x);}
 witness=best-baseValue;return true;
}
}
