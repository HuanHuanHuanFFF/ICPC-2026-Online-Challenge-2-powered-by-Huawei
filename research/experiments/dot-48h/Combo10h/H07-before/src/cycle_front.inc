namespace CycleFront {
constexpr int W=11;
using Bits=bitset<N>;
struct Label{ll c,tail;int g,r;Bits take;};
struct Cell{vector<Label> a[2];};
struct Context{Bits prefix;ll o,p,rx,ry;};
int cycles,width,completed,blooms,items,badDAG,badCost,topLive,bestCount;
double paid,witness=-1e55;
int low[N],high[N],group[N],pos[N],flag[N],slot[N],priceMin[N][N];
bool dominates(const Label&a,const Label&b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
double score(const Label&a){return (a.g==0&&n>1?-60.:log((double)max(1,a.g)))-a.c*invB-.000002*a.r;}
void add(vector<Label>&a,Label q,int cap,double scale){
 for(const auto& v:a)if(dominates(v,q))return;
 size_t w=0;for(size_t j=0;j<a.size();++j)if(!dominates(q,a[j]))a[w++]=a[j];a.resize(w);a.push_back(q);
 if(cap<1||a.size()<=size_t(2*cap))return;
 vector<pair<double,int>> axis;vector<Label> v;vector<unsigned char> used(a.size());
 const double p=scale*invB,r=scale*.000002;
 for(int i=0;i<5;++i){
   axis.clear();double c=i==0?0.62:i==1?1.47:i==2?2.9:1.;double e=i==3?2.1:i==4?.39:1.;
   for(int j=0;j<int(a.size());++j){const auto z=a[j];axis.emplace_back(-(z.g-c*p*z.c-e*r*z.r),j);}
   sort(axis.begin(),axis.end());
   for(int j=0,k=0;j<int(axis.size())&&k<max(1,cap/5);++j)if(!used[axis[j].second]){
      used[axis[j].second]=1;v.push_back(a[axis[j].second]);++k;
   }
 }
 a.swap(v);
}
bool run(Plan&out,const Plan&a,const Plan&b,int maxWidth,int cap,double end){
 const double start=cpu();if(n<3||start+.0015>=end)return false;
 for(int i=1;i<=n;++i)pos[a.a[i]]=i;
 fill(group,group+n+1,-2);
 for(int i=1;i<=n;++i)if(a.a[i]==b.a[i])group[i]=-1;
 cycles=0;width=0;
 for(int i=1;i<=n;++i)if(group[i]==-2){
    int s=i,t=i;
    for(int j=i;group[j]==-2;j=pos[b.a[j]]){group[j]=cycles;s=min(s,j);t=max(t,j);}
    low[cycles]=s;high[cycles]=t;++cycles;
 }
 if(cycles==0)return false;
 int active=0,hook[N]={},mask=0,seenMask=0;
 for(int i=1;i<=n;++i){
   int c=group[i];if(c<0)continue;
   if(i==low[c]){const int b=__builtin_ctz((unsigned)(mask+1)&~(unsigned)mask);slot[c]=b;mask|=1<<b;active++;}
   hook[i]=1<<slot[c];width=max(width,active);seenMask=max(seenMask,slot[c]+1);
   if(i==high[c])mask^=hook[i],--active;
   if(seenMask>maxWidth||seenMask>W)return false;
 }
 const int states=1<<seenMask;
 vector<Cell> before(states),after(states);
 vector<Context> context(states);
 ll baseMin=0,rightMin[N]={},totalP=0;
 for(int i=1;i<=n;++i){
  if(!(i&15)&&cpu()>=end)return false;
  totalP+=V[i].p;priceMin[i][i]=0;
  for(int j=1;j<i;++j){
    int x=min(V[i].o*V[j].p,V[j].o*V[i].p);
    priceMin[i][j]=priceMin[j][i]=x;rightMin[i]+=x;rightMin[j]+=x;baseMin+=x;
  }
 }
 ll baseO=0,baseP=0,capO[W]={},capP[W]={},capC[W][N]={};Bits base,delta[W];
 before[0].a[0].push_back({Cbase,baseMin,Q,0,{}});
 active=0;double best=max(a.value(),b.value());Label win{};bool found=false;vector<int> nextLive(states);
 vector<int> used{0},news;
 for(int t=1;t<=n;++t){
    if(cpu()>=end)break;
    const int x=a.a[t],y=b.a[t],c=group[t],bit=hook[t],lbit=c>=0?slot[c]:-1;
    const bool opening=c>=0&&t==low[c],closing=c>=0&&t==high[c];
    for(int z:news){after[z].a[0].clear();after[z].a[1].clear();}
    news.clear();
    Context z0{base,baseO,baseP,rightMin[x],rightMin[y]};context[0]=z0;
    for(int i=active;i;i=(i-1)&active){
       context[i]=z0;
       for(int rest=i;rest;rest&=rest-1){
          int j=__builtin_ctz((unsigned)rest);auto& u=context[i];u.prefix^=delta[j];u.o+=capO[j];u.p+=capP[j];u.rx-=capC[j][x];u.ry-=capC[j][y];
       }
       if((i&63)==0&&cpu()>=end)break;
    }
    if(cpu()>=end)break;
    int touches=0;
    for(int k:used){
       if((++touches&15)==0&&cpu()>=end)break;
       const auto& z=context[k];
       int b0=c>=0?int(bool(k&bit)):0,b1=b0;
       if(opening)b1=1;
       for(int h=b0;h<=b1;++h){
          int v=h?y:x;
          if((anc[v]&~z.prefix).any()){++badDAG;continue;}
          if(z.prefix[v]||V[v].l>t||V[v].r<t)continue;
          const ll plus=z.o*V[v].p,afterCost=(z.o+V[v].o)*(totalP-z.p-V[v].p),cutTerm=h?z.ry:z.rx;
          int j=closing?k&~bit:opening&&h?k|bit:k;
          if(nextLive[j]!=t){nextLive[j]=t;news.push_back(j);}
          for(int u=0;u<2;++u){
             const int prev=u?b.a[t-1]:a.a[t-1];const auto e=E[prev][v];
             for(const auto& p:before[k].a[u]){
                auto z=p;z.c+=plus;z.tail-=cutTerm;z.g+=e.g;z.r+=e.e;
                if(z.c+afterCost+z.tail>B){++badCost;continue;}
                if(opening)z.take[c]=h;
                ++items;
                if(t==n){double v=score(z);if(v>best+1.e-13){best=v;win=z;found=true;++blooms;}}
                else add(after[j].a[h],z,cap,max(a.g,b.g));
             }
          }
       }
    }
    if(cpu()>=end)break;
    if(t==n){++completed;break;}
    before.swap(after);used.swap(news);
    topLive=max(topLive,(int)used.size());
    base.set(x);baseO+=V[x].o;baseP+=V[x].p;
    if(c>=0){
      active|=bit;
      if(closing){active&=~bit;delta[lbit].reset();capO[lbit]=capP[lbit]=0;fill(capC[lbit],capC[lbit]+n+1,0);}
      else{delta[lbit].flip(x);delta[lbit].flip(y);capO[lbit]+=V[y].o-V[x].o;capP[lbit]+=V[y].p-V[x].p;}
    }
    for(int j=1;j<=n;++j){rightMin[j]-=priceMin[j][x];if(c>=0&&!closing)capC[lbit][j]+=priceMin[j][y]-priceMin[j][x];}
 }
 paid+=cpu()-start;
 if(!found)return false;
 for(int i=1;i<=n;++i)out.a[i]=group[i]>=0&&win.take[group[i]]?b.a[i]:a.a[i];
 out.assess();if(out.c!=win.c||out.g!=win.g||out.e!=win.r||win.tail!=0||out.c>B)return false;
 Bits used0;for(int i=1;i<=n;++i){const int x=out.a[i];if(used0[x]||V[x].l>i||V[x].r<i||(anc[x]&~used0).any())return false;used0.set(x);}
 bestCount=win.take.count();witness=best-max(a.value(),b.value());return true;
}
}
