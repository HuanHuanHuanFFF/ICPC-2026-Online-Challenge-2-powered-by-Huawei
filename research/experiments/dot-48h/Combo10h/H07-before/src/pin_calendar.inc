namespace PinCalendar {
using Set=bitset<N>;
struct Lock {int t,x;};
struct ArcPin {int t,x,y;double score;};
struct Calendar{int L[N]={},R[N]={};};
int cuts,windowsAlive,schedules,feeValid,proposed,act,groupWin,maxPins,protectedArcs;
double paid,alternateV=-1e80,avgGap;
Plan alternate;
bool windows(Calendar&d,const vector<Lock>& locks){
 for(int x=1;x<=n;++x)d.L[x]=V[x].l,d.R[x]=V[x].r;
 int who[N]={};
 for(auto [t,x]:locks){
   if(x<1||x>n||t<d.L[x]||t>d.R[x]||(who[t]&&who[t]!=x))return false;
   who[t]=x;d.L[x]=d.R[x]=t;
 }
 for(int i=0;i<n;++i){int x=top[i];if(d.L[x]>d.R[x])return false;for(int y:V[x].suc)d.L[y]=max(d.L[y],d.L[x]+1);}
 for(int i=n-1;i>=0;--i){int x=top[i];if(d.L[x]>d.R[x])return false;for(int y:V[x].pre)d.R[y]=min(d.R[y],d.R[x]-1);}
 return true;
}
bool materialize(Plan&out,const Calendar&d,const Plan&root,int method,double end){
 Set seen;int pos[N]={},due[N]={},only[N]={};for(int i=1;i<=n;++i){int x=root.a[i];pos[x]=i;++due[d.R[x]];}
 for(int x=1;x<=n;++x)if(d.L[x]==d.R[x]){const int t=d.L[x];if(only[t]&&only[t]!=x)return false;only[t]=x;}
 const double G=max(1,root.g),C=G*invB,R=G*.000002;
 ll mass=0;int qsum=0;for(int i=1;i<=n;++i)qsum+=V[i].p;
 for(int t=1;t<=n;++t){
   if(!(t&15)&&cpu()>=end)return false;
   int first=n,need=0;
   for(int j=t;j<=n;++j){need+=due[j];if(need>j-t+1)return false;if(need==j-t+1){first=j;break;}}
   int actor=0;double val=-1e80;
   if(only[t]){
     int x=only[t];if(d.R[x]>first||seen[x]||(anc[x]&~seen).any())return false;actor=x;
   }else{
     int next=only[t+1],u=out.a[t-1];
     for(int x=1;x<=n;++x)if(!seen[x]&&d.L[x]<=t&&d.R[x]>=t&&d.R[x]<=first&&(anc[x]&~seen).none()){
       const auto e=E[u][x]+E[x][next];
       const double c=ll(V[x].o)*(qsum-V[x].p)-ll(V[x].p)*mass;
       double s=e.g-R*e.e;
       if(method==0)s=-abs(t-pos[x])*2150+.135*s-.04*C*c;
       else if(method==1)s-=.17*C*c+abs(t-pos[x])*32.5;
       else if(method==2)s=.22*s-1.25*C*c-abs(t-pos[x])*46.5;
       else if(method==3)s=-d.R[x]*1000-pos[x];
       if(s>val)val=s,actor=x;
     }
   }
   if(!actor)return false;
   seen.set(actor);--due[d.R[actor]];out.a[t]=actor;
   mass+=V[actor].o;qsum-=V[actor].p;
 }
 out.assess();return true;
}
double distance(const Plan&a,const Plan&b){
 int succ[N]={};for(int t=1;t<n;++t)succ[a.a[t]]=a.a[t+1];
 int diff=0;for(int t=1;t<n;++t)diff+=succ[b.a[t]]!=b.a[t+1];return diff;
}
bool test(Plan&better,const Plan&root,const vector<Lock>& locks,int methods,double deadline){
 Calendar d;++cuts;if(!windows(d,locks))return false;++windowsAlive;
 bool ok=false;const double score=better.value();double high=score;
 for(int k=0;k<methods&&cpu()<deadline;++k){
   Plan q;if(!materialize(q,d,root,k,deadline))continue;++schedules;
   if(q.c>B)continue;++feeValid;
   if(q.value()>high+1e-13){high=q.value();better=q;ok=true;}
   if(k!=2&&distance(root,q)>=max(7,n/43)&&q.value()>alternateV){alternate=q;alternateV=q.value();}
 }
 if(ok){++groupWin;maxPins=max(maxPins,(int)locks.size()/2);}
 return ok;
}
bool run(Plan& out,const Plan& root,int branch,int mode,double end){
 const double start=cpu();if(n<25||start+.013>=end)return false;
 proposed=cuts=windowsAlive=schedules=feeValid=act=groupWin=0;alternateV=-1e80;
 int pos[N]={};for(int i=1;i<=n;++i)pos[root.a[i]]=i;
 const double q=max(1,root.g);vector<ArcPin> ar;
 for(int x=1;x<=n;++x){
   if((x&7)==0&&cpu()>start+.017)break;
   vector<ArcPin> u;
   for(int y=1;y<=n;++y)if(x!=y&&y!=root.a[pos[x]+1]&&!anc[x][y]&&!(desc[x]&anc[y]).any()){
      int l=max(V[x].l,V[y].l-1),r=min(V[x].r,V[y].r-1);
      if(l>r)continue;
      int gap=abs(pos[x]+1-pos[y]);if(gap<max(4,n/72))continue;
      auto e=E[x][y],old=E[x][root.a[pos[x]+1]]+E[root.a[pos[y]-1]][y];
      double gain=e.g-q*.000002*e.e-.41*(old.g-q*.000002*old.e);
      if(gain<7000)continue;
      gain+=min(gap,33)*540.0;
      int t=clamp((pos[x]+pos[y]-1)/2,l,r);
      u.push_back({t,x,y,gain});
      int p=clamp(pos[x],l,r),v=clamp(pos[y]-1,l,r);
      if(mode&1){
        if(abs(p-t)>1)u.push_back({p,x,y,gain-2700.});
        if(abs(v-t)>1&&v!=p)u.push_back({v,x,y,gain-3100.});
      }
   }
   if(u.size()>5){nth_element(u.begin(),u.begin()+5,u.end(),[](auto a,auto b){return a.score>b.score;});u.resize(5);}
   ar.insert(ar.end(),u.begin(),u.end());
 }
 if(ar.size()>100){nth_element(ar.begin(),ar.begin()+100,ar.end(),[](auto a,auto b){return a.score>b.score;});ar.resize(100);}
 sort(ar.begin(),ar.end(),[](auto a,auto b){return a.score>b.score;});
 Plan best=root;vector<int> explored;
 for(int r=0;r<int(ar.size())&&act<branch&&cpu()+.0029<end;++r){
   auto a=ar[r];if(!all_of(explored.begin(),explored.end(),[&](int t){return abs(t-a.t)>max(4,n/66);}))continue;
   explored.push_back(a.t);++act;
   vector<Lock> pins{{a.t,a.x},{a.t+1,a.y}};
   if((mode&2)&&act%3!=0){
      Set used;used.set(a.x);used.set(a.y);
      for(int j=r+1;j<int(ar.size())&&pins.size()<size_t(act%3==1?6:4);++j){
         auto c=ar[j];if(used[c.x]||used[c.y]||abs(c.t-a.t)<n/11)continue;
         bool sep=true;for(auto p:pins)if(abs(p.t-c.t)<max(4,n/13)){sep=false;break;}
         if(!sep)continue;
         pins.push_back({c.t,c.x});pins.push_back({c.t+1,c.y});Calendar q;
         if(windows(q,pins)){used.set(c.x);used.set(c.y);}else pins.resize(pins.size()-2);
      }
   }
   proposed+=pins.size()/2;
   test(best,root,pins,3,min(end,cpu()+.018));
 }
 paid+=cpu()-start;
 if(best.value()<=root.value()+1.e-13)return false;
 out=best;return true;
}
}
