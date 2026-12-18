namespace TeeterRoot {
using Bits=bitset<N>;
constexpr int K=14;
struct Price{int n0=0;ll basis=0,incident[N]={};Bits edge[N];int out[N][K],in[N][K],ol[N]={},il[N]={};};
int prepared,constructed,failedGate,failedBudget,timeout,rightSteps,leftSteps,lucky,started;double spent,constructCPU,peak;
ll charge(int x,int y){
 const ll a=ll(V[x].o)*V[y].p,b=ll(V[y].o)*V[x].p;
 if(desc[x][y]||V[x].r<=V[y].l)return a;
 if(anc[x][y]||V[y].r<=V[x].l)return b;
 return min(a,b);
}
double weight(int x,int y,double r){
 auto a=E[x][y];return a.g-r*a.e;
}
bool make(Price&f,double end){
 f.n0=n;f.basis=Cbase;
 vector<pair<double,int>> q;
 const double R0=max(1,Q+(n-1)*64000)*.000002;
 for(int x=1;x<=n;++x){
    if(!(x&3)&&cpu()>=end)return false;
    for(int y:V[x].suc)f.edge[x].set(y);
    for(int y=x+1;y<=n;++y){ll z=charge(x,y);f.incident[x]+=z;f.incident[y]+=z;f.basis+=z;}
    for(int flip=0;flip<2;++flip){
      q.clear();
      for(int y=1;y<=n;++y)if(x!=y){
         const int a=flip?y:x,b=flip?x:y;
         if(anc[a][b]||(desc[a]&anc[b]).any())continue;
         if(max(V[a].l,V[b].l-1)>min(V[a].r,V[b].r-1))continue;
         q.emplace_back(-weight(a,b,R0),y);
      }
      const int h=min<int>(K,q.size());if(h<int(q.size()))nth_element(q.begin(),q.begin()+h,q.end());sort(q.begin(),q.begin()+h);
      auto* row=flip?f.in[x]:f.out[x];for(int j=0;j<h;++j)row[j]=q[j].second;
      if(flip)f.il[x]=h;else f.ol[x]=h;
    }
 }
 ++prepared;return cpu()<end;
}
bool sample(Plan& out,const Price&f,int style,double end){
 const double start=cpu();if(f.n0!=n||cpu()>=end||f.basis>B)return false;++started;
 int left=1,right=n,Lp=0,Rp=0,p=0,o=0;ll realized=Cbase,low=f.basis;
 Bits remain;int indeg[N],outdeg[N];ll due[N]={};copy(f.incident,f.incident+n+1,due);int ro=0,lo=0;
 for(int x=1;x<=n;++x){remain.set(x);p+=V[x].p;o+=V[x].o;indeg[x]=V[x].pre.size();outdeg[x]=V[x].suc.size();}
 const double q=max(1,Q+(n-1)*65000),risk=q*.000002,G=q*invB;
 const double jitter=style==0?0.:style==1?1050.:style==2?3200.:5200.;
 Plan a;
 while(left<=right){
    if(!((right-left)&7)&&cpu()>=end){++timeout;return false;}
    const int rem=right-left+1;int releases[N]={},deadlines[N]={};
    for(size_t t=remain._Find_first();t<=size_t(n);t=remain._Find_next(t)){
       const int x=int(t);int r=min(right,V[x].r),l=max(left,V[x].l);if(l>r){++failedGate;return false;}
       ++releases[l];++deadlines[r];
    }
    int high=right,lows=left,k=0;
    for(int j=left;j<=right;++j){
       k+=deadlines[j];if(k==j-left+1){high=j;break;}if(k>j-left+1){++failedGate;return false;}
    }
    k=0;for(int j=right;j>=left;--j){
       k+=releases[j];if(k==right-j+1){lows=j;break;}if(k>right-j+1){++failedGate;return false;}
    }
    int chosen=0,takeLeft=1;ll cost=0;double best=-1.e90;
    int freeL=0,freeR=0;
    const double slack=B>0?double(B-low)/B:0.;
    const double amp=style==0?1.5:style==1?1.0:style==2?.70:.48;
    const double fee=G*amp*clamp(.022/(slack+.002),.63,10.8);
    auto assess=[&](int x,int side,ll real){
       const ll extra=real-due[x];if(low+extra>B)return;
       const auto&v=V[x];double value=side?weight(Lp,x,risk):weight(x,Rp,risk);
       if(rem>1){double fwd=-1e10;
          const int near=side?left+1:right-1;int K0=side?f.ol[x]:f.il[x];const int* T=side?f.out[x]:f.in[x];
          for(int j=0;j<K0;++j){
              const int y=T[j];if(!remain[y]||V[y].l>near||V[y].r<near)continue;
              int d=side?indeg[y]-f.edge[x][y]:outdeg[y]-f.edge[y][x];
              double merit=(side?weight(x,y,risk):weight(y,x,risk))-max(0,d)*14000.;
              fwd=max(fwd,merit);
          }
          if(fwd>-1e9)value+=(style==2?.51:.31)*fwd;
       }else value+=side?weight(x,Rp,risk):weight(Lp,x,risk);
       double urgent=side?V[x].r-left:right-V[x].l;
       value-=95.*min(28.,urgent);
       value-=fee*extra;
       if(style==0&&!side)return;
       if(style==2){
          if(side==(lo<=ro))value+=2600.;
          value+=1140.*(side?(high-left<=3):(right-lows<=3));
       }
       if(style==3)value+=1450.*(side?(right-high)/double(rem):(lows-left)/double(rem));
       if(jitter)value+=jitter*(2.*uni()-1.);
       if(value>best)best=value,chosen=x,takeLeft=side,cost=real;
    };
    for(size_t t=remain._Find_first();t<=size_t(n);t=remain._Find_next(t)){
       const int x=int(t);const auto&v=V[x];
       if(!indeg[x]&&v.l<=left&&left<=v.r&&min(v.r,right)<=high){++freeL;assess(x,1,ll(v.o)*(p-v.p));}
       if(style&&!outdeg[x]&&v.l<=right&&right<=v.r&&max(v.l,left)>=lows){++freeR;assess(x,0,ll(v.p)*(o-v.o));}
    }
    if(!chosen){if(!freeL&&!freeR)++failedGate;else ++failedBudget;return false;}
    if(takeLeft){a.a[left++]=chosen;Lp=chosen;++lo;}else{a.a[right--]=chosen;Rp=chosen;++ro;}
    low+=cost-due[chosen];realized+=cost;p-=V[chosen].p;o-=V[chosen].o;
    remain.reset(chosen);for(int y:V[chosen].suc)--indeg[y];for(int y:V[chosen].pre)--outdeg[y];
    for(size_t z=remain._Find_first();z<=size_t(n);z=remain._Find_next(z))due[z]-=charge(int(z),chosen);
 }
 a.assess();if(a.c!=realized||low!=realized||a.c>B)return false;
 Bits chosen;for(int i=1;i<=n;++i){const int x=a.a[i];if(x<1||x>n||chosen[x]||V[x].l>i||V[x].r<i||(anc[x]&~chosen).any())return false;chosen.set(x);}
 ++constructed;out=a;leftSteps+=lo;rightSteps+=ro;constructCPU+=cpu()-start;return true;
}
bool run(Plan&out,int tries,int style,double end){
 const double start=cpu();if(end-start<.007||n<7)return false;
 Price f{};if(!make(f,min(end-.003,start+.034)))return false;
 Plan best;bool found=false;
 for(int i=0;i<tries&&cpu()+.003<end;++i){
    Plan q;const int k=style==0?0:1+(style+i-1)%3;
    if(sample(q,f,k,min(end,cpu()+.036))&&(!found||q.value()>best.value()+1.e-13))best=q,found=true;
 }
 spent+=cpu()-start;if(!found)return false;
 out=best;peak=max(peak,best.value());return true;
}
}
