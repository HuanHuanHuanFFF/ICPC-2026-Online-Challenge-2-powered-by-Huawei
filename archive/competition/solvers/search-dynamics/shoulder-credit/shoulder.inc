// Contest-only proposal. Recruit the two ruined shoulders of a requested contact together with a third job pair.
#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
namespace shoulder {
struct PermPick {double quality=-1e90;ll fee=0;int gain=0,risk=0,names=0,at[6]{},job[6]{};
#ifdef SHOULDER_DIAGNOSTIC
int x=0,y=0;
#endif
};
static int where[N],maskid[N],prefixO[N],prefixP[N],price[N][N];
static PermPick pairpick,tripick;
static ab shelf,seed;
static bool active=false;
#ifdef SHOULDER_DIAGNOSTIC
static int arm=3,menuCap=96,recruitCap=5,adopted,guard,cutoff,sites,requests;
static ll geom4,geom6,ok4,ok6;static ab init,last;static int pickedX,pickedY;static double spend;
static void emit(const char* key,const ab& q){if(auto path=getenv("SHOULDER_CAPTURE"))if(auto f=fopen(path,"a")){fprintf(f,"%s",key);for(int t=1;t<=n;t++)fprintf(f," %d",q.a[t]);fputc('\n',f);fclose(f);}}
static void initdiag(){if(auto v=getenv("SHOULDER_ARM"))arm=atoi(v);if(auto v=getenv("SHOULDER_MENU"))menuCap=clamp(atoi(v),1,1024);if(auto v=getenv("SHOULDER_SITES"))recruitCap=clamp(atoi(v),1,12);}
#else
constexpr int menuCap=96,recruitCap=5;
#endif
static void prepare(const ab& q){
 for(int t=1;t<=n;t++){int x=q.a[t];where[x]=t;prefixO[t]=prefixO[t-1]+V[x].o;prefixP[t]=prefixP[t-1]+V[x].p;for(int y=1;y<=n;y++)price[x][y]=E[x][y].g-lround(.000002*q.g*E[x][y].e);}
}
struct Small {
 int count=0,slots[6],old[6],path[6],low[6],high[6],need[6]{},select[6]{},focalA,focalB,third=-1;
 int fixedG,fixedR;ll fixedC,unary[6][6];aQ edge[6][6];PermPick* best;
 void dfs(int depth,int used,int o,ll cost,int g,int e){
  if(depth==count){
   if(third>=0){int b=2*third;if(((1<<path[b])|(1<<path[b+1]))==(3<<b))return;}
#ifdef SHOULDER_DIAGNOSTIC
   (third<0?geom4:geom6)++;if(cost<=B)(third<0?ok4:ok6)++;
#endif
   if(cost>B)return;double val=bT::value(cost,g,e);if(val<=best->quality)return;
   best->quality=val;best->fee=cost;best->gain=g;best->risk=e;best->names=count;
#ifdef SHOULDER_DIAGNOSTIC
   best->x=old[focalA];best->y=old[focalB];
#endif

   for(int t=0;t<count;t++){best->at[t]=slots[t];best->job[t]=old[path[t]];}return;
  }
  int left=select[depth]&~used;if(depth&1){if(path[depth-1]==focalA)left&=1<<focalB;else left&=~(1<<focalB);left&=~(1<<focalA);}else left&=~(1<<focalB);
  for(;left;left&=left-1){int a=__builtin_ctz((unsigned)left);if(need[a]&~used)continue;int x=old[a];path[depth]=a;auto w=edge[depth][a];if(depth&1)w=w+E[old[path[depth-1]]][x];dfs(depth+1,used|(1<<a),o+V[x].o,cost+unary[depth][a]+ll(o)*V[x].p,g+w.g,e+w.e);}
 }
 void solve(const ab& q,int first,int second,int recruit,PermPick& pick){
  int heads[]={first,second,recruit};count=recruit?6:4;sort(heads,heads+count/2);best=&pick;
  for(int i=0;i<count;i++){int a=heads[i/2]+(i&1);slots[i]=a;old[i]=q.a[a];maskid[old[i]]=1<<i;if(a==first)focalA=i;if(a==second+1)focalB=i;if(recruit&&heads[i/2]==recruit)third=i/2;}
  for(int i=0;i<count;i++){
   int x=old[i],l=V[x].l,r=V[x].r;for(int v:V[x].aX){int b=maskid[v];if(b)need[i]|=b;else l=max(l,where[v]+1);}for(int v:V[x].suc)if(!maskid[v])r=min(r,where[v]-1);low[i]=l;high[i]=r;
  }
  int o=0,p=0;for(int i=0;i<count;i++)p+=V[old[i]].p;fixedC=q.c;fixedG=q.g;fixedR=q.e;
  for(int i=0;i<count;i++){
   int s=slots[i],a=old[i];p-=V[a].p;
   for(int k=0;k<count;k++){
    int x=old[k];if(low[k]<=s&&s<=high[k])select[i]|=1<<k;
    unary[i][k]=ll(prefixO[s-1]-o)*V[x].p+ll(prefixP[n]-prefixP[s]-p)*V[x].o;
    edge[i][k]=(i&1)?E[x][q.a[s+1]]:E[q.a[s-1]][x];
   }
   fixedC-=unary[i][i]+ll(o)*V[a].p;o+=V[a].o;auto w=edge[i][i];if(i&1)w=w+E[old[i-1]][a];fixedG-=w.g;fixedR-=w.e;
  }
  for(int i=0;i<count;i++)maskid[old[i]]=0;
  dfs(0,0,0,fixedC,fixedG,fixedR);
 }
};
struct Candidate {double rank;int i,j;};
struct Bucket {double rate[12]{};int spot[12]{},cnt=0;void add(int k,double a){int t=cnt;if(t==recruitCap&&a<=rate[t-1])return;if(t==recruitCap)--t;else ++cnt;while(t&&rate[t-1]<a){rate[t]=rate[t-1];spot[t]=spot[t-1];--t;}rate[t]=a;spot[t]=k;}};
static double quote(const ab& q,int s,int t){
 if(s>t)swap(s,t);int x=q.a[s],y=q.a[t];if(s<V[y].l||s>V[y].r||t<V[x].l||t>V[x].r)return -1e80;
 ll c=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p+ll(V[y].o-V[x].o)*(prefixP[t-1]-prefixP[s])+ll(V[x].p-V[y].p)*(prefixO[t-1]-prefixO[s]);
 int l=q.a[s-1],r=q.a[s+1],b=q.a[t-1],d=q.a[t+1];return price[l][y]+price[y][r]-price[l][x]-price[x][r]+price[b][x]+price[x][d]-price[b][y]-price[y][d]-q.g*bv*c;
}
static void offer(const ab& q,double end){
 prepare(q);pairpick=PermPick{};tripick=PermPick{};vector<Candidate> queue;queue.reserve(n*8);
 for(int i=1;i<n;i++){int x=q.a[i],size=min(8,gq[x]);for(int v=0;v<size;v++){int y=hy[x][v],j=where[y]-1;if(j<1||abs(i-j)<3)continue;int a=q.a[i+1],b=q.a[j];double val=price[x][y]-.32*(price[x][a]+price[b][y]);queue.push_back({val,i,j});}}
 int top=min(int(queue.size()),menuCap*4);partial_sort(queue.begin(),queue.begin()+top,queue.end(),[](const Candidate& l,const Candidate& r){return l.rank!=r.rank?l.rank>r.rank:l.i!=r.i?l.i<r.i:l.j<r.j;});
 int from[N]{},to[N]{},done=0;for(int t=0;t<top&&done<menuCap;t++){
  if(!(done&7)&&cpu()>=end){
#ifdef SHOULDER_DIAGNOSTIC
   ++cutoff;
#endif
   break;}int i=queue[t].i,j=queue[t].j;if(from[i]>=3||to[j]>=3)continue;++from[i];++to[j];++done;Small{}.solve(q,i,j,0,pairpick);
#ifdef SHOULDER_DIAGNOSTIC
  ++requests;
#endif
  int x=q.a[i],y=q.a[j+1];Bucket rescue{},meet{};
  for(int k=1;k<n;k++){if(abs(k-i)<3||abs(k-j)<3)continue;
   double high=-1e81;for(int u:{i,i+1,j,j+1})for(int v=k;v<=k+1;v++)high=max(high,quote(q,u,v));if(high> -1e79)rescue.add(k,high);
   if(k>=V[x].l&&k<=V[x].r&&k+1>=V[y].l&&k+1<=V[y].r){int p=q.a[k-1],a=q.a[k],b=q.a[k+1],z=q.a[k+2];double f=price[p][x]+price[y][z]-price[p][a]-price[a][b]-price[b][z];meet.add(k,f+.18*max(-240000.,high));}
  }
  for(int u=0;u<rescue.cnt+meet.cnt;u++){int k=(u<rescue.cnt?rescue.spot[u]:meet.spot[u-rescue.cnt]);if(u>=rescue.cnt&&find(rescue.spot,rescue.spot+rescue.cnt,k)!=rescue.spot+rescue.cnt)continue;Small{}.solve(q,i,j,k,tripick);
#ifdef SHOULDER_DIAGNOSTIC
   ++sites;
#endif
  }
 }
}
static bool make(const ab& q,const PermPick& p,ab& out){if(!p.names)return false;out=q;for(int i=0;i<p.names;i++)out.a[p.at[i]]=p.job[i];out.assess();return out.c==p.fee&&out.g==p.gain&&out.e==p.risk&&bT::fK(out);}
static void entry(double end){
 if(n<8||!ak||cpu()+.04>=end)return;
#ifdef SHOULDER_DIAGNOSTIC
 init=ah;emit("root",init);if(!arm)return;double stamp=clock()*(1./CLOCKS_PER_SEC);
#endif
 offer(ah,min(end-.015,cpu()+.105));
#ifdef SHOULDER_DIAGNOSTIC
 spend=clock()*(1./CLOCKS_PER_SEC)-stamp;auto& p=arm==2?pairpick:tripick;
#else
 auto& p=tripick;
#endif
 if(!make(ah,p,seed)){
#ifdef SHOULDER_DIAGNOSTIC
 guard+=p.names!=0;
#endif
 return;}
#ifdef SHOULDER_DIAGNOSTIC
 last=seed;pickedX=p.x;pickedY=p.y;emit("child",last);if(arm==1)return;++adopted;
#endif
 shelf=ah;active=true;cur=ah=seed;ag=seed.value();
}
static const ab& finish(const ab& q){const ab& out=active&&shelf.c<=B&&shelf.value()>q.value()?shelf:q;
#ifdef SHOULDER_DIAGNOSTIC
 int alive=0;for(int i=1;i<n;i++)if(out.a[i]==pickedX&&out.a[i+1]==pickedY)alive=1;fprintf(stderr,"SHOULDER arm=%d requests=%d sites=%d geometry4=%lld legal4=%lld geometry6=%lld legal6=%lld has4=%d has6=%d adopt=%d guard=%d cutoff=%d oldfallback=%d alive=%d offerCPU=%.8f four=%.12f six=%.12f fina=%.12f\n",arm,requests,sites,geom4,ok4,geom6,ok6,pairpick.names!=0,tripick.names!=0,adopted,guard,cutoff,&out==&shelf,alive,spend,pairpick.quality,tripick.quality,out.value());emit("final",out);
#endif
 return out;}
}
#pragma GCC pop_options
