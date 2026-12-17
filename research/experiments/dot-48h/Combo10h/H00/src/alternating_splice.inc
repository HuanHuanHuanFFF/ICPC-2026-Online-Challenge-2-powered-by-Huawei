namespace Alt {
int cc[N], co[N], si[N], u[N], v[N], pos[N], diff[N], which[N];
#ifdef ALT_LOOP3
int w3[N];ll joined3=0;void third(const int*,int,int,int,double);
#endif
int rounds=0, saved=0;
Plan archive[8];
#ifdef ALT_OVERS
Plan over[3];double overrank[3]={-1e99,-1e99,-1e99};
int storedOver=0,triedOver=0;
void overspend(const Plan& p){
  const double excess=(p.c-B)*invB;
  if(excess<=0.||excess>.028)return;
  const int i=excess<.0013?0:excess<.006?1:2;
  const double rank=log((double)max(1,p.g))-.000002*p.e-.45*excess;
  if(rank>overrank[i]+.000001){overrank[i]=rank;over[i]=p;++storedOver;}
}
void donor(double stop){
  if((B-best.c)*invB>.040||cpu()>=stop)return;
  const Plan hold=cur;const uint64_t rng0=seed;
  seed^=UINT64_C(0x6a09e667f3bcc909)+rounds;
  cur=best;reset();
  for(int i=0;i<8192;++i){
    if(!(i&31)&&cpu()>=stop)break;
    Move move;
    if(!suggest(move,pick(12))||!move.ok())continue;
    move.eval();
    const ll c=cur.c+move.dc;
    if(c>B&&(c-B)*invB>.028)continue;
    const double gain=move.dx.g-max(cur.g,1000)*(.000002*move.dx.e+.42*move.dc*invB);
    if(gain<edgeScale*(.14-.10*(i/8192.))*logt[rng()&65535])continue;
    move.apply();
    overspend(cur);
  }
  cur=hold;reset();seed=rng0;
}
#endif
double spent=0.;ll words=0,one=0,two=0,other=0,checks=0,legal2=0,strict=0;
double cutoffs[]={.06,.16,.28,.43,.58,.73,.84,.96};
bool ok(const Plan& a){
  int at[N]={};
  for(int i=1;i<=n;++i){
    int x=a.a[i];
    if(x<1||x>n||at[x]||i<V[x].l||i>V[x].r)return false;
    for(int y:V[x].pre)if(!at[y])return false;
    at[x]=i;
  }
  return true;
}
double score(int g,int e,ll c){return (g==0&&n>1?-60.:log((double)max(1,g)))-invB*c-.000002*e;}
void take(Plan& p){
  p.assess();++checks;
  if(p.c<=B&&p.value()>bestVal+1e-13&&ok(p)){best=p;bestVal=p.value();++strict;}
}
void record(double phase){
  if(saved>=8||phase<cutoffs[saved])return;
  archive[saved++]=best;
}
constexpr int maxWord=57;
struct Word {double price;int x,len,phase;};
bool higher(const Word& a,const Word& b){
  if(a.price!=b.price)return a.price>b.price;
  if(a.x!=b.x)return a.x<b.x;
  return a.len<b.len;
}
bool adjacent(int x,int y){
  return x!=y&&(!x||!y||(!anc[x][y]&&max(V[x].l,V[y].l-1)<=min(V[x].r,V[y].r-1)));
}
void evaluate(const int* s,double stop){
  int nc=0;fill(which,which+n+1,-1);
  int len[3]={};
  for(int i=0;i<=n;++i)if(which[i]<0){
#ifdef ALT_LOOP3
    if(nc>=3){++other;return;}
#else
    if(nc>=2){++other;return;}
#endif
    int at=i;
    do{which[at]=nc;pos[at]=len[nc];co[len[nc]++]=at;at=s[at];}while(at!=i);
#ifdef ALT_LOOP3
    copy_n(co,len[nc],nc==0?u:nc==1?v:w3);
#else
    copy_n(co,len[nc],nc==0?u:v);
#endif
    ++nc;
  }
#ifdef ALT_LOOP3
  if(nc==3){third(s,len[0],len[1],len[2],stop);return;}
#endif
  if(nc==1){
    ++one;
    Plan p;copy_n(u,n+1,p.a);take(p);return;
  }
  ++two;
  int k=len[0]-1,l=len[1];
  fill(diff,diff+l+1,0);
  int lo=0,hi=k;
  auto forbid=[&](int a,int b){
    if(a<=b){++diff[a];--diff[b+1];}
  };
  for(int x=1;x<=n;++x){
    const int xp=pos[x];
    if(which[x]==0) for(int y:V[x].pre){
      if(which[y]==0){if(pos[y]>=xp)return;}
      else hi=min(hi,xp-1);
    }
    else for(int y:V[x].pre){
      if(which[y]==0)lo=max(lo,pos[y]);
      else {const int yp=pos[y];
        if(yp<xp)forbid(yp+1,xp);
        else{forbid(0,xp);forbid(yp+1,l-1);}
      }
    }
  }
  if(lo>hi)return;
  int lb=k,hb=0;
  for(int i=1;i<=k;++i){
    int x=u[i];if(i<V[x].l||i>V[x].r)lb=min(lb,i-1);
    if(i+l<V[x].l||i+l>V[x].r)hb=max(hb,i);
  }
  lo=max(lo,hb);hi=min(hi,lb);if(lo>hi)return;
  ll O[N]={},P[N]={};
  ll cost1=Cbase,cost2=0,o2=0,p2=0;
  Edge base{Q,0}, ring{0,0};
  for(int i=1;i<=k;++i){
    const int x=u[i];cost1+=O[i-1]*V[x].p;
    O[i]=O[i-1]+V[x].o;P[i]=P[i-1]+V[x].p;
    base=base+E[u[i-1]][x];
  }
  u[k+1]=0;
  for(int i=0;i<l;++i){
    const int x=v[i];cost2+=o2*V[x].p;o2+=V[x].o;p2+=V[x].p;ring=ring+E[x][s[x]];
  }
  // Sliding max/min yields the window interval for each rotation in O(l).
  int vmax[2*N],vmin[2*N],h1=0,t1=0,h2=0,t2=0;
  auto lower=[&](int t){return V[v[t%l]].l-t;};
  auto upper=[&](int t){return V[v[t%l]].r-t;};
  auto put=[&](int q){
    while(t1>h1&&lower(vmax[t1-1])<=lower(q))--t1;
    while(t2>h2&&upper(vmin[t2-1])>=upper(q))--t2;
    vmax[t1++]=q;vmin[t2++]=q;
  };
  for(int i=0;i<l;++i)put(i);
  int dt=0,bi=-1,bj=-1;double good=bestVal+1e-13;
  for(int t=0;t<l;++t){
    if(!(t&7)&&cpu()>=stop)break;
    const int x=v[t],y=v[t?t-1:l-1];dt+=diff[t];
    if(dt==0){
      const int a=max(lo,lower(vmax[h1])+t-1),b=min(hi,upper(vmin[h2])+t-1);
      const Edge add=base+ring-E[y][x];
      for(int j=a;j<=b;++j){
        const ll fee=cost1+cost2+O[j]*p2+o2*(P[k]-P[j]);
        if(fee>B)continue;
        ++legal2;
        const Edge g=add-E[u[j]][u[j+1]]+E[u[j]][x]+E[y][u[j+1]];
        const double rank=score(g.g,g.e,fee);
        if(rank>good){good=rank;bi=t;bj=j;}
      }
    }
    cost2+=(o2-V[x].o)*V[x].p-ll(V[x].o)*(p2-V[x].p);
    if(vmax[h1]==t)++h1;if(vmin[h2]==t)++h2;
    put(t+l);
  }
  if(bi>=0){
    Plan p;copy_n(u+1,bj,p.a+1);
    for(int t=0;t<l;++t)p.a[bj+1+t]=v[(bi+t)%l];
    copy_n(u+bj+1,k-bj,p.a+bj+l+1);
    take(p);
  }
}
#ifdef ALT_LOOP3
struct Join3 {double score;int x,y,rank;};
void third(const int* s,int plen,int qlen,int rlen,double stop){
  if(cpu()>=stop||min(qlen,rlen)>18||max(qlen,rlen)>145)return;
  ++joined3;const int id=qlen<=rlen?1:2;
  int* const q=id==1?v:w3;
  if(id==2)swap(qlen,rlen);
  const int k=plen-1,l=qlen,h=rlen;
  int a=0,b=k;
  for(int i=1;i<=k;++i){
    const int x=u[i];
    const auto& z=V[x];
    if(i+h<z.l||i>z.r)b=min(b,i-1);
    if(i+l+h<z.l||i+l>z.r)a=max(a,i);
    for(int y:z.pre){
      if(which[y]==0){if(pos[y]>=i)return;}
      else if(which[y]==id)b=min(b,i-1);
    }
  }
  fill(diff,diff+l+1,0);
  const auto bad=[&](int i,int j){if(i<=j){++diff[i];--diff[j+1];}};
  ll c0=0,o0[N]={},p0[N]={},op=0,pp=0;
  Edge cyc{0,0};
  for(int i=0;i<l;++i){
    const int x=q[i];
    for(int y:V[x].pre){
      if(which[y]==0)a=max(a,pos[y]);
      else if(which[y]==id){
        const int j=pos[y];
        if(j<i)bad(j+1,i);
        else{bad(0,i);bad(j+1,l-1);}
      }
    }
    c0+=op*V[x].p;op+=V[x].o;pp+=V[x].p;cyc=cyc+E[x][s[x]];
  }
  if(a>b)return;
  for(int i=1;i<=k;++i){o0[i]=o0[i-1]+V[u[i]].o;p0[i]=p0[i-1]+V[u[i]].p;}
  u[k+1]=0;
  const double g=max(1,best.g),ce=g*.000002,ccf=g*invB;
  Join3 top[8];for(auto& x:top)x={-1e99,-1,-1,-1};
  int dt=0;
  for(int t=0;t<l;++t){
    if(cpu()>=stop)return;
    dt+=diff[t];const int v0=q[t],v1=q[t?t-1:l-1];
    if(dt==0){
      int lo=a,hi=b;
      for(int z=0;z<l&&lo<=hi;++z){
        const auto& vv=V[q[(t+z)%l]];
        lo=max(lo,vv.l-z-1-h);
        hi=min(hi,vv.r-z-1);
      }
      const Edge keep=cyc-E[v1][v0];
      for(int i=lo;i<=hi;++i){
        const int x=u[i],y=u[i+1];
        const Edge g=keep+E[x][v0]+E[v1][y]-E[x][y];
        const ll c=c0+o0[i]*pp+op*(p0[k]-p0[i]);
        const double score=g.g-ce*g.e-ccf*c;
        const int j=min(7,(8*i)/(k+1));
        if(score>top[j].score)top[j]={score,x,v1,i};
      }
    }
    c0+=(op-V[v0].o)*V[v0].p-ll(V[v0].o)*(pp-V[v0].p);
  }
  sort(top,top+8,[](const auto& a,const auto& b){return a.score>b.score;});
  int p[N],cnt=0;
  for(auto& x:top){
    if(x.x<0||cnt++>=4||cpu()>=stop)return;
    copy_n(s,n+1,p);swap(p[x.x],p[x.y]);evaluate(p,stop);
  }
}
#endif
#ifdef ALT_GUIDE
namespace Guide {
int d[N][N],lo[N][N],hi[N][N],inp[N];
ll o[N],p[N],fee[N];Edge er[N];
ll cases=0,checked=0,won=0,exacts=0;
struct Trial {int arc,win;ll over;double value;};
bool before(const Trial& x,const Trial& y){
  if(x.arc!=y.arc)return x.arc<y.arc;
  if(x.win!=y.win)return x.win<y.win;
  if(x.over!=y.over)return x.over<y.over;
  return x.value>y.value+1e-13;
}
bool setup(const Plan& a,double stop){
  memset(d,0,sizeof d);
  for(int i=1;i<=n;++i){
    const int x=a.a[i];inp[x]=i;
    o[i]=o[i-1]+V[x].o;p[i]=p[i-1]+V[x].p;
    fee[i]=fee[i-1]+o[i-1]*V[x].p;
    er[i]=er[i-1]+E[a.a[i-1]][x];
  }
  for(int i=1;i<=n;++i)for(int y:V[a.a[i]].pre)++d[inp[y]][i];
  for(int i=1;i<=n;++i){
    if(!(i&15)&&cpu()>=stop)return false;
    int l=-N,r=N;
    for(int j=1;j<=n;++j){
      d[i][j]+=d[i-1][j]+d[i][j-1]-d[i-1][j-1];
      if(j>=i){
        const int x=a.a[j];l=max(l,V[x].l-j);r=min(r,V[x].r-j);lo[i][j]=l;hi[i][j]=r;
      }
    }
  }
  return true;
}
int rect(int l,int r,int u,int v){return d[r][v]-d[l-1][v]-d[r][u-1]+d[l-1][u-1];}
int k,seq[N],basecut[N],bnd0[N],bnd1[N],high[N];
Trial measure(const Plan& a,const int* t){
  ll c=Cbase,pre=0;
  int arc=0,win=0,last=0,at=0;Edge edges{Q,0};
  for(int i=0;i<k;++i){
    const int z=seq[i],l=t[z]+1,r=t[z+1],shift=at+1-l;
    if(l>r)return {n*n,n*n,1LL<<60,-1e99};
    win+=max(0,lo[l][r]-shift)+max(0,shift-hi[l][r]);
    for(int j=0;j<i;++j){
      const int z2=seq[j];
      if(z2>z)arc+=rect(l,r,t[z2]+1,t[z2+1]);
    }
    const ll pp=p[r]-p[l-1];
    c+=fee[r]-fee[l-1]+(pre-o[l-1])*pp;
    pre+=o[r]-o[l-1];at+=r-l+1;
    edges=edges+er[r]-er[l]+E[last][a.a[l]];last=a.a[r];
  }
  return {arc,win,max(0LL,c-B),score(edges.g,edges.e,c)};
}
bool hint(const Plan& a,const int* s){
  k=0;basecut[k++]=0;
  for(int i=1;i<n;++i)if(s[a.a[i]]!=a.a[i+1])basecut[k++]=i;
  basecut[k]=n;
  if(k<3||k>24)return false;
  int x=s[0],mp[N],mark[N]={};fill_n(mp,n+1,-1);
  for(int i=0;i<k;++i)mp[a.a[basecut[i]+1]]=i;
  for(int i=0;i<k;++i){
    const int z=mp[x];
    if(z<0||mark[z]++)return false;
    seq[i]=z;x=s[a.a[basecut[z+1]]];
  }
  return x==0;
}
bool fit(const Plan& a,double stop){
  ++cases;int t[N],opt[N];
  copy_n(basecut,k+1,t);copy_n(t,k+1,opt);
  int total=1;
  for(int i=1;i<k;++i){
    const int x=t[i];bnd0[i]=max(1,x&~3);bnd1[i]=min(n-1,bnd0[i]+3-(x<4));
  }
  for(int i=1;i<k;){
    int j=i+1;while(j<k&&bnd0[i]==bnd0[j])++j;
    const int width=bnd1[i]-bnd0[i]+1,len=j-i;
    int choices=1;for(int a=0;a<len;++a)choices=choices*(width-a)/(a+1);
    total=min(16385,total*choices);
    for(int z=i;z<j;++z)high[z]=bnd1[z]-(j-1-z);
    i=j;
  }
  Trial keep=measure(a,t);
  auto improve=[&]{
    const Trial cur=measure(a,t);++checked;
    if(!before(cur,keep))return false;
    keep=cur;copy_n(t,k+1,opt);return true;
  };
  if(total<=16384){
    int trials=0;bool quit=false;
    auto dfs=[&](auto&& visit,int i)->void{
      if(quit)return;
      if(!(trials++&63)&&cpu()>=stop){quit=true;return;}
      if(i==k){improve();return;}
      for(int x=max(bnd0[i],t[i-1]+1);x<=high[i];++x){t[i]=x;visit(visit,i+1);}
    };
    dfs(dfs,1);
    exacts+=!quit;
  }else{
    for(int pass=0;pass<3&&cpu()<stop;++pass){
      bool raised=false;
      for(int i=1;i<k&&cpu()<stop;++i){
        copy_n(opt,k+1,t);
        for(int x=max(bnd0[i],t[i-1]+1);x<=min(bnd1[i],t[i+1]-1);++x){
          t[i]=x;raised|=improve();
        }
      }
      if(!raised&&pass>0)break;
      for(int i=1;i+1<k&&cpu()<stop;++i){
        copy_n(opt,k+1,t);
        for(int x=max(bnd0[i],t[i-1]+1);x<=bnd1[i];++x){
          t[i]=x;
          for(int y=max(bnd0[i+1],x+1);y<=min(bnd1[i+1],t[i+2]-1);++y){
            t[i+1]=y;raised|=improve();
          }
        }
      }
      if(!raised)break;
    }
  }
  if(keep.arc||keep.win||keep.over||keep.value<=bestVal+1e-13)return false;
  Plan out;int j=0;
  for(int i=0;i<k;++i)for(int s=opt[seq[i]]+1;s<=opt[seq[i]+1];++s)out.a[++j]=a.a[s];
  const double old=bestVal;if(j==n)take(out);
  if(bestVal>old+1e-13){++won;return true;}
  return false;
}
#ifdef ALT_NEAR
Plan nx[6],ny[6];double priority[6]={-1e99,-1e99,-1e99,-1e99,-1e99,-1e99};
int offered=0,seenNear=0,winNear=0;
void kept(const Plan& a,const Plan& b,double phase,int depth){
  if(phase<.08||phase>.80||depth<2||depth>28||b.g<=0)return;
  const int i=min(5,int(7*phase));
  double rank=b.value();
  if(rank<bestVal-.012||rank<=priority[i]+1e-7||(b.c>B&&(b.c-B)*invB>.009))return;
  int s[N];for(int j=0;j<n;++j)s[b.a[j]]=b.a[j+1];s[b.a[n]]=0;
  if(!hint(a,s))return;
  rank-=.000025*abs(k-8);
  if(rank<=priority[i]+1e-7)return;
  nx[i]=a;ny[i]=b;priority[i]=rank;++offered;
}
void use(double stop){
  for(int i=5;i>=0&&cpu()+.001<stop;--i){
    if(priority[i]<=-1e90)continue;
    const Plan& a=nx[i];const Plan& b=ny[i];priority[i]=-1e99;
    int s[N];for(int j=0;j<n;++j)s[b.a[j]]=b.a[j+1];s[b.a[n]]=0;
    if(!hint(a,s)||!setup(a,stop))continue;
    ++seenNear;winNear+=fit(a,stop);
  }
}
#endif
#ifdef ALT_OPEN
int graph[N][12],arcCount[N];
struct Walk {double rank;int h[9],d;};
struct Ticket {float value;Walk w;};
ll openWords=0,openGain=0,openFit=0;
double propose(const Plan& a,int i,int j){
  const int x=a.a[i],y=a.a[j<n?j+1:0],z=a.a[i<n?i+1:0];
  if(i==j||!adjacent(x,y))return -1e20;
#ifdef ALT_SHUFFLE
  uint32_t key=uint32_t(i+1)*0x9e3779b1U ^ uint32_t(j+7)*0x85ebca6bU;
  key^=key>>13;key*=0xc2b2ae35U;key^=key>>16;
  return ((key>>8)*(1./16777216.)-.54)*edgeScale;
#else
  return double(W[x][y]-W[x][z]);
#endif
}
void open(const Plan& a,double stop){
  const double t0=cpu(),preStop=min(stop,t0+.005);
  vector<pair<double,int>> starts;
  vector<Ticket> tickets;
  fill_n(arcCount,n+1,0);
  for(int i=0;i<=n;++i){
    if(!(i&7)&&cpu()>=preStop)break;
    pair<double,int> heat[12];for(auto& x:heat)x={-1e20,-1};
    for(int j=0;j<=n;++j){
      double g=propose(a,i,j);
      if(g<heat[11].first)continue;
      int k=11;
      for(;k>0&&g>heat[k-1].first;--k)heat[k]=heat[k-1];
      heat[k]={g,j};
    }
    arcCount[i]=0;
    for(auto v:heat)if(v.first>-.88*edgeScale&&v.second>=0)
      graph[i][arcCount[i]++]=v.second;
    if(arcCount[i]>=2)starts.emplace_back(heat[0].first+.41*heat[1].first,i);
  }
  if(cpu()>=stop)return;
  sort(starts.begin(),starts.end(),greater<pair<double,int>>());
  int trials=0;
  for(auto start:starts){
    if(trials++>=36||cpu()+.008>=stop)break;
    Walk bin[16],next[16*12];bin[0]={0.,{},1};bin[0].h[0]=start.second;
    int sz=1;
    for(int d=1;d<=7&&sz;++d){
      int t=0;
      for(int j=0;j<sz;++j){
        const auto& w=bin[j];const int x=w.h[d-1];
        for(int k=0;k<arcCount[x];++k){
          const int y=graph[x][k];
          if(find(w.h,w.h+d,y)!=w.h+d)continue;
          Walk now=w;now.d=d+1;now.h[d]=y;now.rank+=propose(a,x,y);
          next[t++]=now;
          if(d>=2){
            const double u=propose(a,y,w.h[0]),score=(now.rank+u)/sqrt(d+1.);
            if(u>-.94*edgeScale&&score>-.25*edgeScale)tickets.push_back({float(score),now});
          }
        }
      }
      const auto better=[](const Walk& x,const Walk& y){return x.rank>y.rank;};
      if(t>8){nth_element(next,next+8,next+t,better);t=8;}
      copy_n(next,t,bin);sz=t;
    }
  }
  sort(tickets.begin(),tickets.end(),[](const Ticket& x,const Ticket& y){return x.value>y.value;});
  int an[N],s[N],used[N]={},costCap=0;bool prepped=false;
  for(int i=0;i<=n;++i)an[a.a[i]]=i<n?a.a[i+1]:0;
  for(auto& candidate:tickets){
    if(costCap>=54||cpu()>=stop)break;
    const auto& w=candidate.w;
    if(used[w.h[0]]>=5)continue;
    ++used[w.h[0]];++costCap;++openWords;copy_n(an,n+1,s);
    for(int i=0;i<w.d;++i)s[a.a[w.h[i]]]=an[a.a[w.h[(i+1)%w.d]]];
    const double old=bestVal;evaluate(s,stop);
    if(hint(a,s)&&cpu()+.0008<stop){
      if(!prepped)prepped=setup(a,stop);
      if(prepped){++openFit;fit(a,min(stop,cpu()+.002));}
    }
    openGain+=bestVal>old+1e-13;
  }
}
#endif
}
#endif
void combine(const Plan& a,const Plan& b,double stop){
  int an[N],bn[N],ap[N],f[N],sz[N]={},q[N],sc[N]={};
  bool seen[N]={};vector<int> proper;
  for(int i=0;i<=n;++i){
    an[a.a[i]]=i<n?a.a[i+1]:0;bn[b.a[i]]=i<n?b.a[i+1]:0;ap[an[a.a[i]]]=a.a[i];
  }
  int changed=0;
  const double rho=.000002*max(1,best.g);const auto val=[&](int x,int y){auto g=E[x][y];return g.g-rho*g.e;};
  for(int x=0;x<=n;++x)f[x]=ap[bn[x]],changed+=f[x]!=x;
  if(changed<4)return;
  vector<Word> hints;int s[N];
  // A partial alternating cycle is completed by one new closing assignment.
  for(int x=0;x<=n;++x)if(f[x]!=x&&!seen[x]){
    int y=x,h=0;
    do{seen[y]=true;q[h++]=y;y=f[y];}while(y!=x);
    if(h>1)proper.push_back(x),sz[x]=h;
    if(h<4)continue;
    for(int j=0;j<h;++j){
      if(!(j&7)&&cpu()>=stop)break;
      const int w=q[j];int p=w;
      double gain=0.,local=-1e99;Word bestWord{};
      for(int d=2;d<=min(maxWord,h-1);++d){
        gain+=val(p,bn[p])-val(p,an[p]);p=f[p];
        if(d<=2||!adjacent(p,an[w]))continue;
        double price=gain+val(p,an[w])-val(p,an[p]);
        if(price>local){local=price;bestWord={price,w,d,j};}
      }
      if(bestWord.len)hints.push_back(bestWord);
    }
  }
  if(proper.size()>1){
    sort(proper.begin(),proper.end(),[&](int x,int y){return sz[x]<sz[y];});
    for(int x:proper)if(cpu()<stop){
      copy_n(an,n+1,s);int p=x;
      do{s[p]=bn[p];p=f[p];}while(p!=x);
      evaluate(s,stop);
    }
  }
  sort(hints.begin(),hints.end(),higher);
  int cap=0;
#ifdef ALT_GUIDE
  bool prepped=false;int tested=0;
#endif
  for(const auto& w:hints){
    if(cap>=52||cpu()>=stop)break;
    if(sc[w.x])continue;sc[w.x]=1;if(w.phase%5==0)sc[f[w.x]]=1;
    copy_n(an,n+1,s);int x=w.x;
    for(int j=1;j<w.len;++j){s[x]=bn[x];x=f[x];}
    s[x]=an[w.x];++words;++cap;evaluate(s,stop);
#ifdef ALT_GUIDE
    if(tested<9&&cpu()+.0008<stop&&Guide::hint(a,s)){
      if(!prepped){prepped=Guide::setup(a,stop);if(!prepped)break;}
      ++tested;Guide::fit(a,min(stop,cpu()+.003));
    }
#endif
  }
}
bool run(double stop){
  const double mark=bestVal,t0=cpu();++rounds;
  if(n<8||!saved)return false;
  Plan base=best;
#ifdef ALT_OPEN
  Guide::open(base,min(stop,t0+.030));base=best;
#endif
#ifdef ALT_NEAR
  Guide::use(min(stop,t0+.018));base=best;
#endif
#ifdef ALT_OVERS
  donor(min(stop,t0+.011));
  const double os=min(stop,t0+.022);
  for(int i=0;i<3&&cpu()<os;++i){
    if(overrank[i]<=-1e90)continue;
    ++triedOver;
    combine(base,over[i],os);
    if(cpu()<os&&cheap.c<base.c&&cheap.c<=B)combine(over[i],cheap,os);
  }
#endif
  for(int k=saved-1;k>=0&&cpu()<stop;--k){
    const double left=stop-cpu();
    const double sub=cpu()+left/min(k+1,3);
    combine(base,archive[k],sub);
    if(k==2&&cpu()+.003<stop)combine(archive[k],base,min(stop,cpu()+.009));
  }
  spent+=cpu()-t0;
  return bestVal>mark+1e-13;
}
void report(){
  fprintf(stderr,"ALT used %.7f round %d archives %d words %lld 1c %lld 2c %lld multi %lld fullcheck %lld legal2 %lld gains %lld\n",spent,rounds,saved,words,one,two,other,checks,legal2,strict);
#ifdef ALT_LOOP3
  fprintf(stderr,"ALT_THIRD %lld\n",joined3);
#endif
#ifdef ALT_OVERS
  fprintf(stderr,"ALT_OVER %d attempts %d\n",storedOver,triedOver);
#endif
#ifdef ALT_GUIDE
  fprintf(stderr,"ALT_GUIDE %lld tested %lld exact %lld gains %lld\n",Guide::cases,Guide::checked,Guide::exacts,Guide::won);
#endif
#ifdef ALT_NEAR
  fprintf(stderr,"ALT_NEAR %d used %d wins %d\n",Guide::offered,Guide::seenNear,Guide::winNear);
#endif
#ifdef ALT_OPEN
  fprintf(stderr,"ALT_OPEN %lld fit %lld gains %lld\n",Guide::openWords,Guide::openFit,Guide::openGain);
#endif
}
}
