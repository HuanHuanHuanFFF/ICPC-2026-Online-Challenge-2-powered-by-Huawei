// At the six original early development roots all shortlist winners were single-name words.
// Remove expanded-width hypotheses here, preserving the original mature native stage.
struct Lift{
 const ab* ref;int gap[3],left[3],right[3],job[6],host[6],need[6]{},arc[6]{},label[6]{},inv[6]{},mark[3],trace[6],third,tail0,head0;
 void dfs(int used,int depth,int g,int arrived,int lastunit,int met){
  if(g==2&&used==63){if((met&forceLinks)!=forceLinks||(g==third&&(used^arrived)==(3<<(2*third))))return;mark[2]=depth;ab a{};int old=1,j=0,h=0;PermPick p{};for(int b=0;b<3;b++){p.at[3*b]=gap[b];p.at[3*b+1]=gap[b]+1;while(old<gap[b])a.a[++h]=ref->a[old++];old+=2;while(j<mark[b])p.job[p.names++]=a.a[++h]=job[trace[j++]];p.at[3*b+2]=j;}while(old<=n)a.a[++h]=ref->a[old++];a.assess();
#ifdef SHOULDER_DIAGNOSTIC
   ++geom6;geom4+=met==7;if(a.c<=B){++ok6;ok4+=met==7;}
#endif
   if(a.c>B)return;p.quality=a.value();p.fee=a.c;p.gain=a.g;p.risk=a.e;
#ifdef SHOULDER_DIAGNOSTIC
   p.testPin=__builtin_popcount((unsigned)met);p.testWidth=1;p.x=tail0;p.y=head0;fixedFree=max(fixedFree,p.quality);if(met==7)fixedPin=max(fixedPin,p.quality);
#endif
   if(p.quality>perRing.quality)perRing=p;if(p.quality>tripick.quality)tripick=p;if(met==7&&p.quality>pairpick.quality)pairpick=p;return;
  }
  bool owes=lastunit>=0&&(forceLinks&label[lastunit]);if(g<2&&!owes&&(g!=third||(used^arrived)!=(3<<(2*third)))){int d=36+depth-2*g-2;if(shiftbad[d][gap[g+1]-1]==shiftbad[d][gap[g]+1]){mark[g]=depth;dfs(used,depth,g+1,used,-1,met);}}
  int pos=gap[g]-2*g+depth;for(int b=63^used;b;b&=b-1){int j=__builtin_ctz((unsigned)b),id=job[j];if((owes&&arc[lastunit]!=j)||(j%2&&(forceLinks&label[inv[j]])&&lastunit!=inv[j])||!(host[j]&(1<<g))||(need[j]&~used)||pos<V[id].l||pos>V[id].r)continue;trace[depth]=j;dfs(used|1<<j,depth+1,g,arrived,j,met|(lastunit>=0&&arc[lastunit]==j?label[lastunit]:0));}
 }
 void solve(const ab& q,int a,int b,int c,int mode){ref=&q;gap[0]=a;gap[1]=b;gap[2]=c;sort(gap,gap+3);int src=0,dst=0;for(int g=0;g<3;g++){int h=gap[g];left[g]=h;right[g]=h+1;job[2*g]=q.a[h];job[2*g+1]=q.a[h+1];if(h==a)src=2*g;if(h==b)dst=2*g+1;if(h==c)third=g;}if(mode!=1)return;arc[src]=dst;arc[dst-1]=2*third+1;arc[2*third]=src+1;label[src]=1;label[dst-1]=2;label[2*third]=4;for(int j=0;j<6;j+=2)inv[arc[j]]=j;
#ifdef SHOULDER_DIAGNOSTIC
  tail0=q.a[a];head0=q.a[b+1];
#endif
  for(int j=0;j<6;j++)maskid[job[j]]=1<<j;for(int j=0;j<6;j++){int x=job[j];host[j]=7;for(int y:V[x].aX)if(maskid[y])need[j]|=maskid[y];else for(int g=0;g<3;g++)if(where[y]>=gap[g])host[j]&=~(1<<g);for(int y:V[x].suc)if(!maskid[y])for(int g=0;g<3;g++)if(where[y]<gap[g])host[j]&=~(1<<g);}for(int j=0;j<6;j++)maskid[job[j]]=0;dfs(0,0,0,0,-1,0);
 }
};
