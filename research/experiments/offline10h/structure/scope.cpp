// Offline reconstruction of threshold graphs. Input is a graph and its reference root.
int main(){
 read();for(int i=1;i<=n;i++)cur.a[i]=Input::read();
 cur.assess();Trim::run();reset();lists(Q+n*85000.);initW();
 static RankDefect c;
 for(double m:{-.65,0.,.2}){
  c.begin(n);
  for(int i=1;i<=n;i++){
   for(int j=V[i].l;j<=V[i].r;j++)c.dom[i][j]=1;
   for(int k=0;k<topK[i];k++){
    int j=nbr[i][k];if(W[i][j]>=ceil(m*edgeScale))c.hi[i][j]=1;
   }
  }
  c.project();
  int misses=0;
  for(int i=1;i<n;i++)misses+=!c.hi[cur.a[i]][cur.a[i+1]];
  assert(c.bound()<=misses);
  printf("%.2f %d %d %d %d %d %d %d %d\n",m,n,c.scalar,c.odd,c.even,c.uniform,c.bound(),misses,int(edgeScale));
 }
}
