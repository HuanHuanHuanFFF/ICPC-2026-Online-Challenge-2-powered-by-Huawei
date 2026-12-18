namespace RankLift {
using Bits=bitset<N>;
int tried,narrowed,exact,kept,atMost,fromWidth,toWidth,send;
long long lower,unused;
double paid;
struct Windows{
 int low[N],high[N],L[N],R[N];
 bool installed=false;
 bool narrow(double stop){
   int width0[N]{};for(int x=1;x<=n;++x)++width0[V[x].l],--width0[V[x].r+1];
   int widest=0;for(int t=1,v=0;t<=n;++t){v+=width0[t];widest=max(widest,v);}
   if(widest<=11)return false;
   fromWidth=widest;++tried;
   int order[N],base[N],bigO=0,bigP=0;
   iota(order,order+n,1);
   sort(order,order+n,[](int a,int b){ll x=ll(V[a].o)*V[b].p,y=ll(V[b].o)*V[a].p;return x==y?a<b:x<y;});
   Plan q;for(int i=0;i<n;++i){int x=order[i];q.a[i+1]=x;base[x]=i+1;bigO=max(bigO,V[x].o);bigP=max(bigP,V[x].p);}
   q.assess();ll floor=q.c,slack=B-floor;
   if(slack<0||slack>ll(n)*(n-1)/2*bigO*bigP)return false;
   for(int i=0;i<n;++i){
      if(!(i&15)&&cpu()>=stop)return false;
      int x=order[i];
      for(int j=i+1;j<n;++j){
         int y=order[j];
         if(anc[x][y]||V[y].r<V[x].l){
            floor+=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;++base[x];--base[y];
         }
      }
   }
   lower=floor;unused=slack=B-floor;
   if(slack<0||slack>=ll(n-1)*bigO*bigP)return false;
   vector<ll> rise[N],fall[N];
   for(int i=0;i<n;++i){
      if(!(i&15)&&cpu()>=stop)return false;
      int x=order[i];
      for(int j=i+1;j<n;++j){
         int y=order[j];
         if(anc[x][y]||desc[x][y]||V[y].r<V[x].l||V[x].r<V[y].l)continue;
         ll w=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
         if(w<=slack)rise[x].push_back(w),fall[y].push_back(w);
      }
   }
   auto extent=[&](vector<ll>&v){
      sort(v.begin(),v.end());ll sum=0;int k=0;
      for(ll w:v){sum+=w;if(sum>slack)break;++k;}return k;
   };
   int d[N]={};
   for(int x=1;x<=n;++x){
      if(!(x&15)&&cpu()>=stop)return false;
      low[x]=max(V[x].l,base[x]-extent(fall[x]));
      high[x]=min(V[x].r,base[x]+extent(rise[x]));
      if(low[x]>high[x])return false;
      ++d[low[x]];--d[high[x]+1];
   }
   int cap=0;for(int i=1,k=0;i<=n;++i){k+=d[i];cap=max(cap,k);}
   toWidth=cap;
   if(cap>11)return false;
   ++narrowed;return true;
 }
 void open(){
    installed=true;for(int x=1;x<=n;++x){L[x]=V[x].l;R[x]=V[x].r;V[x].l=low[x];V[x].r=high[x];}
 }
 ~Windows(){if(installed)for(int x=1;x<=n;++x)V[x].l=L[x],V[x].r=R[x];}
};
bool run(Plan&out,bool&proof,double stop){
 const double t=cpu();
 if(cpu()+.003>=stop)return false;
 Windows W;if(!W.narrow(min(stop-.003,t+.062)))return false;
 W.open();bool got=false;
 if(toWidth==1){
    Plan q;bool ok=true;
    for(int x=1;x<=n;++x){
       if(V[x].l!=V[x].r||q.a[V[x].l]){ok=false;break;}
       q.a[V[x].l]=x;
    }
    if(ok){
       q.assess();bitset<N> seen;
       for(int t=1;t<=n;++t){
          int x=q.a[t];if(!x||(anc[x]&~seen).any()){ok=false;break;}seen.set(x);
       }
       if(ok&&q.c<=B){proof=got=true;out=q;++atMost;}
    }
 }else got=TrueFrontier::solve(out,proof,stop);
 if(got){++kept;exact+=proof;}
 paid+=cpu()-t;return got;
}
}
