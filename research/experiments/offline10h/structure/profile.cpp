// Append to the offline-instrumented solver in place of main.
int main() {
 read();
 for(int i=1;i<=n;i++)cur.a[i]=Input::read();
 cur.assess();reset();Trim::run();lists(Q+n*85000.);
 initW();
 int label[N]={};int last=0;
 for(int i=1;i<=n;i++){
  int x=Input::read();label[last]=x;last=x;
 }
 auto quality=[&](){
  double wins=0,load=0;int lost=0,kept=0;
  for(int i=1;i<n;i++){
   int x=cur.a[i],y=cur.a[i+1];if(label[x]==y)continue;
   lost++;
   for(int j=1;j<n;j++)if(label[cur.a[j]]==cur.a[j+1]){
    int d=W[cur.a[j]][cur.a[j+1]]-W[x][y];wins+=d>0?1:d==0?.5:0;load++;
   }
  }
  for(int i=1;i<n;i++)kept+=label[cur.a[i]]==cur.a[i+1];
  printf("%.8f %d %d ",load?wins/load:-1.,kept,lost);
 };
 quality();
 Port::mode=1;
 double t=cpu();Port::overlay();
 printf("%.5f ",cpu()-t);
 quality();
 printf("%.1f %d %.2f %d ",edgeScale,Port::counts,Port::delta,Port::maxdef);
 ll sum=0;int m=0,count=0;
 for(int i=1;i<=n;i++){
  int x=cur.a[i],y=cur.a[i+1],d=Port::pa[x]+Port::pb[y];
  if(i<n){m=max(m,abs(d));sum+=abs(d);count+=!!d;}
 }
 printf("%d %d %lld",m,count,sum);
 for(int u=0;u<24;u++)printf(" %d",Port::active[u]);puts("");
}
