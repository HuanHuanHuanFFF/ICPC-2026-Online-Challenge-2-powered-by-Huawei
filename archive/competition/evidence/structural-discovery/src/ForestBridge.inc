// Research-only CF2291A: recent low-state pins -> general successor cover ->
// exact minimum-spanning-tree repair within a disjoint port dictionary ->
// window/precedence segment certificates -> new ports and full true scorer.
namespace ForestBridge {
using ptU=porttree::U;using porttree::Offer;using porttree::Basis;using porttree::Witness;
uint64_t rs=0x9f653d52a191fe1dULL;
unsigned rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return unsigned(rs>>13);}
int pick0(int k){return k?(static_cast<unsigned long long>(rnd())*unsigned(k)>>32):0;}
struct Stats {long long calls=0,epochs=0,pools=0,nodes=0,noTree=0,mst=0,ringSum=0,legal=0,unique=0,lower=0,witnessW=0,witnessD=0,fee=0,cuts=0,noBit=0,expands=0,liveExpand=0,novel=0,outNovel=0,rootWins=0,adopts=0,lowAdopts=0,invent=0,history=0;double paid=0,warmEnd=0;};
Stats st;Plan lastlow[12];unsigned short recentSucc[12][N]{};double grace=-1;int trialLimit=128;int lowcount=0,cursor=0,action=2,station=0;bool adaptive=true,historyMode=true,printLog=false;int sweepMode=0,layers=2;
void observe(const Plan& p){lastlow[cursor]=p;for(int j=0;j<=n;++j)recentSucc[cursor][p.a[j]]=p.a[j+1];cursor=(cursor+1)%12;if(lowcount<12)++lowcount;}
struct Context{
 const Plan& p;int pos[N]{},old[N]{},back[N]{},don[N]{},touched[N]{},touchCount=0;
 int cv[N],inv[N],focusA,focusB,all[N],alen=0,span=0,made=0,c0=0,stamp=0,mapping[N]{};
 double scale; // additive tangent merit in milli-quality units
 Context(const Plan& root,const Plan* parent):p(root),scale(max(1,root.g)*.000002){
  for(int i=0;i<=n;++i){int x=root.a[i],y=root.a[i+1];old[x]=y;back[y]=x;pos[x]=i;}
  if(parent)for(int i=0;i<=n;++i)don[parent->a[i]]=parent->a[i+1];
  else copy_n(old,n+1,don);
 }
 double val(int x,int y)const{return E[x][y].g-scale*E[x][y].e;}
 double wt(int x,int y)const{return val(x,cv[y])+val(y,cv[x])-val(x,cv[x])-val(y,cv[y]);}
 bool allowed(int x,int y)const{return x!=y&&(!x||!y||(!anc[x][y]&&V[x].l<V[y].r&&V[x].r+1>=V[y].l&&!(desc[x][y]&&(desc[x]&anc[y]).any())));}
 void remap(){for(int i=0;i<=n;++i)inv[cv[i]]=i;}
 void touch(int x){if(mapping[x]!=stamp){mapping[x]=stamp;touched[touchCount++]=x;}}
 void steal(int x,int h){int y=inv[h],v=cv[x];if(x==y||x==h)return;cv[x]=h;cv[y]=v;inv[h]=x;inv[v]=y;touch(x);touch(y);}
 void init(int phase){
  ++stamp;copy_n(old,n+1,cv);copy_n(back,n+1,inv);touchCount=0;made=0;c0=0;
  focusA=pick0(n+1);focusB=focusA;bool takeHist=historyMode&&(phase%4==1||phase%4==2);
  if(takeHist){
   struct Group{int k,x;double key;};vector<Group> set;bool seen[N]{};int use=0;
   for(int i=0;i<=n;++i){int x=p.a[i];if(seen[x]||don[x]==old[x])continue;int v=x,k=0;double sw=0;
    do{seen[v]=true;sw+=val(v,don[v])-val(v,old[v]);v=back[don[v]];++k;}while(v!=x);
    if(k>1&&k<128){double key=sw/(sqrt(k)+1.)+(int(pick0(30001))-15000);set.push_back({k,x,key});}}
   if(!set.empty()){
    sort(set.begin(),set.end(),[](const Group&a,const Group&b){return a.key>b.key;});
    int count=std::min<int>(1+(phase%4==2),set.size());
    for(int j=0;j<count;++j){int at=j+(pick0(min<int>(3,set.size()-j)));swap(set[j],set[at]);int x=set[j].x,v=x;
     do{cv[v]=don[v];touch(v);v=back[don[v]];}while(v!=x);++use;}remap();
    int x=touched[pick0(touchCount)];focusA=pos[x];focusB=pos[back[cv[x]]];made=use;st.history+=use;
   }
  }
  if(!made){
   // Select raw desired directed adjacency from current graph only. Sample both
   // local and far, no ban merely because its intermediate cover is illegal.
   int x=p.a[focusA];double best=-1e99;int b=-1;
   for(int z=0;z<72;++z){int j=z%3?std::clamp(focusA+int(pick0(83))-41,0,n):pick0(n+1);int v=p.a[j],y=old[v];
    if(j==focusA||!allowed(x,y))continue;
    double s=val(x,y)-.5*val(x,old[x])-.5*val(v,y)-155.*sqrt(double(abs(focusA-j)))+pick0(8500);
    if(s>best)best=s,b=j;}
   if(b<0)b=(focusA+n/2+1)%(n+1);focusB=b;
   if(phase%4!=0){steal(x,old[p.a[b]]);made=1;++st.invent;
    if(phase%4==3){int dep=1+pick0(3);for(int j=0;j<dep;++j){int i0=rnd()&1?focusA:focusB;
     int i1=(i0==focusA)?focusB:focusA;int u=p.a[std::clamp(i0+int(pick0(11))-5,0,n)],v=p.a[std::clamp(i1+int(pick0(11))-5,0,n)];
     if(allowed(u,old[v])&&u!=v){steal(u,old[v]);++st.invent;}}}}
  }
  span=std::min(19,4+pick0(12));bool emit[N]{};alen=0;
  auto add=[&](int j){if(j<0||j>n)return;int x=p.a[j];if(!emit[x])emit[x]=true,all[alen++]=x;};
  for(int j=-span;j<=span;++j){add(focusA+j);add(focusB+j);}
  for(int h=0;h<touchCount;++h){int i=pos[touched[h]];add(i);add(i-1);add(i+1);}
  for(int i=0;i<5;++i)add(pick0(n+1));
 }
 vector<pair<int,int>> guide,red;bool factored=false;
 void circuit(){
  // Directed tail walk in the *original* raw graph, not a later record:
  // if c_i is the tail, the open arc targets old successor of c_{i+1}.
  // Closes into a row permutation, not necessarily a physical route.
  int k=3+pick0(7),C[12],length=1;bool marked[N]{};C[0]=p.a[focusA];marked[C[0]]=true;
  for(int j=1;j<k;++j){double mx=-1e99;int best=-1,x=C[j-1];for(int z=0;z<38;++z){
    int mid=(z&1)?focusA:focusB;int at=z%7?std::clamp(mid+int(pick0(33))-16,0,n):pick0(n+1);int y=p.a[at];
    if(marked[y]||!allowed(x,old[y]))continue;
    double g=val(x,old[y])-.55*val(x,old[x])-.45*val(y,old[y])+pick0(23000);
    if(j+1==k){if(!allowed(y,old[C[0]]))g-=55000;g+=.75*(val(y,old[C[0]])-val(y,old[y]));}
    if(g>mx)mx=g,best=y;}
   if(best<0)break;C[length++]=best;marked[best]=true;}
  if(length<3)return;for(int i=0;i<length;++i)cv[C[i]]=old[C[(i+1)%length]],touch(C[i]);remap();
 }
 bool factor(int phase){
  guide.clear();red.clear();if(phase%7==0){copy_n(old,n+1,cv);circuit();}
  int sigma[N],seen[N]{};for(int x=0;x<=n;++x)sigma[x]=back[cv[x]];
  std::vector<std::vector<int>> cycles;for(int x=0;x<=n;++x)if(!seen[x]&&sigma[x]!=x){
   vector<int> z;int y=x;do{z.push_back(y);seen[y]=1;y=sigma[y];}while(y!=x);if(z.size()>1)cycles.push_back(std::move(z));}
  // Chosen seed tuple is independent of any future endpoint. A huge group is
  // kept only if it fits BOTH finite dictionaries; never silently truncate it.
  copy_n(old,n+1,cv);
  for(auto& z:cycles){int m=int(z.size());if(m/2+(int)guide.size()>37||m/2+(int)red.size()>37)continue;
   int c0=pick0(m),c1=c0;double high=-1e100;
   for(int at=0;at<min(m,9);++at){int f=(c0+at)%m;double key=0;for(int j=0;j<m;++j){
     int x=z[j],y=z[(f+1-j+m)%m];key+=val(x,old[y])-(allowed(x,old[y])?0.:34000.);
     key-=100.*sqrt(abs(pos[x]-pos[y]));}
    key+=pick0(3500);if(key>high)high=key,c1=f;}
   for(int j=0;j<m;++j){int x=z[j],y=z[(c1+1-j+m)%m],b=z[(c1-j+m)%m];
    cv[x]=old[y];if(x<y)red.emplace_back(x,y);if(x<b)guide.emplace_back(x,b);}
  }
  remap();return !guide.empty()||!red.empty();
 }
 void flip(const vector<Offer>& op,ptU take){
  int h[N];iota(h,h+n+1,0);for(ptU z=take;z;z&=z-1){int j=__builtin_ctzll(z);swap(h[op[j].x],h[op[j].y]);}
  for(int x=0;x<=n;++x)cv[x]=old[h[x]];remap();guide.clear();
  for(auto [x,y]:red)guide.emplace_back(h[x],h[y]);
 }

 struct Ranked{double r;int x,y;};
 vector<Offer> pool(){
  vector<Ranked> cand;cand.reserve(alen*(alen-1)/2);int offsets=focusB-focusA;
  for(int i=0;i<alen;i++){int x=all[i];for(int j=i+1;j<alen;++j){int y=all[j];if(x==cv[y]||y==cv[x])continue;
    // Joint position/precedence are highly nonadditive: this score is ONLY an ordering.
    int gap=abs(pos[x]-pos[y]),err=std::min(gap,abs(gap-abs(offsets)));
    double w=wt(x,y),noise=pick0(6200);double key=w-1250.*sqrt(err)+noise;
    if(!allowed(x,cv[y])||!allowed(y,cv[x]))key-=43000.;
    if(historyMode){key+=6000.*(don[x]==cv[y]&&cv[x]!=don[x]);key+=6000.*(don[y]==cv[x]&&cv[y]!=don[y]);}
    cand.push_back({key,x,y});}}
  int limit=min<int>(cand.size(),std::max(150,alen*5));if(limit<(int)cand.size()){
   nth_element(cand.begin(),cand.begin()+limit,cand.end(),[](auto&a,auto&b){return a.r>b.r;});cand.resize(limit);}
  sort(cand.begin(),cand.end(),[](const auto&a,const auto&b){return a.r>b.r;});
  vector<Offer> ret;bool used[N]{};for(auto [x,y]:guide){used[x]=used[y]=true;ret.push_back({x,y,wt(x,y)});}int want=std::min<int>(48,ret.size()+8+pick0(14));
  for(auto a:cand){if(used[a.x]||used[a.y])continue;used[a.x]=used[a.y]=1;ret.push_back({a.x,a.y,wt(a.x,a.y)});if((int)ret.size()>=want)break;}
  return ret;
 }
 bool extra(vector<Offer>& o,const Basis& b,ptU z,const int*a,const Witness& w,bool disconnected){
  // One new pair of unused raw tails. In the topology case they must cross a
  // cut no old pool member can cross. In the path case one old tail on the
  // no-good segment is explicitly opened. This is a support change, not pruning.
  bool used[N]{};for(auto h:o)used[h.x]=used[h.y]=true;
  if((int)o.size()+1>=porttree::K)return false;
  int comp[N],groups=0;porttree::DSU d;
  if(disconnected){std::fill_n(comp,n+1,-1);for(int i=0;i<=n;++i)if(comp[i]<0){int u=i;do{comp[u]=groups;u=b.succ(u,z);}while(u!=i);++groups;}
   iota(d.a.begin(),d.a.begin()+groups,0);for(auto h:o)d.merge(comp[h.x],comp[h.y]);
   for(int i=0;i<=n;++i)comp[i]=d.p(comp[i]);}
  int eligible[N],ec=0;
  if(disconnected){for(int i=0;i<=n;i++)if(!used[i])eligible[ec++]=i;}
  else for(int i=w.L;i<w.R;i++)if(!used[a[i]])eligible[ec++]=a[i];
  if(!ec)return false;
  double best=-1e99;int u=-1,v=-1;
  // random small front of witness candidates, partners include both signed
  // sides of the conflicting segment and all-graph draws outside inventory.
  for(int i=0;i<min(ec,12);++i){int c=i+pick0(ec-i);swap(eligible[i],eligible[c]);int x=eligible[i];
   for(int t=0;t<85;++t){int y;
    if(t<36&&!disconnected){int h=(t&1)?w.L:w.R;y=a[std::clamp(h+int(pick0(21))-10,0,n)];}
    else if(t<53)y=all[pick0(alen)];else y=pick0(n+1);
    if(x==y||used[y]||x==cv[y]||y==cv[x]||(disconnected&&comp[x]==comp[y]))continue;
    double s=wt(x,y)+pick0(9000)-140.*sqrt(abs(pos[x]-pos[y]));if(!allowed(x,cv[y])||!allowed(y,cv[x]))s-=52000.;
    if(s>best)best=s,u=x,v=y;}}
  if(u<0)return false;o.push_back({u,v,wt(u,v)});++st.expands;return true;
 }
};
struct Choice{Plan out{};double value=-1e100;int novel=0,expanded=0,moved=0;};
int inventoryNew(const Plan& q,const int*old){int nh=0;for(int j=0;j<=n;++j){int x=q.a[j],y=q.a[j+1];if(y==old[x])continue;
 bool found=false;for(int k=0;k<lowcount;++k)if(recentSucc[k][x]==y){found=true;break;}
 nh+=!found;}return nh;}
bool run(Plan& out,const Plan& root,double until,int phase){
 double begin=cpu();if(n<7||until<=begin+.0002)return false;++st.calls;
 const Plan* donor=lowcount?&lastlow[(cursor+11-pick0(lowcount))%12]:nullptr;
 Context t(root,donor);Choice choice{};std::uint64_t seen[256]{};int seenSize=0;
 int trial=0;while(cpu()<until-.00025&&trial<trialLimit){++st.epochs;int idx=phase+trial++;t.init(idx);t.guide.clear();bool two=layers>=2&&t.factor(idx);
  for(int side=0;side<1+int(two);++side){auto o=t.pool();Basis b;double keyBest=-1e100;vector<Offer> basisBest;ptU maskBest=0;
  for(int aug=0;aug<3&&cpu()<until-.00012;++aug){if(!b.init(n,t.cv,o))break;++st.pools;
   struct State{ptU on=0,off=0;};State stack[96]{};int sp=1,examined=0;bool expanded=false;
   while(sp&&examined++<23&&cpu()<until){auto [on,off]=stack[--sp];auto h=b.solve(on,off);++st.nodes;
    if(!h.ok){++st.noTree;if(!on&&!off&&adaptive&&aug<2&&t.extra(o,b,b.pos,nullptr,Witness{},true)){expanded=true;break;}continue;}
    st.ringSum+=h.rings;st.mst+=h.joins>0;
    Plan q=root;if(!b.route(h.mask,q.a))continue;
    auto w=porttree::witness(b,q.a,b.full&~(on|off),[](int x){return make_pair(V[x].l,V[x].r);},
        [](int x,auto emit){for(int v:V[x].pre)emit(v);});
    ptU mask=w.choices;
    if(two&&side==0){double rank=0;
      if(w.kind)rank=-1e9-w.total*.2e5-w.R+w.L;
      else{q.assess();rank=q.c>B?-1e8-double(q.c-B)*invB*1e5:q.value();}
      if(rank>keyBest){keyBest=rank;basisBest=o;maskBest=h.mask;}}
    if(w.kind){st.witnessW+=w.kind==1;st.witnessD+=w.kind==2;st.cuts++;st.noBit+=!mask;
     if(adaptive&&aug<2&&examined<=2&&(!mask||__builtin_popcountll(mask)<=2)&&t.extra(o,b,h.mask,q.a,w,false)){expanded=true;break;}}
    else{
     q.assess();if(q.c>B)++st.fee;
     else {++st.legal;int moved=0,other=0;uint64_t hash=1469598103934665603ULL;for(int j=1;j<=n;++j){moved+=q.a[j]!=root.a[j];other+=t.don[q.a[j-1]]!=q.a[j];hash=(hash^q.a[j])*1099511628211ULL;}
      if(moved&&other){bool dup=false;for(int s=0;s<seenSize;++s)if(seen[s]==hash)dup=true;
       if(!dup){if(seenSize<256)seen[seenSize++]=hash;++st.unique;double v=q.value();st.lower+=v<root.value()-1e-13;
        if(v>choice.value){choice.out=q;choice.value=v;choice.moved=moved;choice.expanded=aug>0;}}}}
     mask=b.full&~(on|off);
    }
    if(!mask)continue;
    // Selectivity is heuristic: finite stack/node/time limits, so not an exact
    // constrained optimizer. Only the physical-oracle and no-good lemmas are exact.
    int ids[porttree::K],ct=0;for(ptU r=mask;r;r&=r-1)ids[ct++]=__builtin_ctzll(r);
    for(int i=0;i<min(5,ct);++i){int v=i;
     for(int j=i+1;j<ct;j++)if(std::abs(o[ids[j]].w)<std::abs(o[ids[v]].w))v=j;swap(ids[i],ids[v]);}
    State next[5];int add=0;for(int i=0;i<ct&&i<5;++i){ptU e=ptU(1)<<ids[i];
     if(h.mask&e){next[add++]={on,off|e};on|=e;}else{next[add++]={on|e,off};off|=e;}}
    while(add&&sp<95)stack[sp++]=next[--add];
   }
   if(!expanded)break;
  }
  if(!two||side||keyBest<-1e90)break;t.flip(basisBest,maskBest);
  }
 }
 bool got=choice.value>-1e90;if(got){out=choice.out;st.liveExpand+=choice.expanded;st.rootWins+=choice.value>root.value()+1e-13;
  if(printLog){choice.novel=inventoryNew(out,t.old);st.outNovel+=choice.novel;} }
 st.paid+=cpu()-begin;
 if(printLog)fprintf(stderr,"PFGEN %d %d %d %d %d %d %.12f %.12f %.8f\n",phase,trial,int(got),choice.moved,choice.novel,choice.expanded,root.value(),got?choice.value:root.value(),cpu()-begin);
 return got;
}
}
