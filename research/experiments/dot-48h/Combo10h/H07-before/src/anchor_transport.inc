namespace AnchorTransport {
using Set=bitset<N>;
int calls,walks,repairs,preserved,ranges,budgetMiss,accept,novel,peakDiff;
int squareCalls,squareFlow,squareFits,squareTight;ll squareMotion;
double paid;
enum class Status{no,legal,over};
bool propagate(int* lo,int* hi){
 for(int i=0;i<n;++i){int x=top[i];if(lo[x]>hi[x])return false;for(int y:V[x].suc)lo[y]=max(lo[y],lo[x]+1);}
 for(int i=n-1;i>=0;--i){int x=top[i];if(lo[x]>hi[x])return false;for(int y:V[x].pre)hi[y]=min(hi[y],hi[x]-1);}
 return true;
}
bool settle(const Causeway::Shape&s,const Set&zone,int* lo,int* hi){
 if(s.x<1||s.x>n||s.y<1||s.y>n||s.x==s.y||s.left<1||s.left+2>=n||int(zone.count())!=s.left||zone[s.x]||zone[s.y])return false;
 if(s.left+1<V[s.x].l||s.left+1>V[s.x].r||s.left+2<V[s.y].l||s.left+2>V[s.y].r)return false;
 for(int x=1;x<=n;++x){lo[x]=V[x].l;hi[x]=V[x].r;
   if(x==s.x)lo[x]=hi[x]=s.left+1;
   else if(x==s.y)lo[x]=hi[x]=s.left+2;
   else if(zone[x])hi[x]=min(hi[x],s.left);
   else lo[x]=max(lo[x],s.left+3);
 }
 return propagate(lo,hi);
}
Status run(Plan&out,const Plan&a,const Causeway::Shape&s,const Set&left,int variant,double end){
 const double t0=cpu();if(t0+.001>=end)return Status::no;
 int lo[N],hi[N],pos[N]={},ref[N]={},who[N]={};
 ++calls;
 if(!settle(s,left,lo,hi))return Status::no;
 int O[N]={},P[N]={};vector<int> missed;
 for(int t=1;t<=n;++t){int x=a.a[t];ref[x]=t;O[t]=O[t-1]+V[x].o;P[t]=P[t-1]+V[x].p;
    if(lo[x]<=t&&t<=hi[x])pos[x]=t,who[t]=x;else missed.push_back(x);
 }
 ++ranges;preserved+=n-int(missed.size());
 sort(missed.begin(),missed.end(),[&](int x,int y){return hi[x]-lo[x]<hi[y]-lo[y];});
 const double ar=max(1,a.g)*.000002;
 for(int x:missed){
    if(cpu()>=end)return Status::no;
    using Q=pair<double,int>;priority_queue<Q,vector<Q>,greater<Q>> q;
    double dist[N];int prev[N]={},via[N]={};fill(dist,dist+n+1,1.e80);dist[x]=0.;q.emplace(0.,x);
    int hole=0,from=0,step=0;
    while(!q.empty()){
       auto [cost,v]=q.top();q.pop();if(cost!=dist[v])continue;
       if(!(++step&15)&&cpu()>=end)return Status::no;
       if(!v){hole=via[0];from=prev[0];break;}
       for(int j=lo[v];j<=hi[v];++j){
          int z=who[j];if(v==z||(z&&(z==s.x||z==s.y)))continue;
          double t=37.+3.2*abs(ref[v]-j);
          auto e=E[a.a[j-1]][v]+E[v][a.a[j+1]];
          t+=max(0.,198000.-max(0.,e.g-ar*e.e))*.0007;
          if(variant==1)t+=.00019*(ll(O[j-1])*V[v].p+ll(P[n]-P[j])*V[v].o)/max(.001,double(B)*1.e-10);
          if(z&&pos[z]==ref[z]){
             auto d=E[a.a[j-1]][z]+E[z][a.a[j+1]];
             t+=25.+max(0.,d.g-ar*d.e)*.00017;
          }
          if(cost+t<dist[z]){dist[z]=cost+t;prev[z]=v;via[z]=j;q.emplace(dist[z],z);}
       }
    }
    if(!hole)return Status::no;
    ++walks;
    for(int t=hole,v=from;t;){who[t]=v;pos[v]=t;if(v==x)break;int j=via[v];v=prev[v];t=j;}
 }
 int tries=0;
 for(bool again=true;again;){
    if(cpu()>=end||tries>4*n)return Status::no;
    again=false;
    for(int t=0;t<n;++t){int x=top[t];
      for(int y:V[x].suc)if(pos[x]>pos[y]){
         const int i=pos[x],j=pos[y];if(i<lo[y]||i>hi[y]||j<lo[x]||j>hi[x])return Status::no;
         swap(who[i],who[j]);swap(pos[x],pos[y]);again=true;++tries;
      }
    }
 }
 repairs+=tries;Set seen;
 int changes=0;
 for(int t=1;t<=n;++t){int x=who[t];if(x<1||x>n||seen[x]||t<lo[x]||t>hi[x]||(anc[x]&~seen).any())return Status::no;
    seen.set(x);out.a[t]=x;changes+=x!=a.a[t];
 }
 if(out.a[s.left+1]!=s.x||out.a[s.left+2]!=s.y)return Status::no;
 out.assess();paid+=cpu()-t0;
 if(out.c>B){++budgetMiss;return Status::over;}
 peakDiff=max(peakDiff,changes);++accept;
 return Status::legal;
}
Status squareInside(Plan&out,const Plan&a,const int* lo,const int* hi,int decoration,double end){
 const double t0=cpu();if(t0+.002>=end)return Status::no;++squareCalls;
 int pos[N]={},ref[N]={},who[N]={},axis[N]={};
 const int Z=2*n+2,src=0,sink=Z-1;ll pot[2*N+2]={};int spare=0;
 for(int i=1;i<=n;++i){
    int x=a.a[i];ref[x]=i;if(lo[x]<=i&&i<=hi[x])pos[x]=i,who[i]=x;else ++spare;
    int stride=decoration==1?1024+E[a.a[i-1]][x].g/150:decoration==2?775+V[a.a[i-1]].o/83+V[x].p/36:1;
    axis[i]=axis[i-1]+stride;
 }
 auto w=[&](int x,int i){ll d=axis[ref[x]]-axis[i];return d*d;};
 int tally=0;
 for(int k=0;k<spare;++k){
    if(cpu()>=end)return Status::no;
    constexpr ll huge=1LL<<52;
    ll d[2*N+2];int from[2*N+2];fill(d,d+Z,huge);fill(from,from+Z,-1);d[src]=0;
    using W=pair<ll,int>;priority_queue<W,vector<W>,greater<W>> q;q.emplace(0,src);bool bad=false;
    auto add=[&](int a,int b,ll c){ll z=c+pot[a]-pot[b];if(z<0){bad=true;return;}
      ll v=d[a]+z;if(v<d[b]){d[b]=v;from[b]=a;q.emplace(v,b);}
    };
    while(!q.empty()&&!bad){
       auto [c,x]=q.top();q.pop();if(c!=d[x])continue;
       if((++tally&127)==0&&cpu()>=end)return Status::no;
       if(x==sink)break;
       if(x==src){for(int y=1;y<=n;++y)if(!pos[y])add(src,y,0);}
       else if(x<=n){for(int t=lo[x];t<=hi[x];++t)if(pos[x]!=t)add(x,n+t,w(x,t));}
       else{int t=x-n,y=who[t];if(y)add(x,y,-w(y,t));else add(x,sink,0);}
    }
    if(bad||from[sink]<0)return Status::no;
    const ll m=d[sink];for(int i=0;i<Z;++i)pot[i]+=min(m,d[i]);
    ++squareFlow;
    for(int slot=from[sink]-n;slot;){
       if(slot<1||slot>n)return Status::no;
       int x=from[n+slot];if(x<1||x>n)return Status::no;
       int y=pos[x];if(y&&from[x]!=n+y)return Status::no;
       who[slot]=x;pos[x]=slot;slot=y;
    }
 }
 Set seen;ll motion=0;
 for(int t=1;t<=n;++t){int x=who[t];if(x<1||x>n||seen[x]||t<lo[x]||t>hi[x]||(anc[x]&~seen).any())return Status::no;
    seen.set(x);out.a[t]=x;motion+=w(x,t);}
 ++squareFits;squareMotion+=motion;out.assess();paid+=cpu()-t0;
 if(out.c>B){++budgetMiss;return Status::over;}
 ++squareTight;return Status::legal;
}
Status square(Plan&out,const Plan&a,const Causeway::Shape&s,const Set&left,double end,int decoration=0){
 int lo[N],hi[N];if(!settle(s,left,lo,hi))return Status::no;
 return squareInside(out,a,lo,hi,decoration,end);
}
}
