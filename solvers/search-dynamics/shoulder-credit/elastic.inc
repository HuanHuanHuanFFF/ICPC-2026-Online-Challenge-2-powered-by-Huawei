// Five native words, two fixed ordered separators; the variable gap widths move intervening background tasks.
static int shifts[13][N];
struct Slip {
 const ab* ref;int gap[3],origin[6],width[5]{},head[5]{},tail[5]{},outsum[32]{},lengths[32]{},unit[6],host[5]{},needs[5]{},low[5],high[5],fixedBefore[3],third,homeMask=0;
 ll fees[3][5],innerFee[5]{};int outputs[5]{},pay[5]{},trace[5],mark[3];aQ inside[5]{};
 void dfs(int used,int depth,int g,int arrived,int prev,ll c,int gain,int risk,bool wide){
  if(g==2&&used==31){
   if(g==third&&(used^arrived)==homeMask)return;
   auto e=E[prev][ref->a[gap[g]+2]];gain+=e.g;risk+=e.e;
#ifdef SHOULDER_DIAGNOSTIC
   geom6++;geom4+=!wide;if(c<=B){ok6++;ok4+=!wide;}
#endif
   if(c>B)return;double f=bT::value(c,gain,risk);if(f<=tripick.quality&&(wide||f<=pairpick.quality))return;
   mark[2]=depth;PermPick p{};p.quality=f;p.fee=c;p.gain=gain;p.risk=risk;p.names=6;
#ifdef SHOULDER_DIAGNOSTIC
   p.x=head[0];p.y=tail[0];
#endif
   int a=0,at=0;for(int b=0;b<3;b++){p.at[2*b]=gap[b];while(at<mark[b]){int j=trace[at++];p.job[a++]=head[j];if(width[j]==2)p.job[a++]=tail[j];}p.at[2*b+1]=a;}
   if(!wide&&f>pairpick.quality)pairpick=p;if(f>tripick.quality)tripick=p;return;
  }
  if(g<2){int delta=lengths[used]-2*(g+1),last=gap[g+1]-1;bool covers=(g!=third||(used^arrived)!=homeMask);
   if(covers&&shifts[delta+6][last]==shifts[delta+6][gap[g]+1]){mark[g]=depth;auto e=E[prev][ref->a[gap[g]+2]];dfs(used,depth,g+1,used,ref->a[last],c,gain+e.g,risk+e.e,wide||delta!=0);}}
  int pos=fixedBefore[g]+lengths[used]+1;for(int choices=(31^used);choices;choices&=choices-1){int j=__builtin_ctz((unsigned)choices);if(!(host[j]&(1<<g))||(needs[j]&~used)||pos<low[j]||pos>high[j])continue;auto e=E[prev][head[j]]+inside[j];trace[depth]=j;dfs(used|(1<<j),depth+1,g,arrived,tail[j],c+innerFee[j]+fees[g][j]+ll(outsum[used])*pay[j],gain+e.g,risk+e.e,wide);}
 }
 void solve(const ab& q,int first,int second,int recruit){ref=&q;gap[0]=first;gap[1]=second;gap[2]=recruit;sort(gap,gap+3);int point=1,coreP=0;head[0]=q.a[first];tail[0]=q.a[second+1];width[0]=2;
  for(int a=0;a<6;a++){int group=a/2,s=gap[group]+(a&1),x=q.a[s];origin[a]=x;if(s==first||s==second+1)unit[a]=0;else{unit[a]=point;head[point]=tail[point]=x;width[point++]=1;}maskid[x]=1<<unit[a];coreP+=V[x].p;if(gap[group]==recruit){third=group;homeMask|=1<<unit[a];}}
  for(int j=0;j<5;j++)low[j]=1,high[j]=n,host[j]=7;
  for(int a=0;a<6;a++){
   int x=origin[a],j=unit[a],off=(x==tail[0]);low[j]=max(low[j],V[x].l-off);high[j]=min(high[j],V[x].r-off);outputs[j]+=V[x].o;pay[j]+=V[x].p;
   for(int z:V[x].aX)if(maskid[z]){if(!(maskid[z]&(1<<j)))needs[j]|=maskid[z];else if(!off){for(int w:origin)maskid[w]=0;return;}}else for(int g=0;g<3;g++)if(where[z]>=gap[g])host[j]&=~(1<<g);
   for(int z:V[x].suc)if(!maskid[z])for(int g=0;g<3;g++)if(where[z]<gap[g])host[j]&=~(1<<g);
  }
  for(int x:origin)maskid[x]=0;innerFee[0]=ll(V[head[0]].o)*V[tail[0]].p;inside[0]=E[head[0]][tail[0]];
  int g0=q.g,e0=q.e,o=0,p=coreP;ll c0=q.c;for(int g=0;g<3;g++){int s=gap[g],x=q.a[s],y=q.a[s+1];fixedBefore[g]=s-1-2*g;p-=V[x].p+V[y].p;int before=prefixO[s-1]-o,after=prefixP[n]-prefixP[s+1]-p;
   for(int j=0;j<5;j++)fees[g][j]=ll(before)*pay[j]+ll(after)*outputs[j];for(int z:{x,y}){c0-=ll(before+o)*V[z].p+ll(after)*V[z].o;o+=V[z].o;}
   auto e=E[q.a[s-1]][x]+E[x][y]+E[y][q.a[s+2]];g0-=e.g;e0-=e.e;}
  for(int b=1;b<32;b++){int j=__builtin_ctz((unsigned)b),r=b&(b-1);outsum[b]=outsum[r]+outputs[j];lengths[b]=lengths[r]+width[j];}
  dfs(0,0,0,0,q.a[gap[0]-1],c0,g0,e0,false);
 }
};
