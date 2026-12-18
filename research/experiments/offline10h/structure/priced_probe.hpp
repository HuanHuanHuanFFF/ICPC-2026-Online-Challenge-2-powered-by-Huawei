// Load only externally archived prices, not a future order. Diagnostic use only.
namespace Tariff {
using I=long long;
I L[N][N],R[N][N],P[N][N],Q[N][N],a[N],b[N];
double x[N],y[N],p[N],q[N],meanX,meanY,meanP,meanQ,beta;
void input(const char* path){
 auto f=fopen(path,"rb");assert(f);
 auto load=[&](I* v){assert(fread(v,sizeof(I),n+1,f)==size_t(n+1));};
 for(auto v:{L,R,P,Q})for(int i=0;i<=n;i++)load(v[i]);
 load(a);load(b);assert(fgetc(f)==EOF);fclose(f);
}
double unit(I price0){return price*1.e-12*price0/edgeScale;}
double left(int i,int t){I v=0;for(int z=1;z<=t;z++)v+=R[i][cur.a[z]];return price*invB*v/edgeScale;}
double right(int j,int t){I v=0;for(int z=1;z<=t;z++)v+=L[j][cur.a[z]];return price*invB*v/edgeScale;}
double prevx[N],prevy[N];
void prepare(){
 meanX=meanY=meanP=meanQ=0.;
 for(int t=0;t<=n;t++){
  int i=cur.a[t];
  prevx[i]=unit(a[i])-(W[i][0]-W[0][0])/edgeScale;
  prevy[i]=unit(b[i])-W[0][i]/edgeScale;
  x[i]=prevx[i]-left(i,t);y[i]=prevy[i]-right(i,max(0,t-1));
  p[i]=unit(P[i][t]);q[i]=unit(Q[i][t]);
  meanX+=x[i];meanY+=y[i];meanP+=p[i];meanQ+=q[i];
 }
 for(auto v:{&meanX,&meanY,&meanP,&meanQ})*v/=n+1;
}
constexpr int K=14;
void offer(const Move& m,double* scores){
 double best[K]={},next[K]={};
 int h[]={m.a,m.d,m.a+m.d-m.c,m.a+m.d-m.b};
 for(int z=0;z<(m.b==m.c?3:4);z++){
  int t=h[z],i=cur.a[t],j=cur.a[t+1],e=t==n?0:t+1;
  double g=-W[i][j]/edgeScale;
  double u=x[i]-meanX,v=y[j]-meanY,aa=p[i]-meanP,bb=q[j]-meanQ;
  double r=prevx[i]-left(i,t)-meanX,s=prevy[j]-right(j,t)-meanY;
  double c=unit(P[i][t])-meanP,d=unit(Q[j][e])-meanQ;
  auto amount=[](double x,double y){return .6*(clamp(x,-1.8,1.8)+clamp(y,-1.8,1.8));};
  double ent=(Bridge::m.dyn[t][i]-Bridge::m.dyn[t+1][j])/edgeScale;
  double cr[K]={0.,amount(u,v),amount(u+aa,v+bb),amount(r,s),amount(r+c,s+d),amount(aa,bb),amount(c,d),
        amount(c-aa,d-bb),-amount(u,v),-amount(r+c,s+d),-amount(c,d),ent,-ent,
        .5*(c-(unit(Q[i][t])-meanQ)+d-(unit(P[j][e])-meanP))};
  for(int k=0;k<K;k++){
   double a=clamp(g-cr[k],0.,250000./edgeScale);
   if(a>=best[k])next[k]=best[k],best[k]=a;
   else next[k]=max(next[k],a);
  }
 }
 double cost=0.;
 for(int k=0;k<K;k++){
  double v=beta*(best[k]+.85*clamp(next[k]-.1,0.,.95));
  if(!k)cost=v;
  scores[k]=v-cost;
 }
}
}
