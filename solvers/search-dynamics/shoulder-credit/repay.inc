// Once shoulders cross, pay for either side of their new exposed seams. All proposed words are still real original solutions.
static ab controlWord,compoundWord;static double controlVal,compoundVal;static int novel;
#ifdef SHOULDER_DIAGNOSTIC
static int branches,repruns,spendsingle,reppos,paiderr;static ll testedRep,geomRep,affordRep;static double nearBest,aloneBest,madeBest;static int originWidth,originPin;
#endif
struct CreditMove{int l=0,r=0,k=0;ll c=0;int g=0,e=0;double val=-1e90;};
struct Recovery{int ranker[N],po0[N],pp0[N],rr[13][N],ll0[13][N],up[13][N],down[13][N],bad[25][N];const ab* q;
 void setup(const ab& a){q=&a;for(int i=1;i<=n;i++){int z=a.a[i];ranker[z]=i;po0[i]=po0[i-1]+V[z].o;pp0[i]=pp0[i-1]+V[z].p;for(int d=-12;d<=12;d++)bad[d+12][i]=bad[d+12][i-1]+(i+d<V[z].l||i+d>V[z].r);}
  for(int s=1;s<=n;s++){int lo=-n,hi=n,h=0;for(int t=s;t<=n&&t<s+12;t++){int z=a.a[t],w=t-s+1;lo=max(lo,V[z].l-t);hi=min(hi,V[z].r-t);for(int y:V[z].aX)if(ranker[y]<s)h=max(h,ranker[y]);ll0[w][s]=lo;rr[w][s]=hi;up[w][s]=h;}}
  for(int t=1;t<=n;t++){int h=n+1;for(int s=t;s>0&&s>t-12;s--){int z=a.a[s];for(int y:V[z].suc)if(ranker[y]>t)h=min(h,ranker[y]);down[t-s+1][s]=h;}}
 }
 void probe(int s,int t,int k,CreditMove& best){
  if(s-1<=k&&k<=t)return;
#ifdef SHOULDER_DIAGNOSTIC
  ++testedRep;
#endif
  int w=t-s+1,delta=k<t?k-s+1:k-t;if(delta<ll0[w][s]||delta>rr[w][s])return;ll coff;
  int o=po0[t]-po0[s-1],p=pp0[t]-pp0[s-1];
  if(k<s){if(up[w][s]>k||bad[12+w][s-1]!=bad[12+w][k])return;coff=ll(o)*(pp0[s-1]-pp0[k])-ll(po0[s-1]-po0[k])*p;}
  else{if(down[w][s]<=k||bad[12-w][k]!=bad[12-w][t])return;coff=ll(po0[k]-po0[t])*p-ll(o)*(pp0[k]-pp0[t]);}
#ifdef SHOULDER_DIAGNOSTIC
  ++geomRep;
#endif
  ll c=q->c+coff;if(c>B)return;
#ifdef SHOULDER_DIAGNOSTIC
  ++affordRep;
#endif
  int a=q->a[s-1],b=q->a[s],d=q->a[t],e=q->a[t+1],u=q->a[k],v=q->a[k+1];auto nedge=E[a][e]+E[u][b]+E[d][v]-E[a][b]-E[d][e]-E[u][v];int gain=q->g+nedge.g,risk=q->e+nedge.e;double val=bT::value(c,gain,risk);if(val>best.val)best={s,t,k,c,gain,risk,val};
 }
 bool run(const ab& parent,const vector<int>& ports,double deadline,ab& result){if(ports.empty()||cpu()>=deadline)return false;setup(parent);bool watch[N]{};for(int k:ports)watch[k]=true;CreditMove m{};
  for(int s=1;s<=n;s++){if(!(s&15)&&cpu()>=deadline)break;for(int t=s;t<=n&&t<s+12;t++){if(watch[s-1]||watch[t])for(int k=0;k<=n;k++)probe(s,t,k,m);else for(int k:ports)probe(s,t,k,m);}}
  if(!m.l)return false;result=parent;if(m.k<m.l)rotate(result.a+m.k+1,result.a+m.l,result.a+m.r+1);else rotate(result.a+m.l,result.a+m.r+1,result.a+m.k+1);result.assess();bool check=result.c==m.c&&result.g==m.g&&result.e==m.e&&bT::fK(result);
#ifdef SHOULDER_DIAGNOSTIC
  paiderr+=!check;
#endif
  return check;
 }
};static Recovery recovery;
static void combined(const ab& root,double end){
 banksize=0;double start=cpu();double first=end>1.e30?end:start+.48*(end-start);offer(root,first);controlWord=compoundWord=root;controlVal=compoundVal=root.value();novel=0;
#ifdef SHOULDER_DIAGNOSTIC
 nearBest=aloneBest=madeBest=-1e90;
#endif
 int successor[N]{},predecessor[N]{},nativeAt[N]{};for(int t=0;t<=n;t++){successor[root.a[t]]=root.a[t+1];predecessor[root.a[t+1]]=root.a[t];if(t)nativeAt[root.a[t]]=t;}
 ab intermediate[8];vector<int> seams[8],originalSeams;bool requested[N]{};int stored=0;PermPick descriptions[8];
 for(int h=0;h<banksize&&stored<8;h++){
  ab a;if(!make(root,banked[h],a))continue;bool dup=false;for(int z=0;z<stored;z++)if(!memcmp(a.a+1,intermediate[z].a+1,n*sizeof(int)))dup=true;if(dup)continue;
  vector<pair<int,int>> debt;for(int k=0;k<=n;k++){int u=a.a[k],v=a.a[k+1];if(successor[u]==v)continue;debt.push_back({price[u][successor[u]]+price[predecessor[v]][v]-2*price[u][v],k});}if(debt.empty())continue;sort(debt.rbegin(),debt.rend());for(int l=0;l<(int)debt.size()&&l<7;l++){int k=debt[l].second,u=a.a[k],v=a.a[k+1];seams[stored].push_back(k);for(int b:{k,u?nativeAt[u]:0,v?nativeAt[v]-1:n})if(!requested[b]){requested[b]=true;originalSeams.push_back(b);}}
  intermediate[stored]=a;descriptions[stored]=banked[h];++stored;
#ifdef SHOULDER_DIAGNOSTIC
  nearBest=max(nearBest,a.value());
#endif
  if(a.value()>controlVal){controlWord=a;controlVal=a.value();}
 }
#ifdef SHOULDER_DIAGNOSTIC
 branches=stored;
#endif
 double rootDeadline=end>1.e30?end:cpu()+.25*max(0.,end-cpu());ab z;
 if(recovery.run(root,originalSeams,rootDeadline,z)){
#ifdef SHOULDER_DIAGNOSTIC
  spendsingle=1;aloneBest=z.value();
#endif
  if(z.value()>controlVal){controlVal=z.value();controlWord=z;}}
 compoundWord=controlWord;compoundVal=controlVal;
 for(int h=0;h<stored;h++){if(cpu()>=end)break;double until=end>1.e30?end:cpu()+max(0.,end-cpu())/(stored-h);if(!recovery.run(intermediate[h],seams[h],until,z))continue;
#ifdef SHOULDER_DIAGNOSTIC
  ++repruns;madeBest=max(madeBest,z.value());
#endif
  if(z.value()>compoundVal+1.e-13){novel=1;compoundVal=z.value();compoundWord=z;
#ifdef SHOULDER_DIAGNOSTIC
   originWidth=descriptions[h].testWidth;originPin=descriptions[h].testPin;pickedX=descriptions[h].x;pickedY=descriptions[h].y;
#endif
  }}
}
