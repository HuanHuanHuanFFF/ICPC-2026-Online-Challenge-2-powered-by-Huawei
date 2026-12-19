// Contest-only proposal. Frozen weights and original-input physical-arc calibration. One call after native ie().
namespace ncal {
// ORIGINAL_WINDOWS, RANK_SIGNAL, INPUT_MODE, PRIMARY_COEFFICIENTS installed by byte-pinned builder.
static double h[N][N],cv[N][N],kc[N][N];
static int rr[N][N],cc[N][N],priRank[N],lo[N],hi[N],clocks[3][N],nout[N],nin[N];
static bool okay[N][N];
void clockmake(int z,bool rev,double *key){
 int dl0[N]={},degs[N],left[N],right[N];bool done[N]={};
 for(int u=1;u<=n;++u){degs[u]=rev?V[u].suc.size():V[u].aX.size();left[u]=rev?n+1-hi[u]:lo[u];right[u]=rev?n+1-lo[u]:hi[u];++dl0[right[u]];}
 for(int t=1;t<=n;t++){int due=0,st=n;for(int f=t;f<=n;f++){due+=dl0[f];if(due==f-t+1){st=f;break;}}int best=0;for(int u=1;u<=n;u++)if(!done[u]&&!degs[u]&&left[u]<=t&&right[u]<=st&&(!best||key[u]<key[best]))best=u;
  if(!best)abort();clocks[z][best]=rev?n+1-t:t;done[best]=true;--dl0[right[best]];for(int v:(rev?V[best].aX:V[best].suc))--degs[v];}
}
void cook(){
 int so[N];ll op0[N]={},pp0[N]={},hg[N];double key[N],ln=log1p(n);ll floorC=dR;
 for(int u=1;u<=n;u++)so[u]=u,lo[u]=calL[u],hi[u]=calH[u];
 for(int i=0;i<n;i++){int u=b5[i];for(int v:V[u].suc)lo[v]=max(lo[v],1+lo[u]);}
 for(int i=n-1;i>=0;i--){int u=b5[i];for(int v:V[u].suc)hi[u]=min(hi[u],hi[v]-1);}
 stable_sort(so+1,so+n+1,[](int u,int v){return (ll)V[u].o*V[v].p<(ll)V[v].o*V[u].p;});
 for(int i=1;i<=n;i++){int u=so[i];priRank[u]=i;floorC+=op0[i-1]*V[u].p;op0[i]=op0[i-1]+V[u].o;pp0[i]=pp0[i-1]+V[u].p;key[u]=(double)V[u].o/V[u].p;}
 clockmake(0,false,key);for(int u=1;u<=n;u++)key[u]=0.5*(lo[u]+hi[u]-2)+.08*(priRank[u]-1);clockmake(1,false,key);for(int u=1;u<=n;u++)key[u]=-(double)V[u].o/V[u].p;clockmake(2,true,key);
 auto H0=[&](ll o,ll p){int l=0,r=n;while(l<r){int m=(l+r+1)/2,u=so[m];if((ll)V[u].o*p<=o*V[u].p)l=m;else r=m-1;}return p*op0[l]+o*(pp0[n]-pp0[l]);};
 for(int u=1;u<=n;u++)hg[u]=H0(V[u].o,V[u].p);
 vector<int> row[N],col[N];
 for(int u=1;u<=n;u++)for(int v=1;v<=n;v++){
  double a=n*(E[u][v].g/(double)max(1,Q+85000*(n-1))-E[u][v].e/500000.);h[u][v]=a;
  if(u==v||ca[u][v]||(aL[u]&ca[v]).any())continue;
  int st=max({lo[u],lo[v]-1,1+(int)(ca[u]|ca[v]).count()-(int)ca[v][u]}),en=min({hi[u],hi[v]-1,n-1-(int)(aL[u]|aL[v]).count()+(int)aL[u][v]});
  if(st>en)continue;ll o=V[u].o,p=V[u].p,k=V[v].o,j=V[v].p;
  ll dj=H0(o+k,p+j)-hg[u]-hg[v]+max(0LL,o*j-k*p);if(floorC+dj>B)continue;
  okay[u][v]=true;row[u].push_back(v);col[v].push_back(u);++nout[u];++nin[v];
  auto ae=ca[v]&~ca[u],be=aL[u]&~aL[v];ae.reset(u);be.reset(v);ll r1=0,r2=0;
  for(size_t w=ae._Find_first();w<N;w=ae._Find_next(w))r1+=max(0LL,(ll)V[w].o*p-o*V[w].p);
  for(size_t w=be._Find_first();w<N;w=be._Find_next(w))r2+=max(0LL,k*V[w].p-(ll)V[w].o*j);
  float f[22]={};f[0]=E[u][v].g/100000.;f[1]=E[u][v].e/1000.;f[2]=a;f[8]=log1p((double)dj*n/B);f[9]=log1p((double)r1*n/B);f[10]=log1p((double)r2*n/B);f[12]=(double)(priRank[v]-priRank[u])/n;f[11]=abs(f[12]);f[13]=(double)(en-st+1)/n;f[14]=(double)ae.count()/n;f[15]=(double)be.count()/n;f[16]=aL[u][v];int vote=0;
  for(int t=0;t<3;t++){int di=clocks[t][v]-clocks[t][u]-1;f[17+t]=log1p(abs(di))/ln;vote+=di>=0;}f[20]=vote/3.;
  for(int t=0;t<22;t++)cv[u][v]+=f[t]*ccf[t];kc[u][v]=exp(clamp(7*a,-50.,50.));
 }
 for(int u=1;u<=n;u++){
  stable_sort(row[u].begin(),row[u].end(),[&](int x,int y){return h[u][x]>h[u][y];});stable_sort(col[u].begin(),col[u].end(),[&](int x,int y){return h[x][u]>h[y][u];});
  for(int i=0;i<nout[u];i++){int v=row[u][i];cv[u][v]+=ccf[3]*(float)(log1p(i)/ln)+ccf[5]*(float)(h[u][v]-h[u][row[u][0]]);}
  for(int i=0;i<nin[u];i++){int v=col[u][i];cv[v][u]+=ccf[4]*(float)(log1p(i)/ln)+ccf[6]*(float)(h[v][u]-h[col[u][0]][u]);}
 }
 double ax0[N],ay0[N];fill(ay0,ay0+n+1,1.);
 for(int it=0;it<12;it++){double sy=0;for(int u=1;u<=n;u++){sy+=ay0[u];double a=ay0[0];for(int v:row[u])a+=kc[u][v]*ay0[v];ax0[u]=1/max(1e-30,a);}ax0[0]=1/max(1e-30,sy);
  double sx=0;for(int v=1;v<=n;v++){sx+=ax0[v];double a=ax0[0];for(int u:col[v])a+=kc[u][v]*ax0[u];ay0[v]=1/max(1e-30,a);}ay0[0]=1/max(1e-30,sx);}
 for(int u=1;u<=n;u++){
  for(int v:row[u])cv[u][v]+=ccf[7]*(float)((7*h[u][v]+log(ax0[u])+log(ay0[v]))/ln)+ccf[21]*(float)(h[u][v]*(2.-log1p(nout[u])/ln-log1p(nin[v])/ln));
  sort(row[u].begin(),row[u].end(),[&](int a,int b){return cv[u][a]!=cv[u][b]?cv[u][a]>cv[u][b]:a<b;});
  for(int i=0;i<nout[u];i++)cc[u][row[u][i]]=i+1;
  const int t=gq[u];vector<int> k(t),newrow;vector<char>seen(n+1);
  for(int i=0;i<t;i++){k[i]=hy[u][i];rr[u][k[i]]=i+1;}
  sort(k.begin(),k.end(),[&](int a,int b){int x=cc[u][a],y=cc[u][b];return x!=y?(x&&(!y||x<y)):rr[u][a]<rr[u][b];});
  for(int i=0,ir=0,ic=0;i<t;i++){int v;if(i%2==0){while(ic<t&&seen[k[ic]])ic++;v=k[ic++];}else{while(ir<t&&seen[hy[u][ir]])ir++;v=hy[u][ir++];}newrow.push_back(v);seen[v]=1;}
  for(int i=0;i<t;i++){int v=k[i],old=rr[u][v],fresh=i+1;if(cc[u][v])calAdj[u][v]=(short)lround(1024*clamp((log((double)old)-log((double)fresh))/log(8.),-1.,1.));}
  asm volatile(""::"g"(newrow.data()),"m"(calAdj):"memory");
  if(calMode&1)copy(newrow.begin(),newrow.end(),hy[u]);
 }
}
}
