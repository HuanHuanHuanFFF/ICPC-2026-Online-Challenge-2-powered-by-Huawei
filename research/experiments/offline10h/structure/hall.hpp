// Include after initW() definition and insert fluxCredit() before Learn::init().
void fluxCredit(){
 int d[2][N]={};
 for(int z=0;z<2;z++){
  static short a[N][N];int k[N]={},m[N]={},b=0;
  int h=ceil(-.65*edgeScale);
  for(int i=1;i<=n;i++)for(int t=0;t<topK[i];t++){
   int j=nbr[i][t],x=z?j:i;
   if(W[i][j]>=h)a[x][k[x]++]=z?i:j;
  }
  bitset<N> dead,s;
  auto dfs=[&](auto&& f,int i)->bool{
   if(s[i])return false;s[i]=1;
   for(int t=0;t<k[i];t++){int j=a[i][t];if(!m[j]){m[j]=i;return true;}}
   for(int t=0;t<k[i];t++){
    int j=a[i][t];
    if(f(f,m[j])){m[j]=i;return true;}
   }
   return false;
  };
  for(int i=1;i<=n;i++){s=dead;if(!dfs(dfs,i)){dead=s;b++;}}
  if(b*100<3*n)return;
  for(int i=1;i<=n;i++)d[z][i]+=dead[i],d[!z][i]-=dead[m[i]];
 }
 int r=lround(.775*edgeScale);
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)W[i][j]+=r*(d[0][i]+d[1][j]);
}
