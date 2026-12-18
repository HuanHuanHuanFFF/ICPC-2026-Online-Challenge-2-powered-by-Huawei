// Lower bounds on missed arcs from realizable rank sets.
// Needs N > n+1, bitset and Port::Threshold::g (n x n maximum matching).
struct RankDefect {
 int n,scalar,odd,even,uniform,miss[3][2];
 bitset<N> dom[N],pre[N],suc[N],hi[N];
 void begin(int size){
  n=size;
  for(int i=1;i<=n;i++){
   dom[i].reset();hi[i].reset();pre[i].reset();suc[i].reset();
   pre[i][1]=1;suc[i][n]=1;
  }
 }
 void project(){
  // A singleton domain occupies its slot in every legal completion.
  bitset<N> pinned;
  for(int i=1;i<=n;i++)if(dom[i].count()==1)pinned|=dom[i];
  for(int i=1;i<=n;i++)if(dom[i].count()!=1)dom[i]&=~pinned;
  auto& g=Port::Threshold::g;g.init(n);
  for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(hi[i][j]){
   g.arc(i,j);suc[i]|=dom[j]>>1;pre[j]|=dom[i]<<1;
  }
  scalar=g.extend();
  for(int v=0;v<3;v++)for(int l=0;l<2;l++){
   g.init(n);
   for(int i=1;i<=n;i++)for(int t=1;t<=n;t++)if(dom[i][t]){
    int e=(!pre[i][t])+(!suc[i][t]);
    if(e<=l||(v!=2&&t%2!=v))g.arc(i,t);
   }
   miss[v][l]=g.extend();
  }
  even=miss[0][0]+miss[0][1];odd=miss[1][0]+miss[1][1];
  uniform=(miss[2][0]+miss[2][1]+1)/2;
 }
 int bound(){return max(max(odd,even),max(uniform,scalar-1));}
};
