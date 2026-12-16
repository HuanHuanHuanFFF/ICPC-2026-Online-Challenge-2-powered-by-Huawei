// Exact parity-gauged cut for binary positional mixing, code prepared only.
bool exactCut(const State&a,const State&z,State&best,double end){
 if(!prepare(a,z,end))return false;
 Bits closure[K];
 for(int i=1;i<=nVars;i++)closure[i]=need[i];
 for(int j=1;j<=nVars;j++)for(int i=1;i<=nVars;i++)if(closure[i][j])closure[i]|=closure[j];
 // A comparable product equals the smaller (implying) binary choice.
 for(int i=1;i<=nVars;i++)for(int j=i+1;j<=nVars;j++)if(coef[i][j]){
  int x=closure[i][j]?i:closure[j][i]?j:0;
  if(x){unary[x]+=coef[i][j];coef[i][j]=coef[j][i]=0;}
 }
 for(int i=1;i<=nVars;i++){
  auto keep=need[i];
  for(size_t j=need[i]._Find_first();j<need[i].size();j=need[i]._Find_next(j))keep&=~closure[j];
  need[i]=keep;
 }
 int flip[K];fill_n(flip,K,-1);
 for(int x=1;x<=nVars;x++)if(flip[x]<0){
  int q[K],a=0,z=0;q[z++]=x;flip[x]=0;
  while(a<z){
   if(elapsed()>=end)return false;
   int u=q[a++];
   for(int v=1;v<=nVars;v++)if(u!=v&&(coef[u][v]||need[u][v]||need[v][u])){
    int required=flip[u]^(coef[u][v]>0);
    if(flip[v]<0){flip[v]=required;q[z++]=v;}
    else if(flip[v]!=required)return false;
   }
  }
 }
 i64 constant=0,U[K]={};int S[K]={};
 for(int i=1;i<=nVars;i++){constant+=unary[i]*flip[i];S[i]=1-2*flip[i];U[i]=unary[i]*S[i];}
 auto f=make_unique<cycleCutFlowB::Flow>();constexpr i64 INFC=cycleCutFlowB::INF;
 for(int i=1;i<=nVars;i++){
  for(int j=i+1;j<=nVars;j++)if(i64 q=coef[i][j]){
   constant+=q*flip[i]*flip[j];
   U[i]+=q*S[i]*flip[j];U[j]+=q*S[j]*flip[i];
   i64 d=q*S[i]*S[j];if(d>0)return false;
   U[i]+=d;f->edge(i-1,j-1,-d);
  }
  for(size_t j=need[i]._Find_first();j<need[i].size();j=need[i]._Find_next(j)){
   if(flip[i]!=flip[j])return false;
   if(flip[i])f->edge(j-1,i-1,INFC);else f->edge(i-1,j-1,INFC);
  }
 }
 for(int i=1;i<=nVars;i++){
  if(U[i]<0){constant+=U[i];f->edge(nVars,i-1,-U[i]);}
  else if(U[i]>0)f->edge(i-1,nVars+1,U[i]);
 }
 i64 val=f->solve(nVars,end);
 if(f->cut||val>=INFC||a.C+constant+val>=min(a.C,z.C))return false;
 bitset<K+2> vis;int q[K+2],i=0,j=1;q[0]=nVars;vis.set(nVars);
 while(i<j)for(const auto &e:f->g[q[i++]])if(e.cap&&!vis[e.b]){vis.set(e.b);q[j++]=e.b;}
 State w=a;
 for(int k=1;k<=n;k++)if(at[k]&&(flip[at[k]]^vis[at[k]-1]))w.a[k]=z.a[k];
 w.recalc();
 if(w.C!=a.C+constant+val||!w.valid())return false;
 best=w;return true;
}
