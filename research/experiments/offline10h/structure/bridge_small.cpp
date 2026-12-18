int main(){
 auto& a=Bridge::m;
 long long sequences=0,perms=0,rep=0;double maxerr=0;
 for(n=2;n<=7;n++)for(int trial=0;trial<24;trial++){
  static double K[N][N];for(int i=1;i<=n;i++)fill(K[i]+1,K[i]+n+1,0.);
  for(int i=1;i<=n;i++){
   a.adj[i].clear();a.start[i]=.25+uni();a.finish[i]=.2+uni();
   a.level[i]=uni()-.5;
   for(int j=1;j<=n;j++){
    if(i!=j&&(j==i+1||pick(5)>0)){
     double w=.3+uni();K[i][j]=w;
     a.adj[i].push_back({j,w});
    }
    a.H[i][j]=i==j||pick(4)?(.12+uni()):0.;
   }
  }
  a.tau=.23*(edgeScale=30000);
  for(int iter=0;iter<3;iter++){
   assert(a.pass());a.prices();
   int p[N]={};double count[N]={},z=0,repeats=0;
   auto paths=[&](auto&& f,int t,double weight)->void{
    if(t==n+1){
     double v=weight*a.finish[p[n]];z+=v;++sequences;
     int bits=0,zero=0;
     for(int i=1;i<=n;i++){
      count[p[i]]+=v;
      if(i>2&&p[i-2]==p[i])repeats+=v;
      zero+=a.dyn[i-1][p[i-1]]-a.dyn[i][p[i]];
      bits|=1<<p[i];
     }
     zero+=a.dyn[n][p[n]];
     assert(!zero);
     if(__builtin_popcount(unsigned(bits))==n)perms++;
     else rep++;
     return;
    }
    for(int i=1;i<=n;i++){
     double x=t==1?a.start[i]:K[p[t-1]][i];
     if(!x||!a.H[t][i])continue;
     p[t]=i;f(f,t+1,weight*a.H[t][i]*a.alpha[i]*x);
    }
   };
   paths(paths,1,1.);
   for(int i=1;i<=n;i++)maxerr=max(maxerr,abs(count[i]/z-a.mass[i]));
   maxerr=max(maxerr,abs(repeats/z-repeatMass()));
   a.update(.36);
  }
 }
 printf("%lld paths %lld permutations %lld repeated, max abs %.3e\n",sequences,perms,rep,maxerr);
 assert(maxerr<1e-8);
}
