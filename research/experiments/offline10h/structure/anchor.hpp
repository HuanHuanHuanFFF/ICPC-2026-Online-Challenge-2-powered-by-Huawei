// Isolated open slots, affine movable cost. All scores and AP prices in signed 128-bit.
// Run on a known feasible plan. The certificate is sufficient, not necessary.
namespace Anchors {
using I=__int128_t;
const I INF=I(1)<<112;
int row[N],slot[N],fix[N],k,rep;
I u[N],v[N],w[N][N],difference;
bool valid(const Plan& p){
 if(p.c>B)return false;
 int used[N]={};
 for(int t=1;t<=n;t++){
  int i=p.a[t];if(i<1||i>n||used[i]||V[i].l>t||V[i].r<t)return false;
  for(int j:V[i].pre)if(!used[j])return false;
  used[i]=1;
 }
 return true;
}
bool setup(){
 k=0;fill(fix,fix+n+2,0);
 for(int i=1;i<=n;i++)if(V[i].l==V[i].r)fix[V[i].l]=i;
 else row[++k]=i;
 int count=0;
 for(int t=1;t<=n;t++)if(!fix[t]){
  if(t>1&&!fix[t-1])return false;
  slot[++count]=t;
 }
 if(!k||k!=count)return false;
 auto& a=V[row[1]];
 int i=2;
 while(i<=k&&V[row[i]].o==a.o&&V[row[i]].p==a.p)i++;
 if(i<=k){
  auto& b=V[row[i]];
  for(int j=i+1;j<=k;j++){
   auto& c=V[row[j]];
   if(ll(b.o-a.o)*(c.p-a.p)!=ll(c.o-a.o)*(b.p-a.p))return false;
  }
 }
 return true;
}
bool minimize(const Plan& p,Plan& out){
 int O[N]={},P[N]={};
 for(int t=1;t<=n;t++)O[t]=O[t-1]+V[fix[t]].o;
 for(int t=n;t;t--)P[t]=P[t+1]+V[fix[t]].p;
 I base=0;
 for(int i=1;i<=k;i++){
  int x=row[i],l=V[x].l,r=V[x].r;
  for(int y:V[x].pre)if(V[y].l==V[y].r)l=max(l,V[y].l+1);
  for(int y:V[x].suc)if(V[y].l==V[y].r)r=min(r,V[y].r-1);
  ll d=ll(V[row[1]].o)*V[x].p-ll(V[row[1]].p)*V[x].o;
  for(int j=1;j<=k;j++){
   int t=slot[j];
   if(t<l||t>r){w[i][j]=INF;continue;}
   Edge a=E[fix[t-1]][x]+E[x][fix[t+1]];
   ll c=ll(O[t-1])*V[x].p+ll(P[t+1])*V[x].o+d*j;
   w[i][j]=I(p.g)*(I(c)*500000+I(a.e)*B)-I(a.g)*B*500000;
   if(p.a[t]==x)base+=w[i][j];
  }
 }
 int owner[N]={},way[N]={};fill(u,u+k+1,0);fill(v,v+k+1,0);
 for(int i=1;i<=k;i++){
  I dd[N];fill(dd,dd+k+1,INF);bool used[N]={};int j=0;owner[0]=i;
  do{
   used[j]=true;
   int a=owner[j],b=-1;
   I low=INF;
   for(int y=1;y<=k;y++)if(!used[y]){
    if(w[a][y]!=INF){
     I cost=w[a][y]-u[a]-v[y];
     if(cost<dd[y])dd[y]=cost,way[y]=j;
    }
    if(dd[y]<low)low=dd[y],b=y;
   }
   if(b<0)return false;
   for(int y=0;y<=k;y++)
    if(used[y])u[owner[y]]+=low,v[y]-=low;
    else if(dd[y]!=INF)dd[y]-=low;
   j=b;
  }while(owner[j]);
  while(j){int b=way[j];owner[j]=owner[b];j=b;}
 }
 I dual=0;
 for(int j=1;j<=k;j++){
  dual+=u[j]+v[j];
  if(w[owner[j]][j]!=u[owner[j]]+v[j])return false;
  for(int i=1;i<=k;i++)if(w[i][j]<u[i]+v[j])return false;
 }
 out=p;for(int j=1;j<=k;j++)out.a[slot[j]]=row[owner[j]];
 out.assess();difference=base-dual;
 if(difference<0||difference!=I(p.g)*(I(p.c-out.c)*500000+I(p.e-out.e)*B)+I(out.g-p.g)*B*500000)return false;
 return true;
}
bool solve(Plan& p,double limit){
 rep=0;
 if(!valid(p)||p.g<=0||!setup())return false;
 for(int step=0;step<5&&cpu()<limit;step++){
  Plan trial;
  if(!minimize(p,trial))return false;
  ++rep;
  if(!difference)return true;
  if(!valid(trial)||trial.value()<=p.value())return false;
  p=trial;
 }
 return false;
}
}
