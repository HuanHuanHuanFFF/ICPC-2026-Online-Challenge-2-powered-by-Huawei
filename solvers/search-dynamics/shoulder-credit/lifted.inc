// Six contiguous original words at three hinges. The suggested contact may nominate a region without being compulsory in its best rearrangement.
static int shiftbad[73][N],offid[N];
#ifdef SHOULDER_DIAGNOSTIC
static double fixedPin=-1e90,fixedFree=-1e90,liftPin=-1e90,liftFree=-1e90;static int winningWidth,pinInitial,attemptedLift;
#endif
struct Lift {
 const ab* ref;int gap[3],left[3],right[3],starts[6],ends[6],head[6],tail[6],outsum[64]{},lengths[64]{},width[6],pay[6]{},outputs[6]{},host[6],needs[6]{},low[6],high[6],fixedBefore[3],totalOld[3],third,srcA,srcB,span;
 ll fees[3][6],innerFee[6]{};int trace[6],mark[3];aQ inside[6]{};
 void dfs(int used,int depth,int g,int arrived,int prev,int lastunit,ll c,int gain,int risk,bool pinned){
  if(g==2&&used==63){
   if(g==third&&(used^arrived)==(3<<(2*third)))return;
   auto e=E[prev][ref->a[right[g]+1]];gain+=e.g;risk+=e.e;
#ifdef SHOULDER_DIAGNOSTIC
   ++geom6;geom4+=pinned;if(c<=B){++ok6;ok4+=pinned;}
#endif
   if(c>B)return;double f=bT::value(c,gain,risk);
#ifdef SHOULDER_DIAGNOSTIC
   double& z=(span==1?fixedFree:liftFree);z=max(z,f);if(pinned){double& w=(span==1?fixedPin:liftPin);w=max(w,f);}
#endif
   if(f<=tripick.quality&&(!pinned||f<=pairpick.quality))return;
   mark[2]=depth;PermPick p{};p.quality=f;p.fee=c;p.gain=gain;p.risk=risk;p.names=lengths[63];
#ifdef SHOULDER_DIAGNOSTIC
   p.x=tail[srcA];p.y=head[srcB];p.testWidth=span;p.testPin=pinned;
#endif
   int a=0,at=0;for(int b=0;b<3;b++){p.at[3*b]=left[b];p.at[3*b+1]=right[b];while(at<mark[b]){int j=trace[at++];for(int k=starts[j];k<=ends[j];k++)p.job[a++]=ref->a[k];}p.at[3*b+2]=a;}
   if(pinned&&f>pairpick.quality)pairpick=p;if(f>tripick.quality)tripick=p;return;
  }
  if(g<2){int delta=lengths[used]-totalOld[g],last=left[g+1]-1;bool legal=(g!=third||(used^arrived)!=(3<<(2*third)));
   if(legal&&shiftbad[delta+36][last]==shiftbad[delta+36][right[g]]){mark[g]=depth;auto e=E[prev][ref->a[right[g]+1]];dfs(used,depth,g+1,used,ref->a[last],-1,c,gain+e.g,risk+e.e,pinned);}}
  int pos=fixedBefore[g]+lengths[used]+1;for(int choices=(63^used);choices;choices&=choices-1){int j=__builtin_ctz((unsigned)choices);if(!(host[j]&(1<<g))||(needs[j]&~used)||pos<low[j]||pos>high[j])continue;auto e=E[prev][head[j]]+inside[j];trace[depth]=j;dfs(used|(1<<j),depth+1,g,arrived,tail[j],j,c+innerFee[j]+fees[g][j]+ll(outsum[used])*pay[j],gain+e.g,risk+e.e,pinned||(lastunit==srcA&&j==srcB));}
 }
 void solve(const ab& q,int first,int second,int recruit,int mode){ref=&q;span=mode;gap[0]=first;gap[1]=second;gap[2]=recruit;sort(gap,gap+3);int sumP=0,total=0;
  for(int g=0;g<3;g++){
   int k=gap[g],lcap=min(span,k),rcap=min(span,n-k);if(g)lcap=min(lcap,(k-gap[g-1]-1)/2);if(g<2)rcap=min(rcap,(gap[g+1]-k-1)/2);
   int aa0=k,bb0=k+1;double lowL=1e90,lowR=1e90;for(int u=1;u<=lcap;u++){int h=k-u+1;double v=price[q.a[h-1]][q.a[h]]+1800.*(u-1);if(v<lowL)lowL=v,aa0=h;}for(int u=1;u<=rcap;u++){int h=k+u;double v=price[q.a[h]][q.a[h+1]]+1800.*(u-1);if(v<lowR)lowR=v,bb0=h;}
   left[g]=aa0;right[g]=bb0;starts[2*g]=aa0;ends[2*g]=k;starts[2*g+1]=k+1;ends[2*g+1]=bb0;if(k==first)srcA=2*g;if(k==second)srcB=2*g+1;if(k==recruit)third=g;
   fixedBefore[g]=left[g]-1-total;total+=right[g]-left[g]+1;totalOld[g]=total;
  }
  if(span!=1&&total==6)return;
#ifdef SHOULDER_DIAGNOSTIC
  attemptedLift+=span!=1;
#endif
  for(int u=0;u<6;u++){
   int start=starts[u],end=ends[u];head[u]=q.a[start];tail[u]=q.a[end];width[u]=end-start+1;low[u]=1;high[u]=n;host[u]=7;for(int i=start;i<=end;i++){int x=q.a[i];maskid[x]=1<<u;offid[x]=i-start;sumP+=V[x].p;innerFee[u]+=ll(outputs[u])*V[x].p;outputs[u]+=V[x].o;pay[u]+=V[x].p;if(i>start)inside[u]=inside[u]+E[q.a[i-1]][x];}
  }
  for(int j=0;j<6;j++)for(int h=starts[j];h<=ends[j];h++){
   int x=q.a[h],off=h-starts[j];low[j]=max(low[j],V[x].l-off);high[j]=min(high[j],V[x].r-off);
   for(int z:V[x].aX)if(maskid[z]){if(maskid[z]!=(1<<j))needs[j]|=maskid[z];}else for(int g=0;g<3;g++)if(where[z]>=left[g])host[j]&=~(1<<g);
   for(int z:V[x].suc)if(!maskid[z])for(int g=0;g<3;g++)if(where[z]<left[g])host[j]&=~(1<<g);
  }
  int g0=q.g,e0=q.e,o=0,p=sumP;ll c0=q.c;for(int g=0;g<3;g++){int l=left[g],r=right[g];for(int j=2*g;j<=2*g+1;j++)p-=pay[j];int before=prefixO[l-1]-o,after=prefixP[n]-prefixP[r]-p;
   for(int j=0;j<6;j++)fees[g][j]=ll(before)*pay[j]+ll(after)*outputs[j];for(int j=l;j<=r;j++){int z=q.a[j];c0-=ll(before+o)*V[z].p+ll(after)*V[z].o;o+=V[z].o;maskid[z]=0;auto e=E[q.a[j-1]][z];g0-=e.g;e0-=e.e;}auto e=E[q.a[r]][q.a[r+1]];g0-=e.g;e0-=e.e;}
  for(int b=1;b<64;b++){int j=__builtin_ctz((unsigned)b),r=b&(b-1);outsum[b]=outsum[r]+outputs[j];lengths[b]=lengths[r]+width[j];}
  dfs(0,0,0,0,q.a[left[0]-1],-1,c0,g0,e0,false);
 }
};
