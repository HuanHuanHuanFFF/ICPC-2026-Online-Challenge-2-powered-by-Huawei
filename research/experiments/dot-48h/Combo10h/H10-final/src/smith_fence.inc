namespace SmithFence {
using Bits=bitset<N>;
int checked,forced,tightened,edfValid,scored,exactSeen,cycleBad,dropped,seeded;
ll allowance,minCost,forcedCharge;
double gain,spent;
struct Law{
 vector<int> smith,Q;
 Bits pre0[N],next[N];
 int l[N],r[N],deg[N];
 ll minFee=0,need=0,slack=0;
 bool may=false,same=false;
 void arc(int x,int y){
    if(!pre0[y][x]){pre0[y].set(x);next[x].set(y);}
 }
 bool init(double deadline){
    if(n<2)return false;++checked;
    int bigO=0,bigP=0;
    smith.resize(n);iota(smith.begin(),smith.end(),1);
    for(int x:smith)bigO=max(bigO,V[x].o),bigP=max(bigP,V[x].p);
    sort(smith.begin(),smith.end(),[](int a,int b){
       ll x=ll(V[a].o)*V[b].p,y=ll(V[b].o)*V[a].p;
       return x==y?a<b:x<y;
    });
    Plan base;for(int i=1;i<=n;++i)base.a[i]=smith[i-1];base.assess();
    minFee=base.c;minCost=minFee;if(minFee>B)return false;
    if(B-minFee>ll(n)*(n-1)/2*bigO*bigP)return false;
    for(int i=0;i<n;++i){
       if(!(i&31)&&cpu()>=deadline)return false;
       int x=smith[i];
       for(int j=i+1;j<n;++j){
          int y=smith[j];
          if(anc[x][y]||V[y].r<V[x].l)need+=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
       }
    }
    forcedCharge=need;slack=B-minFee-need;allowance=slack;if(slack<0)return false; 
    same=slack==0;exactSeen+=same;
    if(!same&&slack>=ll(bigO)*bigP)return false;
    for(int x=1;x<=n;++x){
       l[x]=V[x].l;r[x]=V[x].r;for(int y:V[x].pre)arc(y,x);
    }
    for(int i=0;i<n;++i){
       if(!(i&31)&&cpu()>=deadline)return false;
       int x=smith[i];
       for(int j=i+1;j<n;++j){
          int y=smith[j];ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
          if(!anc[x][y]&&V[y].r>=V[x].l&&d>slack){forced+=!pre0[y][x];arc(x,y);}
       }
    }
    if(!same&&forced<n/7)return false;
    for(int i=1;i<=n;++i)if(!(deg[i]=pre0[i].count()))Q.push_back(i);
    for(size_t i=0;i<Q.size();++i){
       int x=Q[i];
       for(size_t y=next[x]._Find_first();y<=size_t(n);y=next[x]._Find_next(y)){
          l[y]=max(l[y],l[x]+1);if(!--deg[y])Q.push_back(y);
       }
    }
    if(int(Q.size())!=n){++cycleBad;return false;}
    for(int i=n-1;i>=0;--i){
       int x=Q[i];
       for(size_t y=next[x]._Find_first();y<=size_t(n);y=next[x]._Find_next(y))r[x]=min(r[x],r[y]-1);
       if(l[x]>r[x]){++cycleBad;return false;}
    }
    may=true;return true;
 }
 bool edf(Plan&out,int policy,double deadline)const{
    if(!may||cpu()>=deadline)return false;
    Bits ready[N];int q[N];iota(q+1,q+n+1,1);
    sort(q+1,q+n+1,[&](int x,int y){return l[x]<l[y];});
    Bits in;Plan a;
    int idx=1;
    const double price=double(max(Qual(),1));
    for(int t=1;t<=n;++t){
       if(!(t&31)&&cpu()>=deadline)return false;
       while(idx<=n&&l[q[idx]]<=t){
          int x=q[idx++];in.set(x);ready[r[x]].set(x);
       }
       if(!in.any())return false;
       int when=t;while(when<=n&&!ready[when].any())++when;
       if(when>n)return false;
       // If any ready item was already beyond its deadline the matching is impossible.
       if(t>1&&ready[t-1].any())return false;
       int x=0,prev=a.a[t-1];double best=-1e90;
       for(size_t s=ready[when]._Find_first();s<=size_t(n);s=ready[when]._Find_next(s)){
          const int z=int(s);
          double f=0;
          if(!policy)f=-double(V[z].o)/V[z].p;
          else if(policy==1)f=E[prev][z].g-.000002*price*E[prev][z].e;
          else if(policy==2){
             double g=0;
             for(size_t u=ready[when]._Find_first();u<=size_t(n);u=ready[when]._Find_next(u))if(u!=s)
                g=max(g,double(E[z][u].g)-.000002*price*E[z][u].e);
             f=E[prev][z].g-.000002*price*E[prev][z].e+.48*g;
          }else{
             double g=E[prev][z].g-.000002*price*E[prev][z].e;
             f=g-.09*V[z].o+double((uint32_t(z*16807+t*46271)^(uint32_t(z*t*577)))&63);
          }
          if(f>best){best=f;x=z;}
       }
       if(!x)return false;
       a.a[t]=x;in.reset(x);ready[when].reset(x);
    }
    a.assess();
    if(same&&a.c!=minFee+need)return false;
    Bits seen;for(int i=1;i<=n;++i){
       int x=a.a[i];if((pre0[x]&~seen).any())return false;seen.set(x);
    }
    out=a;return true;
 }
 int Qual() const{return ::Q+n*85000;}
};
bool run(double end,bool apply,bool windows){
 const double t=cpu();Law s;
 if(!s.init(end))return false;
 if(windows&&apply){
    fill(dl,dl+N,0);
    for(int x=1;x<=n;++x){
       tightened+=(s.l[x]>V[x].l||s.r[x]<V[x].r);
       V[x].l=s.l[x];V[x].r=s.r[x];++dl[V[x].r];
    }
 }
 Plan q,v;bool ok=false;double best=-1.e90,base=0;
 for(int mode=0;mode<4&&cpu()+.00065<end;++mode)if(s.edf(q,mode,end)){
    ++edfValid;
    if(q.c>B){++dropped;continue;}
    ++scored;if(!mode)base=q.value();
    if(!ok||q.value()>best){ok=true;best=q.value();v=q;}
 }
 if(ok&&apply){cur=v;retain();++seeded;if(base)gain=max(gain,best-base);}
 spent+=cpu()-t;return ok;
}
}
