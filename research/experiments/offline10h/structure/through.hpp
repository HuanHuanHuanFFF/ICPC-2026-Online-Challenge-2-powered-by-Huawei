// Last-pass correction. At a task/time at most one incoming and one outgoing arc can be discounted,
// and no real traversal can ever receive both. Initial layers keep the ordinary prices.
int oneTurn,cutOff[N][N],bestCut[N][N];
short discIn[N][N],discOut[N][N],bestIn[N][N],bestOut[N][N];
int out_price(int i,int t,int j){return P[i][t]-(discOut[i][t]==j?cutOff[i][t]:0);}
int in_price(int i,int t,int j){return Q[i][t]-(discIn[i][t]==j?cutOff[i][t]:0);}
bool conflict(int center,int before,int after){
 if(before<0||after<0)return false;
 if(before==after)return n>1;
 if(!(full&16))return false;
 return center==n?post[before][after]:post[after][before];
}
struct Two {
 int lo,hi,who;
 void init(){lo=hi=cap;who=-1;}
 void price(int k,int v){
  if(v<lo)hi=lo,lo=v,who=k;
  else if(v<hi)hi=v;
 }
};
void through(int i){
 Two a[N],b[N];
 for(int t=lo[i];t<=hi[i];t++)a[t].init(),b[t].init();
 for(int k:fwd[i]){
  Edge r=arcs[k];
  for(int h=r.s;h<r.t;h++){
   auto [v,t]=labels[h];a[t].price(r.j,v-in_price(r.j,righttime(t),i));
  }
 }
 for(int k:rev[i]){
  Edge r=arcs[k];
  for(int h=r.s;h<r.t;h++){
   auto [v,t]=labels[h];b[righttime(t)].price(r.i,v-out_price(r.i,t,i));
  }
 }
 int m=2*cap;
 for(int t=lo[i];t<=hi[i];t++){
  if(!conflict(i,b[t].who,a[t].who))a[t].hi=a[t].lo,b[t].hi=b[t].lo;
  m=min(m,min(a[t].lo+b[t].hi,a[t].hi+b[t].lo)-clockprice[t]);
 }
 assert(m>=z[i]);z[i]=m;
 for(int t=lo[i];t<=hi[i];t++){
  int total=m+clockprice[t];
  int low=(total+a[t].lo-b[t].hi)/2;
  int high=(total+a[t].hi-b[t].lo)/2;
  P[i][t]=high;Q[i][t]=total-low;
  cutOff[i][t]=high-low;
  discIn[i][t]=b[t].who;discOut[i][t]=a[t].who;
  assert(high>=low&&high<=a[t].hi&&low<=a[t].lo&&Q[i][t]<=b[t].hi&&Q[i][t]-cutOff[i][t]<=b[t].lo);
  if(high>low)assert(conflict(i,b[t].who,a[t].who));
 }
}
