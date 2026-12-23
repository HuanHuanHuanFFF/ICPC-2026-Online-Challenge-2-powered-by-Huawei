#include <bits/stdc++.h>
#include "../../geometry/fee-conditioned-blocks/native_problem.hpp"
using namespace std;
using W=__int128_t;
struct Move{int a,b,k=-1,l=-1,side=0,do_=0,dp=0;I c=0,g=0,r=0;W t=0,o1=0,o2=0; bool long_=0,ok=0;};
struct Win{I count=0,gen=0,geom=0,fee=0,contact=0,unlock=0,tangentPositive=0,proved=0; int i=-1,j=-1; I c=0,g=0,r=0; long double gain=0;};
struct Lift{
 const Graph& src; Graph g; int width,phase;vector<vector<int>> blocks;vector<int> start,identity;
 explicit Lift(const Graph& f,const vector<int>& root,int w,int ph):src(f),g(f),width(w),phase(ph){
  if(w<1||w>f.n||ph<0||ph>=w)throw runtime_error("invalid word grid");
  auto add=[&](int i,int len){start.push_back(i);blocks.emplace_back(root.begin()+i,root.begin()+i+len);};
  int x=0;while(x<ph&&x<f.n){add(x++,1);}int first=blocks.size();
  while(x+w<=f.n){add(x,w);x+=w;}int past=blocks.size();while(x<f.n)add(x++,1);
  int n=blocks.size();g.n=n;g.Q=f.Q;g.o.assign(n,0);g.p.assign(n,0);g.q.assign(n,0);g.lo.resize(n);g.hi.resize(n);g.G.resize(n*n);g.R.resize(n*n);g.in.assign(n,{});g.out.assign(n,{});
  vector<int> label(f.n);identity.resize(n);iota(identity.begin(),identity.end(),0);
  for(int i=0;i<n;i++){int lo=0,hi=f.n-1;for(int k=0;k<(int)blocks[i].size();k++){int v=blocks[i][k];label[v]=i;g.o[i]+=f.o[v];g.p[i]+=f.p[v];lo=max(lo,f.lo[v]-k);hi=min(hi,f.hi[v]-k);}
   if(i<first||i>=past)g.lo[i]=g.hi[i]=i;
   else{g.lo[i]=lower_bound(start.begin()+first,start.begin()+past,lo)-start.begin();g.hi[i]=upper_bound(start.begin()+first,start.begin()+past,hi)-start.begin()-1;}
   if(!(g.lo[i]<=i&&i<=g.hi[i]))throw runtime_error("macro root window");
  }
  vector<char> seen(n*n,0);for(int a=0;a<f.n;a++)for(int b:f.out[a]){int i=label[a],j=label[b];if(i!=j&&!seen[i*n+j]){seen[i*n+j]=1;g.out[i].push_back(j);g.in[j].push_back(i);}}
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){int a=blocks[i].back(),b=blocks[j].front();g.G[i*n+j]=f.G[a*f.n+b];g.R[i*n+j]=f.R[a*f.n+b];}
 }
 bool inside(const vector<int>&pi)const{for(int k=0;k<(int)blocks.size();k++)if((int)blocks[k].size()!=width&&pi[k]!=k)return false;return true;}
 vector<int> decode(const vector<int>&pi)const{vector<int>r;r.reserve(src.n);for(int i:pi)r.insert(r.end(),blocks[i].begin(),blocks[i].end());return r;}
};
struct Prof{
 const Graph& f; const Lift* lift; bool directed; vector<int> root; Raw base; int n; I B,X; long double baseScore; vector<int> vO,vP; vector<I> O,P;vector<char>D;vector<int> gs,rs;vector<vector<int>> succ,pred,incident;vector<Move> m;vector<int> byT,byLong,byG,byGL,rankG,rankGL; int maxO=0,maxP=0,cut;map<string,Win> out;I allWindow=0,hardD=0,largeD=0,twoD=0,mixedD=0,geomSingles=0,feasSingles=0,positiveSingleTangents=0,positiveSingles=0,allNCtested=0,allContact=0;Win one,oneL;
 Raw actual(const vector<int>& perm)const{if(!lift)return f.literal(perm);Raw z=lift->src.literal(lift->decode(perm));z.ok=z.ok&&lift->inside(perm);return z;}
 long double realScore(const Raw&z)const{return lift?lift->src.score(z):f.score(z);}
 explicit Prof(const Graph&gg,const vector<int>&rr,const Lift* vf=nullptr,bool directional=true):f(gg),lift(vf),directed(directional),root(rr),n(gg.n),B(gg.B),cut(vf?(max(8,vf->src.n/16)+vf->width-1)/vf->width:max(8,gg.n/16)){
 base=actual(root);if(!base.ok||base.c>B)throw runtime_error("frozen root not native feasible");X=f.Q+base.g;baseScore=realScore(base);
 vO.resize(n);vP.resize(n);O.assign(n+1,0);P.assign(n+1,0);D.assign(n*n,0);gs.resize(n*n);rs.resize(n*n);succ.resize(n);pred.resize(n);incident.resize(n);vector<int> rank(n);
 for(int a=0;a<n;a++){rank[root[a]]=a;vO[a]=f.o[root[a]];vP[a]=f.p[root[a]];O[a+1]=O[a]+vO[a];P[a+1]=P[a]+vP[a];}
 for(int a=0;a<n;a++){int x=root[a];for(int y:f.out[x]){int b=rank[y];assert(a<b);if(!D[a*n+b]){D[a*n+b]=1;succ[a].push_back(b);pred[b].push_back(a);}}for(int b=0;b<n;b++){gs[a*n+b]=f.G[x*n+root[b]];rs[a*n+b]=f.R[x*n+root[b]];}}
 for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){int x=root[a],y=root[b];if(b>f.hi[x]||a<f.lo[y])continue;allWindow++;if(D[a*n+b]){hardD++;continue;}
  Move z;z.a=a;z.b=b;z.long_=b-a>=cut;
  auto add=[&](int t){if(t<=a||t>=b||t==z.k||t==z.l)return;if(z.k<0)z.k=t;else if(z.l<0)z.l=t;else z.k=n;};
  for(int t:succ[a]){add(t);if(z.k==n)break;}if(z.k!=n)for(int t:pred[b]){add(t);if(z.k==n)break;}
  if(z.k==n){largeD++;continue;}if(z.l>=0){twoD++;if(directed)continue;}if(z.k>=0&&z.l<0){if(D[a*n+z.k]&&D[z.k*n+b]){mixedD++;if(directed)continue;}else z.side=D[a*n+z.k]?1:-1;} z.do_=vO[b]-vO[a];z.dp=vP[b]-vP[a];maxO=max(maxO,abs(z.do_));maxP=max(maxP,abs(z.dp));
  z.c=1LL*vO[b]*vP[a]-1LL*vO[a]*vP[b]+1LL*z.do_*(P[b]-P[a+1])-1LL*z.dp*(O[b]-O[a+1]); W loss1=0,loss2=0;
  for(int k:{a-1,a,b-1,b}){if(k<0||k>=n-1||((b==a+1)&&k==a&&k==b-1))continue;int u=mate(z,k),v=mate(z,k+1);I h=gs[u*n+v]-gs[k*n+k+1],r=rs[u*n+v]-rs[k*n+k+1];z.g+=h;z.r+=r; W val=tangent(0,h,r);if(val<loss1){loss2=loss1;loss1=val;}else if(val<loss2)loss2=val;}
  if(b==a+1){I h=gs[b*n+a]-gs[a*n+b],r=rs[b*n+a]-rs[a*n+b];z.g+=h;z.r+=r;W val=tangent(0,h,r);if(val<loss1){loss2=loss1;loss1=val;}else if(val<loss2)loss2=val;}
  z.t=tangent(z.c,z.g,z.r);z.o1=z.t-loss1;z.o2=z.t-loss1-loss2;
  if(z.k<0){geomSingles++;if(base.c+z.c<=B){z.ok=true;feasSingles++;if(z.t>0)positiveSingleTangents++;long double gain=delta(z.c,z.g,z.r);
    if(gain>1e-12L){positiveSingles++;if(gain>one.gain){one.gain=gain;one.i=m.size();}if(z.long_&&gain>oneL.gain){oneL.gain=gain;oneL.i=m.size();}}}}
  incident[a].push_back(m.size());incident[b].push_back(m.size());m.push_back(z);
 }
 byT.resize(m.size());iota(byT.begin(),byT.end(),0);sort(byT.begin(),byT.end(),[&](int i,int j){return m[i].t!=m[j].t?m[i].t>m[j].t:i<j;});
 rankG.assign(m.size(),INT_MAX);rankGL=rankG;
 for(int i:byT){if(m[i].long_)byLong.push_back(i);if(m[i].ok){rankG[i]=byG.size();byG.push_back(i);if(m[i].long_){rankGL[i]=byGL.size();byGL.push_back(i);}}}
 for(const string label:{"all","long","no_contact","long_no_contact","both_not_improving","long_both_not_improving","D_unlocked","budget_unlocked","both_illegal","positive_det_essential","naive","naive_long","seed64","seed64_long","seedopen1","seedopen1_long","seedopen2","seedopen2_long"})out[label];
 }
 W tangent(I c,I g,I r)const{return W(B)*500000*g-W(max<I>(1,X))*(W(500000)*c+W(B)*r);}
 static int mate(const Move&x,int p){return p==x.a?x.b:p==x.b?x.a:p;}
 static bool has(const Move&x,int p){return p==x.a||p==x.b;}
 static bool share(const Move&x,const Move&y){return has(x,y.a)||has(x,y.b);}
 static bool touches(const Move&x,const Move&y){return abs(x.a-y.a)==1||abs(x.a-y.b)==1||abs(x.b-y.a)==1||abs(x.b-y.b)==1;}
 bool geoWeak(const Move&x,const Move&y)const{
  if(share(x,y))return false;
  if((x.k>=0&&!has(y,x.k))||(x.l>=0&&!has(y,x.l))||(y.k>=0&&!has(x,y.k))||(y.l>=0&&!has(x,y.l)))return false;
  for(int p:{x.a,x.b})for(int q:{y.a,y.b}){
   int u=mate(x,p),v=mate(y,q);
   if(D[p*n+q]&&u>=v)return false;if(D[q*n+p]&&v>=u)return false;
  }return true;
 }
 bool geo(const Move&x,const Move&y)const{
  if(!directed)return geoWeak(x,y);
  if(share(x,y))return false;const Move*u=&x,*v=&y;if(u->a>v->a)swap(u,v);
  if(u->b<v->a||v->b<u->b)return u->k<0&&v->k<0;
  return (u->k<0||(u->k==v->a&&u->side==1))&&(v->k<0||(v->k==u->b&&v->side==-1))&&!D[u->a*n+v->b];
 }
 void joint(const Move&x,const Move&y,I&c,I&g,I&r,I&k,bool ct)const{
  I det=1LL*x.do_*y.dp-1LL*x.dp*y.do_;k=0;
  if(x.a<y.a&&y.a<x.b&&x.b<y.b)k=det;else if(y.a<x.a&&x.a<y.b&&y.b<x.b)k=-det;
  c=x.c+y.c+k;g=x.g+y.g;r=x.r+y.r;if(!ct)return;
  auto corr=[&](const vector<int>&h,int u,int v,int nu,int nv){return h[nu*n+nv]-h[nu*n+v]-h[u*n+nv]+h[u*n+v];};
  for(int a:{x.a,x.b})for(int b:{y.a,y.b}){
   if(a+1==b){g+=corr(gs,a,b,mate(x,a),mate(y,b));r+=corr(rs,a,b,mate(x,a),mate(y,b));}
   if(b+1==a){g+=corr(gs,b,a,mate(y,b),mate(x,a));r+=corr(rs,b,a,mate(y,b),mate(x,a));}
  }
 }
 long double delta(I c,I g,I r)const{
  if(X>0){if(X+g==0)return -baseScore;return baseScore*expm1l(log1pl((long double)g/X)-(long double)c/B-(long double)r/500000);}
  return realScore({base.c+c,base.g+g,base.r+r,true})-baseScore;
 }
 void keep(Win&w,int i,int j,I c,I g,I r,long double gain){
  w.count++;if(gain>w.gain+1e-18L||(fabsl(gain-w.gain)<=1e-18L&&make_pair(i,j)<make_pair(w.i,w.j))){w.i=i;w.j=j;w.c=c;w.g=g;w.r=r;w.gain=gain;}
 }
 bool nt(const Move&x)const{return !x.ok||delta(x.c,x.g,x.r)<=1e-12L;}
 void reportPair(int i,int j,bool ct,const string&scope){
  Win&w=out[scope];w.gen++;const Move&x=m[i];const Move&y=m[j];if(!geo(x,y))return;w.geom++;I c,g,r,k;joint(x,y,c,g,r,k,ct);if(base.c+c>B)return;w.fee++;if(ct)w.contact++;if(x.k>=0||y.k>=0)w.unlock++;
  if(X>0&&tangent(c,g,r)<=0)return;w.tangentPositive++;long double gain=delta(c,g,r);if(gain<=1e-12L)return;keep(w,i,j,c,g,r,gain);
  if(scope!="all")return;auto put=[&](const char*s){keep(out[s],i,j,c,g,r,gain);};
  bool L=x.long_&&y.long_;if(L)put("long");if(!ct){put("no_contact");if(L)put("long_no_contact");}
  if(nt(x)&&nt(y)){put("both_not_improving");if(L)put("long_both_not_improving");}
  if(x.k>=0||y.k>=0)put("D_unlocked");if((base.c+x.c>B||base.c+y.c>B))put("budget_unlocked");
  if(!x.ok&&!y.ok)put("both_illegal");if(k<0&&(base.c+c-k>B||delta(c-k,g,r)<=1e-12L))put("positive_det_essential");
 }
 void exact(){
  vector<int> vis(m.size(),-1);auto emit=[&](int i,int j){if(j<=i||vis[j]==i)return;vis[j]=i;if(share(m[i],m[j]))return;allContact++;reportPair(i,j,true,"all");};
  for(int i=0;i<(int)m.size();i++){const Move&x=m[i];for(int a:{x.a-1,x.a+1,x.b-1,x.b+1})if(0<=a&&a<n)for(int j:incident[a])emit(i,j);
   W H=W(max<I>(1,X))*500000*(I(abs(x.do_))*maxP+I(abs(x.dp))*maxO);
   for(int j:byT){if(X>0&&x.t+m[j].t+H<=0)break;if(j<=i||vis[j]==i||share(x,m[j]))continue;allNCtested++;reportPair(i,j,false,"all");}
  }
 }
 void bounded(bool L,string tag,int K,int mask,int benchMode=0){
  const auto&all=L?byLong:byT;auto& G=L?byGL:byG;vector<int> anchors=all;
  if(mask==0)anchors=G;
  if(mask==1||mask==2)sort(anchors.begin(),anchors.end(),[&](int i,int j){auto a=mask==1?m[i].o1:m[i].o2,b=mask==1?m[j].o1:m[j].o2;return a!=b?a>b:i<j;});
  if(int(anchors.size())>K)anchors.resize(K);if(benchMode==1){
   for(size_t ii=0;ii<anchors.size();ii++)for(size_t jj=ii+1;jj<anchors.size();jj++){int i=anchors[ii],j=anchors[jj];if(i>j)swap(i,j);if(!share(m[i],m[j]))reportPair(i,j,touches(m[i],m[j]),tag);}return;
  }
  vector<int> order(m.size(),INT_MAX),vis(m.size(),-1);for(int k=0;k<(int)anchors.size();k++)order[anchors[k]]=k;
  for(int id=0;id<(int)anchors.size();id++){int i=anchors[id];auto&x=m[i];auto emit=[&](int j){if(j==i||(L&&!m[j].long_)||vis[j]==id||share(x,m[j]))return;
    // Strong-anchor pairs reached from a non-commutative blocker/shortlist rule may have been absent in the reverse orientation. Retain duplicates only across different anchors in operation counts.
    vis[j]=id;int u=i,v=j;if(u>v)swap(u,v);reportPair(u,v,touches(m[u],m[v]),tag);
   };
   for(int k=0;k<min<int>(K,all.size());k++)emit(all[k]);
   for(int a:{x.a-1,x.a+1,x.b-1,x.b+1,x.k,x.l})if(0<=a&&a<n)for(int j:incident[a])emit(j);
  }
 }
 void validateMicro(){
  for(int a=0;a<n;a++)for(int b=a+1;b<n;b++)for(int d=0;d<n;d++)for(int e=d+1;e<n;e++){
   if(make_pair(a,b)>=make_pair(d,e)||a==d||a==e||b==d||b==e)continue;int ix=-1,iy=-1;
   for(int i:incident[a])if(m[i].a==a&&m[i].b==b)ix=i;for(int i:incident[d])if(m[i].a==d&&m[i].b==e)iy=i;
   vector<int> rr=root;swap(rr[a],rr[b]);swap(rr[d],rr[e]); Raw z=actual(rr);
   bool ok=ix>=0&&iy>=0&&geo(m[ix],m[iy]);if(ok!=z.ok)throw runtime_error("geometry mismatch");if(ix>=0&&iy>=0&&geoWeak(m[ix],m[iy])!=ok)throw runtime_error("two geometries disagree");
   if(ix<0||iy<0)continue;I c,g,r,k;joint(m[ix],m[iy],c,g,r,k,touches(m[ix],m[iy]));if(z.c!=base.c+c||z.g!=base.g+g||z.r!=base.r+r)throw runtime_error("raw delta mismatch");
  }
 }
 string orderJson(const Move&x)const{return "["+to_string(x.a)+","+to_string(x.b)+"]";}
 void dump(ostream&o){
  auto sb=[&](const Win&s){return s.i<0?string("null"):orderJson(m[s.i]);};
  I disjoint=I(m.size())*(I(m.size())-1)/2;for(auto&v:incident)disjoint-=I(v.size())*(I(v.size())-1)/2;
  o<<setprecision(18)<<"{\"disjoint_pairs_in_pool\":"<<disjoint<<",\"physical_n\":"<<(lift?lift->src.n:n)<<",\"equal_word_width\":"<<(lift?lift->width:1)<<",\"grid_phase\":"<<(lift?lift->phase:0)<<",\"n\":"<<n<<",\"cut\":"<<cut<<",\"base\":"<<baseScore<<",\"C\":"<<base.c<<",\"B\":"<<B<<",\"X\":"<<X<<",\"window_swaps\":"<<allWindow<<",\"internal_D_rejected\":"<<hardD<<",\"three_blockers_rejected\":"<<largeD<<",\"two_blockers\":"<<twoD<<",\"two_directions_one_blocker\":"<<mixedD<<",\"directional_gate\":"<<int(directed)<<",\"pool\":"<<m.size()<<",\"geometric_singles\":"<<geomSingles<<",\"paid_singles\":"<<feasSingles<<",\"positive_single_tangents\":"<<positiveSingleTangents<<",\"positive_singles\":"<<positiveSingles<<",\"single_gain\":"<<one.gain<<",\"single_move\":"<<sb(one)<<",\"long_single_gain\":"<<oneL.gain<<",\"contact_generated_unique\":"<<allContact<<",\"no_contact_not_cert_pruned\":"<<allNCtested<<",\"modes\":{";
  bool first=true;for(auto&[nm,w]:out){if(!first)o<<',';first=false;o<<'\"'<<nm<<"\":{\"proposed\":"<<w.gen<<",\"geom\":"<<w.geom<<",\"paid\":"<<w.fee<<",\"contact\":"<<w.contact<<",\"D_unlocked\":"<<w.unlock<<",\"positive_tangent_after_feasibility\":"<<w.tangentPositive<<",\"positive_proposals\":"<<w.count<<",\"gain\":"<<w.gain;
   if(w.i>=0){const auto&x=m[w.i];const auto&y=m[w.j];auto rr=root;swap(rr[x.a],rr[x.b]);swap(rr[y.a],rr[y.b]);Raw z=actual(rr);if(!z.ok||z.c>B||z.c!=base.c+w.c||z.g!=base.g+w.g||z.r!=base.r+w.r||fabsl(realScore(z)-baseScore-w.gain)>1e-11L)throw runtime_error("winner full check mismatch");
    I c,g,r,k;joint(x,y,c,g,r,k,touches(x,y));o<<",\"moves\":["<<orderJson(x)<<','<<orderJson(y)<<"],\"delta_C\":"<<c<<",\"delta_G\":"<<g<<",\"delta_R\":"<<r<<",\"fee_interaction\":"<<k<<",\"G_interaction\":"<<g-x.g-y.g<<",\"R_interaction\":"<<r-x.r-y.r<<",\"physical_blocks\":[["<<(lift?lift->start[x.a]:x.a)<<','<<(lift?lift->start[x.b]:x.b)<<','<<(lift?lift->width:1)<<"],["<<(lift?lift->start[y.a]:y.a)<<','<<(lift?lift->start[y.b]:y.b)<<','<<(lift?lift->width:1)<<"]],\"single_dC\":["<<x.c<<','<<y.c<<"],\"single_dG\":["<<x.g<<','<<y.g<<"],\"single_dR\":["<<x.r<<','<<y.r<<"],\"single_geometric\":["<<int(x.k<0)<<','<<int(y.k<0)<<"],\"single_scores_ignoring_constraints\":["<<delta(x.c,x.g,x.r)<<','<<delta(y.c,y.g,y.r)<<"],\"single_paid_ranks\":["<<(x.ok?rankG[w.i]+1:-1)<<','<<(y.ok?rankG[w.j]+1:-1)<<']';}
   o<<'}';}o<<"}}\n";
 }
};
int main(int argc,char**argv){if(argc<3){cerr<<"bridge RAW.in ROOT.out [micro|fast|all] [anchor-count]\n";return 2;}try{
 ifstream in(argv[1]),rr(argv[2]);Graph f(in);vector<int>s(f.n);for(int&i:s){rr>>i;--i;}if(!rr)throw runtime_error("read root");
 int width=argc>=6?stoi(argv[5]):1,phase=argc>=7?stoi(argv[6]):0;optional<Lift> lift;if(width!=1)lift.emplace(f,s,width,phase);Prof p(lift?lift->g:f,lift?lift->identity:s,lift?&*lift:nullptr,argc<8||string(argv[7])!="weak");string mode=argc>=4?argv[3]:"all";int K=argc>=5?stoi(argv[4]):64;if(mode=="micro")p.validateMicro();if(mode!="fast")p.exact();
 for(bool l:{false,true}){string t=l?"_long":"";p.bounded(l,"naive"+t,K,0,1);
 p.bounded(l,"seed64"+t,K,0);p.bounded(l,"seedopen1"+t,K,1);p.bounded(l,"seedopen2"+t,K,2);}
 p.dump(cout);
 }catch(exception&e){cerr<<e.what()<<'\n';return 1;}}
