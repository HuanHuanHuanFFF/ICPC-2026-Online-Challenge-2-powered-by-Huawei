namespace PairIsland {
constexpr int M=10,T=1<<M;
struct Part{int a,b,o,p,start,l,r;};
struct Item{ll c;int g,r,from;};
struct Trail{int from,v;};
struct Data{
 int m=0,L[M],R[M],need[M],touch[M];Part q[M];Edge gain[M][M];
 ll fixedFee,unary[M][M];int restG,restR,floorG[M+1];
 ll O[T],P[T],floorC[T],allP;
 int allowed[M],mask[M+1];
};
int scopes,finished,dpSlots,trans,dropped,won,caps;double paid,peak;
bool shape(Data&d,const Plan&a,const vector<int>&places){
 const int m=d.m=places.size();if(m<2||m>M)return false;
 int owners[N],rank[N],prefO[N]={},prefP[N]={};fill(owners,owners+N,-1);
 for(int i=0;i<m;++i){
    int t=places[i];if(t<1||t>=n||(i&&places[i-1]+2>t))return false;
    int x=a.a[t],y=a.a[t+1];owners[x]=owners[y]=i;
    d.q[i]={x,y,V[x].o+V[y].o,V[x].p+V[y].p,t,max(V[x].l,V[y].l-1),min(V[x].r,V[y].r-1)};
    d.touch[i]=i&&places[i-1]+2==t;
 }
 for(int j=1;j<=n;++j){int z=a.a[j];rank[z]=j;bool fixed=owners[z]<0;
    prefO[j]=prefO[j-1]+(fixed?V[z].o:0);prefP[j]=prefP[j-1]+(fixed?V[z].p:0);
 }
 d.fixedFee=a.c;d.restG=a.g;d.restR=a.e;d.allP=0;
 for(int x=0;x<m;++x){
    auto&u=d.q[x];int l=u.l,r=u.r,req=0;
    for(int z=1;z<=n;++z)if(owners[z]<0){
       if(anc[u.a][z]||anc[u.b][z])l=max(l,rank[z]+1);
       if(desc[u.a][z]||desc[u.b][z])r=min(r,rank[z]-2);
    }else if(owners[z]!=x&&(anc[u.a][z]||anc[u.b][z]))req|=1<<owners[z];
    d.need[x]=req;d.L[x]=l;d.R[x]=r;d.allP+=u.p;
    for(int k=0;k<m;++k){
       const int t=places[k];d.unary[k][x]=ll(prefO[t-1])*u.p+ll(prefP[n]-prefP[t+1])*u.o;
       d.gain[k][x]={0,0};
       if(!d.touch[k])d.gain[k][x]=d.gain[k][x]+E[a.a[t-1]][u.a];
       if(k+1==m||!d.touch[k+1])d.gain[k][x]=d.gain[k][x]+E[u.b][a.a[t+2]];
       if(l<=t&&t<=r)d.allowed[k]|=1<<x;
    }
    d.fixedFee-=d.unary[x][x];d.restG-=d.gain[x][x].g;d.restR-=d.gain[x][x].e;
    if(d.touch[x]){auto e=E[d.q[x-1].b][u.a];d.restG-=e.g;d.restR-=e.e;}
    for(int y=0;y<x;++y)d.fixedFee-=ll(d.q[y].o)*u.p;
 }
 d.O[0]=d.P[0]=d.floorC[0]=0;const int ALL=(1<<m)-1;
 for(int mask=1;mask<=ALL;++mask){
    int x=__builtin_ctz((unsigned)mask),k=mask^(1<<x);auto&u=d.q[x];
    d.O[mask]=d.O[k]+u.o;d.P[mask]=d.P[k]+u.p;d.floorC[mask]=d.floorC[k];
    for(int v=k;v;v&=v-1){const auto&y=d.q[__builtin_ctz((unsigned)v)];d.floorC[mask]+=min(ll(u.o)*y.p,ll(y.o)*u.p);}
 }
 return d.fixedFee>=0&&d.restG>=0&&d.restR>=0;
}
bool dominates(const Item&a,const Item&b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
bool add(vector<Item>&v,Item a,int cap){
 for(const auto&b:v)if(dominates(b,a)){++dropped;return false;}
 size_t n=0;for(const auto&b:v)if(!dominates(a,b))v[n++]=b;v.resize(n);
 if(cap>0&&n>=size_t(cap)){
   auto key=[](const Item&q)->double{return .000015*q.g-.000002*q.r-q.c*invB;};
   auto it=min_element(v.begin(),v.end(),[&](auto x,auto y){return key(x)<key(y);});
   if(key(*it)>=key(a)){++caps;return false;}*it=v.back();v.pop_back();++caps;
 }
 return true;
}
bool solve(Plan&out,const Plan&a,const vector<int>&places,double end,int cap){
 const double start=cpu();if(end-start<.003)return false;
 Data d{};if(!shape(d,a,places))return false;++scopes;
 const int m=d.m,ALL=(1<<m)-1;vector<vector<Item>> h((1<<m)*m);
 vector<Trail> trail{{0,-1}};trail.reserve(4096);
 double base=a.value(),best=base;int answer=0;Item chosen{};
 auto push=[&](int mask,int x,Item q){
   if(mask==ALL){double score=DimerEngine::value(q.c,q.g,q.r);if(score<=best+1.e-13)return;
      best=score;answer=trail.size();trail.push_back({q.from,x});chosen=q;
   }else{
      auto&cell=h[mask*m+x];if(!add(cell,q,cap))return;
      trail.push_back({q.from,x});q.from=int(trail.size())-1;cell.push_back(q);
   }
 };
 ll least[M][M+1]={};
 for(int j=0;j<m;++j){
   least[j][m]=1LL<<55;for(int k=m-1;k>=0;--k)least[j][k]=(d.allowed[k]&(1<<j))?min(d.unary[k][j],least[j][k+1]):least[j][k+1];
 }
 auto extend=[&](int mask,int k,int y,int x,int rem,Item v){
   auto e=d.gain[k][x];if(k&&d.touch[k])e=e+E[d.q[y].b][d.q[x].a];
   v.c+=d.unary[k][x]+d.O[mask]*d.q[x].p;v.g+=e.g;v.r+=e.e;
   ll lower=d.floorC[rem]+(d.O[mask]+d.q[x].o)*d.P[rem];
   for(int d0=rem;d0;d0&=d0-1){lower+=least[__builtin_ctz((unsigned)d0)][k+1];if(v.c+lower>B)return;}
   if(v.c+lower<=B){++trans;push(ALL^rem,x,v);}
 };
 for(int x=0;x<m;++x)if((d.allowed[0]&(1<<x))&&!d.need[x])extend(0,0,0,x,ALL^(1<<x),{d.fixedFee,d.restG,d.restR,0});
 bool worked=true;
 for(int mask=1;mask<ALL;++mask){
   if(cpu()>=end||trail.size()>195000){worked=false;break;}
   int left=d.allowed[__builtin_popcount((unsigned)mask)]&~mask,k=__builtin_popcount((unsigned)mask);if(!left)continue;
   ++dpSlots;
   for(int i=left;i;i&=i-1){
      int x=__builtin_ctz((unsigned)i);if(d.need[x]&~mask)continue;
      const int rem=ALL^(mask|(1<<x));
      for(int b=mask;b;b&=b-1){
        int y=__builtin_ctz((unsigned)b);
        for(auto v:h[mask*m+y])extend(mask,k,y,x,rem,v);
      }
   }
 }
 finished+=worked;paid+=cpu()-start;
 if(!answer)return false;
 out=a;
 for(int i=m-1;i>=0;--i){if(!answer)return false;const auto z=trail[answer];const auto q=d.q[z.v];out.a[places[i]]=q.a;out.a[places[i]+1]=q.b;answer=z.from;}
 out.assess();if(answer||out.c!=chosen.c||out.g!=chosen.g||out.e!=chosen.r||!DimerEngine::verified(out))return false;
 ++won;peak=max(peak,best-base);return true;
}
vector<int> pickscope(Switchyard::Yard&y,const Plan&a,int seq,int want){
 const auto&f=y.f;const int m=f.t;vector<int> out;
 if(m<4)return out;
 want=min(want,m);bool taken[N]={};vector<tuple<double,int,int>> bids;
 int center=1+int((uint64_t(n)*692517107ULL+uint64_t(seq+1)*2875412179ULL)%m);
 array<int,N> h={};
 for(int u=1;u<=m;++u){
   if(seq&1){h[u]=u;continue;}
   int t=y.start[u];auto s=E[a.a[t-1]][a.a[t]]+E[a.a[t+1]][a.a[t+2]];
   h[u]=int(s.g-max(1,a.g)*.000002*s.e);
 }
 for(int u=1;u<m;++u){
   int t=y.start[u],x=f.v[u].x,j=f.v[u].y;
   for(int v=u+1;v<=m;++v){
      if(v>f.v[u].R||u<f.v[v].L)continue;
      int h0=y.start[v];const auto&g=f.v[v];auto top=[&](int p,int a0,int b0){return E[a.a[p-1]][a0]+E[b0][a.a[p+2]];};
      auto z=top(t,g.x,g.y)+top(h0,x,j)-top(t,x,j)-top(h0,g.x,g.y);
      const double val=z.g-max(1,a.g)*.000002*z.e;
      int distance=abs(center-(u+v)/2);
      bids.emplace_back(-val+(seq&1?180.:25.)*distance-50.*(v-u),u,v);
   }
 }
 if(bids.empty())return out;
 const int k=min<int>(bids.size(),12);if(k<int(bids.size()))nth_element(bids.begin(),bids.begin()+k,bids.end());
 sort(bids.begin(),bids.begin()+k);
 const auto [_,p,q]=bids[min(k-1,seq%3)];taken[p]=taken[q]=true;out={p,q};
 while(int(out.size())<want){
    double best=-1e99;int actor=0;
    for(int u=1;u<=m;++u)if(!taken[u]){
       int ok=0;double merit=-1.e80;for(int v:out){
          if(u<f.v[v].L||u>f.v[v].R||v<f.v[u].L||v>f.v[u].R)continue;
          ++ok;
          auto a1=E[f.v[u].y][f.v[v].x],a2=E[f.v[v].y][f.v[u].x];merit=max(merit,double(max(a1.g,a2.g)));
       }
       if(!ok)continue;
       double z=merit+1200.*ok-.08*h[u]-50.*abs(center-u);
       if(z>best)best=z,actor=u;
    }
    if(!actor)break;taken[actor]=true;out.push_back(actor);
 }
 sort(out.begin(),out.end());for(auto&z:out)z=y.start[z];return out;
}
bool run(Plan&out,const Plan&a,int flavor,double end){
 if(n<26||end-cpu()<.018)return false;Switchyard::Yard y{};if(!Switchyard::setup(y,a,flavor&1))return false;
 Plan best=a;bool ok=false;
 for(int i=0;i<4;++i){
   if(cpu()+.011>=end)break;auto places=pickscope(y,a,flavor*4+i,9-(i&1));if(places.size()<3)continue;
   Plan q;if(solve(q,a,places,min(end,cpu()+.032),26)&&q.value()>best.value()+1.e-13)best=q,ok=true;
 }
 if(!ok)return false;out=best;return true;
}
}
