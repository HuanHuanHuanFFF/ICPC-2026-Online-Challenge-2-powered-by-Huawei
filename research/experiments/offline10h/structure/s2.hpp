// Offline intervention for the class-imbalance dual. Input in original thousandths.
namespace Port {
int mode,pa[N],pb[N],counts;
double delta,oldScale;
void overlay(){
 oldScale=edgeScale;
 if(!mode)return;
 auto gain=[](int i,int j){return E[i][j].g-.000002*(Q+n*85000.)*E[i][j].e;};
 double low=1e20,high=-1e20;
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j) {
  double t=gain(i,j);low=min(low,t);high=max(high,t);
 }
 double c=.5*(low+high),g=0.,h=0.;
 int out[N]={},in[N]={},count=0,other=0;
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j) {
  double t=gain(i,j);
  if(t>=c)++out[i],++in[j],++count,g+=t;
  else ++other,h+=t;
 }
 if(!count||!other)return;
 delta=g/count-h/other;
 double ua[N]={},ub[N]={};
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j&&gain(i,j)>=c)
   ua[i]+=1./in[j],ub[j]+=1./out[i];
 double alpha=mode==2?1.:mode==5?-.55:mode==3?0.:.55;
 for(int i=1;i<=n;i++){
  auto val=[&](double z){return int(round(.5*delta*alpha*((z<.99999)-(z>1.00001))));};
  pa[i]=val(ua[i]);pb[i]=val(ub[i]);counts+=!!pa[i]+!!pb[i];
 }
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)W[i][j]+=pa[i]+pb[j];
 if(mode==3||mode==4)edgeScale*=.55;
}
}
