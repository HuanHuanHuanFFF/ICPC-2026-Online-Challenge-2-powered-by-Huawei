// Simultaneous cyclic contact nomination; cap/survival measured against the old one-contact queue on diagnostics only.
struct Ring {double rank;int a,b,c;};static int spanMode=1,forceLinks=7;
#ifdef SHOULDER_DIAGNOSTIC
static int ringCount,widthCount,forcedSites,partialSites,foundTriple,foundPartial,unseenTriple,unseenPartial,positiveTriple,positivePartial,bestOldArcs;static double untreated=-1e90,unseen=-1e90;
static int chosenCount,chosenOld;static bool oldQueue[N][N];
#endif
static PermPick perRing;static bool reportRing=false;static int bestFlux=0;
static void ringOffer(const ab& q,double end){
 prepare(q);pairpick=PermPick{};tripick=PermPick{};int link[508][36],deg[N]{};static unsigned char ranker[N][N];memset(ranker,0,sizeof ranker);
#ifdef SHOULDER_DIAGNOSTIC
 memset(oldQueue,0,sizeof oldQueue);vector<Candidate> orig;for(int i=1;i<n;i++){int x=q.a[i];for(int z=0;z<min(8,gq[x]);z++){int j=where[hy[x][z]]-1;if(j<1||abs(i-j)<3)continue;orig.push_back({price[x][q.a[j+1]]-.32*(price[x][q.a[i+1]]+price[q.a[j]][q.a[j+1]]),i,j});}}sort(orig.begin(),orig.end(),[](auto& l,auto& r){return l.rank!=r.rank?l.rank>r.rank:l.i!=r.i?l.i<r.i:l.j<r.j;});int oldout[N]{},oldin[N]{},oldcount=0;for(int a=0;a<min(384,(int)orig.size())&&oldcount<96;a++){int i=orig[a].i,j=orig[a].j;if(oldout[i]>=3||oldin[j]>=3)continue;++oldout[i];++oldin[j];++oldcount;oldQueue[i][j]=true;}
#endif
 for(int i=1;i<n;i++){int x=q.a[i];for(int z=0;z<min(36,gq[x]);z++){int j=where[hy[x][z]]-1;if(j<1||abs(i-j)<3)continue;link[i][deg[i]++]=j;ranker[i][j]=z+1;}}
 vector<Ring> menu;menu.reserve(n*15);for(int i=1;i<n;i++)for(int x=0;x<deg[i];x++){int j=link[i][x];if(j<=i)continue;for(int y=0;y<deg[j];y++){int k=link[j][y];if(k<=i||!ranker[k][i])continue;
  int delta=price[q.a[i]][q.a[j+1]]+price[q.a[j]][q.a[k+1]]+price[q.a[k]][q.a[i+1]]-price[q.a[i]][q.a[i+1]]-price[q.a[j]][q.a[j+1]]-price[q.a[k]][q.a[k+1]];
  menu.push_back({double(delta),i,j,k});}}
 auto cmp=[](const Ring& f,const Ring& g){return f.rank!=g.rank?f.rank>g.rank:f.a!=g.a?f.a<g.a:f.b!=g.b?f.b<g.b:f.c<g.c;};int top=min(int(menu.size()),720);
#ifdef SHOULDER_DIAGNOSTIC
 ringCount=menu.size();if(reportRing)top=menu.size();
#endif
 partial_sort(menu.begin(),menu.begin()+top,menu.end(),cmp);vector<Ring> again;again.reserve(top);int count=0;
 for(int i=0;i<top;i++){
  if(!(i&15)&&cpu()>=end)break;auto r=menu[i];perRing=PermPick{};forceLinks=7;Lift{}.solve(q,r.a,r.b,r.c,1);Lift{}.solve(q,r.a,r.b,r.c,6);
#ifdef SHOULDER_DIAGNOSTIC
  ++forcedSites;int was=oldQueue[r.a][r.b]+oldQueue[r.b][r.c]+oldQueue[r.c][r.a];if(perRing.names){++foundTriple;unseenTriple+=!was;positiveTriple+=perRing.quality>q.value()+1e-13;if(!was)unseen=max(unseen,perRing.quality);}
#endif
  if(perRing.names)again.push_back({perRing.quality,r.a,r.b,r.c});++count;
 }
 int lim=min((int)again.size(),24);partial_sort(again.begin(),again.begin()+lim,again.end(),cmp);again.resize(lim);for(int i=0;i<min(count,24);i++){auto t=menu[i];bool duplicate=false;for(auto z:again)if(z.a==t.a&&z.b==t.b&&z.c==t.c){duplicate=true;break;}if(!duplicate)again.push_back(t);}
#ifdef SHOULDER_DIAGNOSTIC
 if(reportRing==2){again=menu;again.resize(top);}
#endif
 for(auto r:again){if(cpu()>=end)break;perRing=PermPick{};for(int mask:{3,5,6}){forceLinks=mask;Lift{}.solve(q,r.a,r.b,r.c,1);Lift{}.solve(q,r.a,r.b,r.c,6);}
#ifdef SHOULDER_DIAGNOSTIC
 ++partialSites;if(perRing.names){++foundPartial;int was=oldQueue[r.a][r.b]+oldQueue[r.b][r.c]+oldQueue[r.c][r.a];unseenPartial+=!was;positivePartial+=perRing.quality>q.value()+1e-13;if(!was)untreated=max(untreated,perRing.quality);}
#endif
 }
#ifdef SHOULDER_DIAGNOSTIC
 requests=forcedSites;sites=partialSites;cutoff=count<top;
#endif
}
