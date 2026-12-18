namespace Causeway {
using Set=bitset<N>;
constexpr ll INF=1LL<<56;
struct Shape{
 Set req,forbid;vector<int> job;
 int left,x,y,id[N],q;
 vector<ll> unary,realUn;
 vector<vector<ll>> cap,realCap;
 ll constant=0,realConstant=0,scale=1;
};
int prepared,attempted,flows,unions,candidate,feasibleEnds,adopted,branchDiversity,chosenCut,alternateCut;
double paid,topMoved;
Plan bridge;
bool classify(Shape& s,const Plan&a,int k,int x,int y,int width,double end){
 if(k<1||k+2>=n||x==y||anc[x][y]||(desc[x]&anc[y]).any())return false;
 if(V[x].l>k+1||V[x].r<k+1||V[y].l>k+2||V[y].r<k+2)return false;
 Set ban;ban.set(x);ban.set(y);s.left=k;s.x=x;s.y=y;
 s.req=(anc[x]|anc[y])&~ban;s.forbid=(desc[x]|desc[y])&~ban;
 for(int i=1;i<=n;++i)if(!ban[i]){
   if(V[i].r<=k+2)s.req|=anc[i],s.req.set(i);
   if(V[i].l>=k+1)s.forbid|=desc[i],s.forbid.set(i);
 }
 s.req &= ~ban;s.forbid &= ~ban;
 auto coherent=[&](){return (s.req&s.forbid).none()&&int(s.req.count())<=k&&int(s.forbid.count())<=n-k-2;};
 if(!coherent())return false;
 vector<pair<int,int>> far;
 for(int i=1;i<=n;++i){
  int z=a.a[i];if(!s.req[z]&&!s.forbid[z]&&!ban[z]){
    const int proximity=max(E[z][x].g,E[y][z].g)/18000;
    far.emplace_back(abs(i-k)-proximity,z);
  }
 }
 sort(far.begin(),far.end(),greater<pair<int,int>>());
 int at[N]={};for(int i=1;i<=n;++i)at[a.a[i]]=i;
 for(auto [d,z]:far){
   if(n-2-int((s.req|s.forbid).count())<=width||cpu()>=end)break;
   if(s.req[z]||s.forbid[z])continue;
   if(at[z]<=k){const auto h=s.req|((anc[z]|Set{}.set(z))&~ban);if((h&s.forbid).none()&&int(h.count())<=k)s.req=h;}
   else{const auto h=s.forbid|((desc[z]|Set{}.set(z))&~ban);if((h&s.req).none()&&int(h.count())<=n-k-2)s.forbid=h;}
 }
 std::fill(s.id,s.id+N,-1);
 for(int i=1;i<=n;++i)if(!ban[i]&&!s.req[i]&&!s.forbid[i]){s.id[i]=s.job.size();s.job.push_back(i);}
 s.q=k-int(s.req.count());
 return coherent()&&s.job.size()<=size_t(width+7)&&s.q>=0&&s.q<=int(s.job.size())&&cpu()<end;
}
void penalty(Shape&s,int a,int b,ll d){
 if(!d||a==b)return; // adds d if a is left and b is right
 int i=s.id[a],j=s.id[b];
 if(i>=0&&j>=0)s.cap[i][j]+=d;
 else if(i>=0&&s.forbid[b])s.unary[i]+=d;
 else if(s.req[a]&&j>=0)s.constant+=d,s.unary[j]-=d;
 else if(s.req[a]&&s.forbid[b])s.constant+=d;
}
bool price(Shape&s,const Plan&r,int mode,double end){
 const int m=s.job.size(),x=s.x,y=s.y;
 auto cost=[&](int a,int b){return ll(V[a].o)*V[b].p;};
 s.constant=Cbase+cost(x,y);s.unary.assign(m,0);s.cap.assign(m,vector<ll>(m));
 for(int a=1;a<=n;++a)if(a!=x&&a!=y){
   if((a&7)==0&&cpu()>=end)return false;
   ll right=cost(x,a)+cost(y,a),left=cost(a,x)+cost(a,y);
   s.constant+=s.req[a]?left:right;
   if(s.id[a]>=0)s.unary[s.id[a]]+=left-right;
   for(int b=a+1;b<=n;++b)if(b!=x&&b!=y){
     ll l=cost(a,b),h=cost(b,a);
     if(anc[b][a]||V[a].r<V[b].l)s.constant+=l;
     else if(anc[a][b]||V[b].r<V[a].l)s.constant+=h;
     else{ s.constant+=min(l,h);if(l<h)penalty(s,b,a,h-l);else penalty(s,a,b,l-h);}
   }
 }
 s.realConstant=s.constant;s.realUn=s.unary;s.realCap=s.cap;
 if(mode&1){
   const double per=B/double(max(1,r.g));
   for(int a=1;a<=n;++a)if(a!=x&&a!=y&&s.id[a]>=0){
     int high=-1,alt=-1,best=-1,second=-1;
     for(int b=1;b<=n;++b)if(b!=x&&b!=y&&a!=b&&!anc[a][b]&&V[a].l+1<=V[b].r){
        auto e=E[a][b];int q=e.g-int(.000002*r.g*e.e);
        if(q>best)second=best,alt=high,best=q,high=b;
        else if(q>second)second=q,alt=b;
     }
     if(high>=0){
        ll d=ll(min(B*.003,per*max(0,best-max(0,second))*(mode&2?1.14:.44)));
        penalty(s,a,high,d);penalty(s,high,a,d);
     }
   }
 }
 s.scale=1;
 for(int i=0;i<m;++i){ll v=abs(s.unary[i]);for(int j=0;j<m;++j)v+=s.cap[i][j]+s.cap[j][i];s.scale=max(s.scale,v+1);}
 return cpu()<end;
}
ll value(const Shape&s,const Set&a,bool real){
 const auto&u=real?s.realUn:s.unary;const auto&v=real?s.realCap:s.cap;
 ll ret=real?s.realConstant:s.constant;
 for(int i=0;i<(int)s.job.size();++i)if(a[s.job[i]]){
    ret+=u[i];for(int j=0;j<(int)s.job.size();++j)if(!a[s.job[j]])ret+=v[i][j];
 }
 return ret;
}
struct Cut {Set set;ll val=0;int count=-1;};
Cut solve(const Shape&s,ll lam,double end){
 Cut result;result.set=s.req;
 const int m=s.job.size();BlockCut::D d;d.sz=m+2;d.source=m;d.sink=m+1;d.end=end;
 ll k=s.constant-lam*s.q;
 for(int i=0;i<m;++i){
   ll t=s.unary[i]+lam;
   if(t>=0)d.add(i,m+1,t);else d.add(m,i,-t),k+=t;
   for(int j=0;j<m;++j)if(i!=j){
     if(anc[s.job[i]][s.job[j]])d.add(i,j,INF);
     else if(s.cap[i][j])d.add(i,j,s.cap[i][j]);
   }
 }
 const ll f=d.flow();++flows;
 if(f<0||f>=INF)return result;
 result.count=0;result.val=k+f;
 for(int i=0;i<m;++i)if(d.lev[i]>=0)result.set.set(s.job[i]),++result.count;
 return result;
}
bool fill(const Shape&s,Set a,Set b,bool up,Set& out,double end){
 if((a&~b).any())return false;
 Set between=a^b,current=up?a:b;
 int have=current.count(),goal=s.left;
 for(;have!=goal;have+=up?1:-1){
   if(cpu()>=end)return false;
   ll best=INF;int actor=-1;
   for(int x:s.job)if(between[x]){
      if(up){if((anc[x]&~current).any())continue;}
      else if((desc[x]&current).any())continue;
      current.flip(x);
      const ll z=value(s,current,false);
      current.flip(x);
      if(z<best)best=z,actor=x;
   }
   if(actor<0)return false;
   current.flip(actor);between.reset(actor);
 }
 out=current;return true;
}
vector<Set> shortlist(const Shape&s,int turn,double end){
 vector<Set> out;Cut lo,hi;lo.set=s.req;hi.set=s.req;for(int i:s.job)hi.set.set(i);
 lo.count=0;hi.count=s.job.size();
 if(!s.q||s.q==hi.count){out.push_back(s.q?hi.set:lo.set);return out;}
 ll l=-s.scale,h=s.scale,p=0;
 for(int i=0;i<turn&&l<=h&&cpu()<end;++i){
    const auto v=solve(s,p,end);if(v.count<0)break;
    if(v.count==s.q){out.push_back(v.set);return out;}
    if(v.count<s.q){h=p-1;lo=v;}else{l=p+1;hi=v;}
    p=l+(h-l)/2;
 }
 Set a,b;
 if(fill(s,lo.set,hi.set,true,a,end))out.push_back(a),++unions;
 if(fill(s,lo.set,hi.set,false,b,end)&&(out.empty()||b!=out[0]))out.push_back(b),++unions;
 return out;
}
bool materialize(Plan&out,const Plan&root,const Shape&s,Set left,int method,double end){
 Set remain,placed;int source[N]={},dead[N]={};
 for(int i=1;i<=n;++i){remain.set(i);source[root.a[i]]=i;}
 auto go=[&](int l,int r,Set side){
   std::fill(dead,dead+N,0);
   for(int x=1;x<=n;++x)if(side[x])++dead[min(r,V[x].r)];
   for(int t=l;t<=r;++t){
     if(!(t&7)&&cpu()>=end)return false;
     int demand=0,bound=r;
     for(int z=t;z<=r;++z){demand+=dead[z];if(demand==z-t+1){bound=z;break;}if(demand>z-t+1)return false;}
     const int prev=out.a[t-1];int actor=0;double high=-1e55;
     for(int x=1;x<=n;++x)if(side[x]&&V[x].l<=t&&V[x].r>=t&&min(r,V[x].r)<=bound&&(anc[x]&~placed).none()){
        const auto e=E[prev][x];const double fee=double(V[x].o)/(V[x].p+1.e-14);
        double q;
        if(method==0)q=-1.e4*fee-.021*source[x]+.00013*(e.g-.000002*root.g*e.e);
        else if(method==1)q=e.g-.000002*root.g*e.e-9.7*abs(source[x]-t)-.0038*fee;
        else if(method==2)q=-1400.*abs(source[x]-t)+.31*(e.g-.000002*root.g*e.e)-.095*fee;
        else q=-V[x].r*10000.-source[x];
        if(t==r&&r==s.left&&method==1){const auto next=E[x][s.x];q+=next.g-.000002*root.g*next.e;}
        if(q>high)high=q,actor=x;
     }
     if(!actor)return false;
     --dead[min(r,V[actor].r)];remain.reset(actor);side.reset(actor);placed.set(actor);out.a[t]=actor;
   }
   return true;
 };
 if(!go(1,s.left,left))return false;
 int k=s.left;
 for(int x:{s.x,s.y}){
   if(!remain[x]||V[x].l>++k||V[x].r<k||(anc[x]&~placed).any())return false;
   placed.set(x);remain.reset(x);out.a[k]=x;
 }
 if(!go(k+1,n,remain))return false;
 out.assess();return remain.none();
}
bool run(Plan&out,const Plan& base,int starts,int support,int strength,double end){
 const double now=cpu();if(n<29||now+.028>=end)return false;
 int pos[N]={};for(int i=1;i<=n;++i)pos[base.a[i]]=i;
 vector<tuple<double,int,int,int>> rank;
 const double g=max(1,base.g);
 for(int x=1;x<=n;++x){
  if((x&7)==0&&cpu()>now+.016)break;
  for(int y=1;y<=n;++y)if(x!=y&&y!=base.a[pos[x]+1]&&!anc[x][y]&&!(desc[x]&anc[y]).any()){
    int p=max({2,V[x].l,V[y].l-1}),q=min({n-2,V[x].r,V[y].r-1});
    if(p>q||abs(pos[x]+1-pos[y])<max(3,n/55))continue;
    int t=clamp((pos[x]+pos[y]-1)/2,p,q);if(t<n/9||t>n-n/9)continue;
    auto e=E[x][y];const auto a=E[x][base.a[pos[x]+1]],b=E[base.a[pos[y]-1]][y];
    double z=e.g-.000002*g*e.e-.25*(a.g+b.g-.000002*g*(a.e+b.e));
    if(z<12000)continue;
    z+=min(25,abs(pos[x]+1-pos[y]))*630.-90.*(abs(t-pos[x])+abs(t+1-pos[y]));
    rank.emplace_back(-z,t-1,x,y);
  }
 }
 const int cap=min(75,int(rank.size()));if(int(rank.size())>cap)nth_element(rank.begin(),rank.begin()+cap,rank.end());rank.resize(cap);sort(rank.begin(),rank.end());
#ifndef CAUSEWAY_MIDPOINT
 if(rank.size()&&cpu()+.012<end){
   int succ[N]={},pred[N]={};double a0[N]={},a1[N]={},b0[N]={},b1[N]={};
   for(int x=1;x<=n;++x){
     if((x&15)==0&&cpu()>now+.034)break;
     for(int y=1;y<=n;++y)if(x!=y&&!anc[x][y]&&V[x].l+1<=V[y].r&&V[x].r+1>=V[y].l){
       auto e=E[x][y];double h=e.g-.000002*g*e.e;
       if(h>a0[x])a1[x]=a0[x],a0[x]=h,succ[x]=y;else a1[x]=max(a1[x],h);
       if(h>b0[y])b1[y]=b0[y],b0[y]=h,pred[y]=x;else b1[y]=max(b1[y],h);
     }
   }
   auto sure=[&](int a,int b){return succ[a]==b&&pred[b]==a&&a0[a]-a1[a]>900.&&b0[b]-b1[b]>900.;};
   const int old=rank.size();
   for(int i=0;i<old&&cpu()+.013<end;++i){
      auto [z,k,x,y]=rank[i];
      if(!sure(x,y))continue;
      int lo=max({2,V[x].l,V[y].l-1}),hi=min({n-2,V[x].r,V[y].r-1});
      vector<int> wish{pos[x],pos[y]-1};Set seen;seen.set(x);seen.set(y);
      auto attach=[&](int x,int delta){
        int l=max(lo,V[x].l-delta),h=min(hi,V[x].r-delta);if(l>h||seen[x])return false;
        lo=l;hi=h;seen.set(x);wish.push_back(pos[x]-delta);return true;
      };
      for(int x0=x,j=-1;pred[x0]&&j>=-90;--j){int a=pred[x0];if(!sure(a,x0)||!attach(a,j))break;x0=a;}
      for(int y0=y,j=2;succ[y0]&&j<=90;++j){int a=succ[y0];if(!sure(y0,a)||!attach(a,j))break;y0=a;}
      if(wish.size()<4)continue;
      auto mid=wish.begin()+wish.size()/2;nth_element(wish.begin(),mid,wish.end());
      int t=clamp(*mid,lo,hi);if(t!=k+1)rank.emplace_back(z-660.*min(size_t(35),wish.size())-int(lo==hi)*4000.,t-1,x,y);
   }
   sort(rank.begin(),rank.end());
 }
#endif
 int same[N]={},seenX[N]={},seenY[N]={};double best=base.value();
 for(auto [z,k,x,y]:rank){
    if(cpu()+.006>=end||attempted>=starts)break;
    if(same[k]>=1||seenX[x]>=2||seenY[y]>=2)continue;
    for(int i=max(1,k-n/44);i<=min(n,k+n/44);++i)++same[i];
    ++seenX[x];++seenY[y];++attempted;
    Shape s;const double clock=min(end-.003,cpu()+.027);
    if(!classify(s,base,k,x,y,support,clock)||!price(s,base,strength,clock))continue;
    ++prepared;
    for(const auto& left:shortlist(s,7,clock)){
       ++candidate;if(value(s,left,true)>B)continue;
       Set original;for(int p=1;p<=k;++p)original.set(base.a[p]);
       branchDiversity=max(branchDiversity,int((original^left).count()/2));
       for(int i=0;i<4&&cpu()<end;++i){
          Plan v;if(!materialize(v,base,s,left,i,end)||v.c>B)continue;
          ++feasibleEnds;
          if(v.value()>best){best=v.value();out=v;++adopted;chosenCut=k;}
          if(i!=0&&double((original^left).count())>3&&v.value()>topMoved){topMoved=v.value();bridge=v;alternateCut=k;}
       }
    }
 }
 paid+=cpu()-now;return best>base.value()+1.e-13;
}
}
