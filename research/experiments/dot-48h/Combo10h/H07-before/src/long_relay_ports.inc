int relay_proposals,relay_pairs,relay_installed,relay_length,relay_partial,relay_dual,relay_overlap;
void longRelayPorts(Fixture&f,const Plan&a,int cap,double end,int posture){
 struct Action{int from,to,holes;ll c;Edge e;float merit;};
 struct Cue{Action a,b;bool pair;float merit;};
 int O[N]={},P[N]={},L[N]={},R[N]={},D[N]={},width[N]={},d0=0;
 for(int i=1;i<=n;++i){const int x=a.a[i];O[i]=O[i-1]+V[x].o;P[i]=P[i-1]+V[x].p;
   L[i]=L[i-1]+(i-1<V[x].l);R[i]=R[i-1]+(i+1>V[x].r);++D[f.lo[x]];--D[f.hi[x]+1];
 }
 for(int i=1;i<=n;++i)d0+=D[i],width[i]=d0;
 const double G=max(1,a.g),race=G*invB*(posture?.47:1.13),risk=G*.000002;
 auto los=[&](int x,int y){auto e=E[x][y];return e.g-risk*e.e;};
 auto arc=[&](int j){return E[a.a[j]][a.a[j+1]];};
 auto build=[&](int i,int j){
    Action u{};u.from=i;u.to=j;const int x=a.a[i];
    Edge port;
    if(i<j){
       u.holes=L[j]-L[i];u.c=ll(O[j]-O[i])*V[x].p-ll(V[x].o)*(P[j]-P[i]);
       u.e=E[a.a[i-1]][a.a[i+1]]+E[a.a[j]][x]+E[x][a.a[j+1]]-arc(i-1)-arc(i)-arc(j);
       port=E[a.a[j]][x];auto e=E[x][a.a[j+1]];if(e.g-risk*e.e>port.g-risk*port.e)port=e;
    }else{
       u.holes=R[i-1]-R[j-1];u.c=ll(V[x].o)*(P[i-1]-P[j-1])-ll(O[i-1]-O[j-1])*V[x].p;
       u.e=E[a.a[j-1]][x]+E[x][a.a[j]]+E[a.a[i-1]][a.a[i+1]]-arc(j-1)-arc(i-1)-arc(i);
       port=E[a.a[j-1]][x];auto e=E[x][a.a[j]];if(e.g-risk*e.e>port.g-risk*port.e)port=e;
    }
    double size=abs(i-j);
    u.merit=u.e.g-risk*u.e.e-race*u.c+.72*(port.g-risk*port.e)+135.*min(138.,size)-1060.*u.holes;
    return u;
 };
 vector<Action> pick[2];
 auto rank=[](Action a,Action b){return a.merit>b.merit;};
 for(int i=1;i<=n;++i){
    if(!(i&7)&&cpu()+.005>=end)break;
    const int x=a.a[i],l=V[x].l,r=V[x].r;Action p[2]{{0,0,0,0,{},-1.e30f},{0,0,0,0,{},-1.e30f}};
    for(int j=l;j<=r;++j)if(abs(i-j)>=9){
       if((i<j?L[j]-L[i]:R[i-1]-R[j-1])>min(19,abs(i-j)/3))continue;
       auto q=build(i,j);int side=i<j;
       if(q.merit>p[side].merit)p[side]=q;
    }
    for(int j=0;j<2;++j)if(p[j].from)pick[j].push_back(p[j]);
 }
 vector<Cue> ready;
 for(int p=0;p<2;++p){
    const int cp=min<int>(24,pick[p].size());if(cp<int(pick[p].size()))nth_element(pick[p].begin(),pick[p].begin()+cp,pick[p].end(),rank);
    pick[p].resize(cp);sort(pick[p].begin(),pick[p].end(),rank);relay_proposals+=cp;
    for(auto a:pick[p])ready.push_back({a,{},false,a.merit});
 }
 for(int mode=0;mode<2;++mode){
    for(int iv=0;iv<min<int>(12,pick[mode].size())&&cpu()+.0017<end;++iv){
       const auto b=pick[mode][iv];const int i=b.from,j=b.to,k=mode?j+1:j-1,x=a.a[i];
       if(k<2||k>=n)continue;
       vector<Cue> pairs;
       for(int u=(mode?k+9:1);u<=(mode?n:k-9);++u){
          const int y=a.a[u];if(k<V[y].l||k>V[y].r||(mode?L[j]-L[i]+R[u-1]-R[k-1]:L[k]-L[u]+R[i-1]-R[j-1])>16)continue;
          const Action other=build(u,k),p0=mode?b:other,q0=mode?other:b;
          const int t=p0.to,lead=a.a[p0.from],tail=a.a[q0.from];
          if(los(lead,tail)<36000.)continue;
          Edge exact=p0.e+q0.e+E[lead][tail]+E[a.a[t]][a.a[t+1]]-E[lead][a.a[t+1]]-E[a.a[t]][tail];
          double score=exact.g-risk*exact.e-race*(p0.c+q0.c)+.62*los(lead,tail)+128.*(min(120,t-p0.from)+min(120,q0.from-t-1));
          score-=1060.*(p0.holes+q0.holes);
          pairs.push_back({p0,q0,true,float(score)});
       }
       if(!pairs.empty()){
          auto comp=[](const Cue&a,const Cue&b){return a.merit>b.merit;};
          int k=min<int>(3,pairs.size());if(k<int(pairs.size()))nth_element(pairs.begin(),pairs.begin()+k,pairs.end(),comp);
          for(int j=0;j<k;++j)ready.push_back(pairs[j]),++relay_pairs;
       }
    }
 }
 sort(ready.begin(),ready.end(),[](auto&a,auto&b){return a.merit>b.merit;});
 int previous[N]={},placed[N]={},use=0,pairs=0;
 auto install=[&](const Cue& q){
    int lo[N],hi[N],count[N]={};copy(f.lo,f.lo+n+1,lo);copy(f.hi,f.hi+n+1,hi);
    vector<pair<int,int>> put;bool eligible=true;int gaps=0;
    auto move=[&](int p,int t,bool headline){
       const int x=a.a[p];if(t<V[x].l||t>V[x].r){if(headline)eligible=false;else ++gaps;return;}
       if(find(f.slots[t],f.slots[t]+f.count[t],x)!=f.slots[t]+f.count[t]||find(put.begin(),put.end(),pair<int,int>{t,x})!=put.end())return;
       if(f.count[t]+count[t]>=H){if(headline)eligible=false;else ++gaps;return;}
       put.emplace_back(t,x);++count[t];lo[x]=min(lo[x],t);hi[x]=max(hi[x],t);
    };
    auto shape=[&](Action z){
       const int i=z.from,j=z.to;move(i,j,true);
       if(i<j)for(int t=i+1;t<=j;++t)move(t,t-1,false);
       else for(int t=j;t<i;++t)move(t,t+1,false);
    };
    shape(q.a);if(q.pair)shape(q.b);
    if(!eligible||put.empty())return false;int delta[N]={};
    for(int x=1;x<=n;++x){
       if(lo[x]<f.lo[x])++delta[lo[x]],--delta[f.lo[x]];
       if(hi[x]>f.hi[x])++delta[f.hi[x]+1],--delta[hi[x]+1];
    }
    for(int i=1,z=0;i<=n;++i){z+=delta[i];if(width[i]+z>cap)return false;}
    for(auto [t,x]:put){f.slots[t][f.count[t]++]=x;++countExtra;}
    for(int i=1,z=0;i<=n;++i){z+=delta[i];width[i]+=z;f.lo[i]=lo[i];f.hi[i]=hi[i];}
    relay_partial+=gaps;relay_length=max(relay_length,abs(q.a.from-q.a.to));
    if(q.pair)relay_length=max(relay_length,abs(q.b.from-q.b.to)),++relay_dual;
    ++relay_installed;++use;return true;
 };
 // Joint alternatives are considered before consuming all width on high single relays.
 for(int mode=0;mode<2;++mode)for(const Cue& q:ready){
   if(cpu()>=end||use>=8)break;
   if((mode==0&&!q.pair)||(q.pair&&pairs>=3)||previous[q.a.from]>=1||placed[q.a.to]>=2)continue;
   if(q.pair&&(previous[q.b.from]>=1||placed[q.b.to]>=2))continue;
   if(install(q)){++previous[q.a.from];++placed[q.a.to];if(q.pair)++pairs,++previous[q.b.from],++placed[q.b.to];}
 }
}
