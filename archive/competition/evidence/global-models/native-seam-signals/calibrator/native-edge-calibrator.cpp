/* CF2291A-only duplex schedule neighborhood. Public-rule synthetic development.
   Positional data are zero-based internally; stdin and complete output are the contest format.
   No clock, network or self-submission. See THEORY.md and PROTOCOL.md. */
#include <bits/stdc++.h>
using namespace std;
namespace duplex {
using ll=long long; using M=uint64_t;
static int firstbit(M m){return __builtin_ctzll(m);}
static int countbit(M m){return __builtin_popcountll(m);}
static M bit(int j){return M(1)<<j;}
static int milli(string s){ auto q=s.find('.'); if(q==string::npos)return 1000*stoi(s); string t=s.substr(q+1); if(t.size()>3)throw runtime_error("precision"); while(t.size()<3)t+='0'; return (q?stoi(s.substr(0,q)):0)*1000+stoi(t);}
struct Val{ll c=0;int g=0,r=0;};
struct Ins {
 int n,L;ll B,Q=0; vector<int> o,p,q,l,r,S,R;vector<pair<int,int>> arcs;vector<vector<int>> pre,suc;
 explicit Ins(istream& in){if(!(in>>n>>L>>B)||n<1||n>500)throw runtime_error("input header");
  o.resize(n);p.resize(n);q.resize(n);l.resize(n);r.resize(n);pre.resize(n);suc.resize(n);string s;
  for(int i=0;i<n;++i){in>>s>>o[i]>>p[i]>>q[i];Q+=milli(s);}
  S.resize(n*n);R.resize(n*n);for(int&v:S){in>>s;v=milli(s);}for(int&v:R){in>>s;v=milli(s);}
  int m;in>>m;for(int i=0;i<m;++i){int u,v;in>>u>>v;--u;--v;arcs.emplace_back(u,v);pre[v].push_back(u);suc[u].push_back(v);}
  for(int i=0;i<n;++i){in>>l[i]>>r[i];--l[i];--r[i];}
  if(!in)throw runtime_error("truncated input");
 }
 bool geom(const vector<int>& ord)const{if((int)ord.size()!=n)return false;vector<int> pos(n,-1);for(int i=0;i<n;i++){int x=ord[i];if(x<0||x>=n||pos[x]!=-1||i<l[x]||i>r[x])return false;pos[x]=i;}for(auto [u,v]:arcs)if(pos[u]>=pos[v])return false; return true;}
 Val measure(const vector<int>& ord)const{Val v;ll len=L;int a=-1;for(int x:ord){v.c+=len*p[x]+(ll)o[x]*q[x];len+=o[x];if(a>=0){v.g+=S[a*n+x];v.r+=R[a*n+x];}a=x;}return v;}
 double score(Val v)const{if(v.c>B)return 0;double den=Q+100000LL*(n-1);double ratio=den?(Q+v.g)/den:1.0;return 100*ratio*exp(-double(v.c)/B-double(v.r)/500000);}
 double merit(Val v)const{if(v.c>B)return -20.0-double(v.c)/B;double x=Q+v.g; if(!x && n>1)return -19;return (x?log(x):0)-double(v.c)/B-double(v.r)/500000;} // legal scores use common normalization
 bool better(Val a,Val b)const{if(a.c>B || b.c>B){if(a.c<=B)return true;if(b.c<=B)return false;return a.c<b.c;} if(Q+a.g==0&&n>1){return false;}if(Q+b.g==0&&n>1){return true;}return log1p(double(a.g-b.g)/max<ll>(1,Q+b.g))>double(a.c-b.c)/B+double(a.r-b.r)/500000+1e-14;}
 vector<int> seed(double fee)const{
  vector<int> indeg(n);for(int i=0;i<n;i++)indeg[i]=pre[i].size();
  queue<int> q0;for(int i=0;i<n;i++)if(!indeg[i])q0.push(i);vector<int> topo;while(!q0.empty()){int u=q0.front();q0.pop();topo.push_back(u);for(int v:suc[u])if(--indeg[v]==0)q0.push(v);}if((int)topo.size()!=n)throw runtime_error("cyclic graph");
  vector<int> lo=l,hi=r;for(int u:topo)for(int v:suc[u])lo[v]=max(lo[v],lo[u]+1);for(int i=n-1;i>=0;--i)for(int v:suc[topo[i]])hi[topo[i]]=min(hi[topo[i]],hi[v]-1);
  for(int i=0;i<n;i++){if(lo[i]>hi[i])throw runtime_error("infeasible intervals");indeg[i]=pre[i].size();}
  vector<int> cnt(n),used(n),ord;for(int x:hi)cnt[x]++;int prev=-1;ll so=accumulate(o.begin(),o.end(),0LL),sp=accumulate(p.begin(),p.end(),0LL);double den=max<double>(1,Q+75000LL*(n-1));
  for(int t=0;t<n;++t){int due=0,critical=n-1;for(int d=t;d<n;d++){due+=cnt[d];if(due>d-t+1)throw runtime_error("Hall-dead prefix");if(due==d-t+1){critical=d;break;}}
   int best=-1;double mark=-1e100;for(int x=0;x<n;x++)if(!used[x]&&!indeg[x]&&lo[x]<=t&&hi[x]<=critical){double adj=prev<0?0:double(S[prev*n+x])/den-double(R[prev*n+x])/500000;double m=fee*0.5*(so*p[x]-sp*o[x])/B+adj; if(m>mark){mark=m;best=x;}}
   if(best<0)throw runtime_error("no assignable live name");used[best]=1;ord.push_back(best);--cnt[hi[best]];for(int v:suc[best])--indeg[v];so-=o[best];sp-=p[best];prev=best;
  }if(!geom(ord))throw runtime_error("blind geometry failure");return ord;
 }
};
struct Root{const Ins&I;vector<int> order,pos;vector<ll>O,P;Val base;Root(const Ins&ii,vector<int>ord):I(ii),order(move(ord)),pos(I.n),O(I.n+1),P(I.n+1){
 if(!I.geom(order))throw runtime_error("provided calendar geometry invalid");for(int t=0;t<I.n;t++){int x=order[t];pos[x]=t;O[t+1]=O[t]+I.o[x];P[t+1]=P[t]+I.p[x];}base=I.measure(order);}
 int ed(const vector<int>&E,int i,int j)const{return i<0||j<0||i>=I.n||j>=I.n?0:E[order[i]*I.n+order[j]];}
};
constexpr int KMAX=48;
struct Fold{const Root&T;int a,d,k; // row A={a..a+k-1}, row B=A+d; at least one untouched guard
 vector<int> dates;array<int,500> cid;ll u[KMAX]{},v[KMAX]{},one[KMAX]{};int sg[KMAX]{},rg[KMAX]{},pg[KMAX]{},pr[KMAX]{};M need[KMAX]{},conf[KMAX]{},nconf[KMAX]{},dead=0,staticdead=0;
 int col(int t)const{return cid[t];}
 int alt(int t)const{return t<a+d?t+d:t-d;}
 static vector<int> consecutive(int a,int k){vector<int>v(k);iota(v.begin(),v.end(),a);return v;}
 Fold(const Root& root,int aa,int dd,int kk):Fold(root,dd,consecutive(aa,kk)){}
 Fold(const Root&root,int dd,vector<int> ds):T(root),a(ds.empty()?-1:ds.front()),d(dd),k(int(ds.size())),dates(move(ds)){const Ins&I=T.I;if(k<1||k>KMAX||a<0||dates.back()-a+1>=d||dates.back()+d>=I.n||!is_sorted(dates.begin(),dates.end())||adjacent_find(dates.begin(),dates.end())!=dates.end())throw runtime_error("fold bounds");
  cid.fill(-1);for(int i=0;i<k;i++){int l=dates[i],r=l+d;cid[l]=cid[r]=i;int x=T.order[l],y=T.order[r];u[i]=I.o[y]-I.o[x];v[i]=I.p[y]-I.p[x];one[i]=u[i]*(T.P[r]-T.P[l+1])-v[i]*(T.O[r]-T.O[l+1])+(ll)I.o[y]*I.p[x]-(ll)I.o[x]*I.p[y];need[i]=bit(i);if(r<I.l[x]||r>I.r[x]||l<I.l[y]||l>I.r[y])dead|=bit(i);
   auto w=[&](const vector<int>&m,int t){return T.ed(m,t,t+d+1)+T.ed(m,t+d,t+1)-T.ed(m,t,t+1)-T.ed(m,t+d,t+d+1);};
   sg[i]=w(I.S,l-1)+w(I.S,l);rg[i]=w(I.R,l-1)+w(I.R,l);if(i&&l==dates[i-1]+1){pg[i]=-2*w(I.S,l-1);pr[i]=-2*w(I.R,l-1);}}
  // Since the unflipped order is legal, each physical DAG arrow forbids only 10,01,11 in its two incident variables.
  for(auto [x,y]:I.arcs){int i=T.pos[x],j=T.pos[y];int s=col(i),t=col(j);if(s<0&&t<0)continue;if(s==t){if(alt(i)>=alt(j))dead|=bit(s);continue;}
   if(s<0){if(i>=alt(j))dead|=bit(t);continue;}if(t<0){if(alt(i)>=j)dead|=bit(s);continue;}
   if(alt(i)>=j)need[s]|=bit(t);if(i>=alt(j))need[t]|=bit(s);if(alt(i)>=alt(j)){conf[s]|=bit(t);conf[t]|=bit(s);}
  }
  staticdead=dead;for(int h=0;h<k;h++)for(int i=0;i<k;i++)if(need[i]&bit(h))need[i]|=need[h];for(int i=0;i<k;i++){M t=need[i],f=0;while(t){int j=firstbit(t);t&=t-1;f|=conf[j];}nconf[i]=f;if((need[i]&staticdead)||(f&need[i]))dead|=bit(i);}
 }
 bool geom(M m)const{if(m&dead)return false;M t=m;while(t){int j=firstbit(t);t&=t-1;if((need[j]&~m)||(conf[j]&m))return false;}return true;}
 M expand(M m)const{M z=0;while(m){int i=firstbit(m);m&=m-1;z|=need[i];}return z;}
 M exclude(M m)const{M z=0;while(m){int i=firstbit(m);m&=m-1;z|=conf[i];}return z;}
 Val eval(M m,ll* correction=nullptr)const{Val z=T.base;ll so=0,sp=0,xs=0;M t=m;while(t){int j=firstbit(t);t&=t-1;xs+=so*v[j]-sp*u[j];z.c+=one[j];so+=u[j];sp+=v[j];z.g+=sg[j];z.r+=rg[j];if(j&&(m&bit(j-1))){z.g+=pg[j];z.r+=pr[j];}}z.c+=xs;if(correction)*correction=xs;return z;}
 vector<int> materialize(M m)const{auto x=T.order;while(m){int j=firstbit(m);m&=m-1;swap(x[dates[j]],x[dates[j]+d]);}return x;}
};
struct Wins{Val z{};int a=-1,d=0,k=0,roots=0;M mask=0,seed=0;ll corr=0;vector<int>dates;};
struct Option{M m=0,seed=0,ban=0;double mark;Val z;};
struct Trial{
 const Root&T;int caps;long long folds=0,live=0,examined=0,closed=0,coop=0,money_fail=0,strict2=0;Wins best,w1,w2,wb,wr,wu;bool exhaustivePairs;
 Trial(const Root&r,int c=10,bool pairs=false):T(r),caps(c),exhaustivePairs(pairs){for(Wins*s:{&best,&w1,&w2,&wb,&wr,&wu})s->z=T.base;}
 void visit(const Fold&f,M m,M seeds,int nr,Val z,Wins&cat){if(T.I.better(z,cat.z)){ll corr;f.eval(m,&corr);cat={z,f.a,f.d,f.k,nr,m,seeds,corr,f.dates};}}
 void save(const Fold&f,M m,M se,int nr,Val z,bool isinterval){examined++;if(z.c>T.I.B)money_fail++;if(countbit(m)==1)visit(f,m,se,nr,z,w1);if(countbit(m)<=2)visit(f,m,se,nr,z,w2);if(isinterval)visit(f,m,se,nr,z,wb);if(m!=se)closed++;if(countbit(m)>2 && !interval(f,m))coop++;if(nr==1)visit(f,m,se,nr,z,wr);else visit(f,m,se,nr,z,wu);visit(f,m,se,nr,z,best);}
 static bool interval(const Fold&f,M m){if(!m)return false;int lo=firstbit(m),hi=63-__builtin_clzll(m);return f.dates[hi]-f.dates[lo]+1==countbit(m);}
 void process(int d,const vector<int>&dates){int k=dates.size();Fold f(T,d,dates);folds++;if(f.dead==bit(k)-1)return;live++;
  vector<Option> opts;unordered_set<M> seen;for(int i=0;i<k;i++){if(f.dead&bit(i))continue;M m=0,se=0,ban=0;for(int j=i;j<k;j++){if(f.dead&bit(j))break;se|=bit(j);m|=f.need[j];ban|=f.nconf[j];if(m&ban)break;if(!seen.insert(m).second)continue;Val z=f.eval(m);save(f,m,se,1,z,interval(f,m));opts.push_back({m,se,ban,T.I.merit(z),z});}}
  if(exhaustivePairs)for(int i=0;i<k;i++)for(int j=i+1;j<k;j++){M m=bit(i)|bit(j);if(!f.geom(m)||!seen.insert(m).second)continue;Val z=f.eval(m);strict2++;save(f,m,m,2,z,interval(f,m));}
  if(caps<=0 || opts.size()<2)return;auto cmp=[](const Option&a,const Option&b){if(a.mark!=b.mark)return a.mark>b.mark;return a.m<b.m;};sort(opts.begin(),opts.end(),cmp);
  vector<Option> base;int ncap=min<int>(opts.size(),caps);for(int i=0;i<ncap;i++)base.push_back(opts[i]); // Keep an explicit cheap-credit arm on active hard budgets.
  if(T.base.c>T.I.B*0.97 && (int)opts.size()>ncap){auto bycost=opts;nth_element(bycost.begin(),bycost.begin()+ncap,bycost.end(),[](auto&u,auto&v){return u.z.c<v.z.c;});for(int i=0;i<ncap;i++)base.push_back(bycost[i]);}
  auto wave=base;for(int round=2;round<=3;round++){vector<Option> next;for(auto& x:wave)for(auto&y:base){M m=x.m|y.m;if((x.ban&y.m)||m==x.m||m==y.m||!seen.insert(m).second)continue;Val z=f.eval(m);M se=x.seed|y.seed;save(f,m,se,round,z,interval(f,m));next.push_back({m,se,x.ban|y.ban,T.I.merit(z),z});}if(next.empty())break;sort(next.begin(),next.end(),cmp);if((int)next.size()>ncap)next.resize(ncap);wave=move(next);}
 }
 void run(int kw,bool all){int n=T.I.n;vector<vector<int>> avail(n);vector<pair<double,int>> price;
  for(int d=2;d<n;d++){vector<double> signals;for(int t=0;t+d<n;t++){int x=T.order[t],y=T.order[t+d];if(t+d>T.I.r[x]||t<T.I.l[y])continue;avail[d].push_back(t);
    for(int h:{t-1,t}){auto cross=[&](const vector<int>&m){return T.ed(m,h,h+d+1)+T.ed(m,h+d,h+1)-T.ed(m,h,h+1)-T.ed(m,h+d,h+d+1);};double s=double(cross(T.I.S))/max<ll>(1,T.I.Q+T.base.g)-double(cross(T.I.R))/500000.;if(s>0)signals.push_back(s);}
   }sort(signals.begin(),signals.end(),greater<double>());price.emplace_back(accumulate(signals.begin(),signals.begin()+min<size_t>(8,signals.size()),0.0),d);}
  sort(price.begin(),price.end(),greater<pair<double,int>>());vector<char>want(n);for(int i=0;i<min<int>(16,price.size());i++)want[price[i].second]=true;
  for(int d=2;d<n;d++){if(!all&&!want[d]&&d>24&&d%max(2,d/16))continue;auto&v=avail[d];int m=v.size();for(int i=0;i<m;){int j=lower_bound(v.begin()+i,v.end(),v[i]+d-1)-v.begin();j=min(j,i+kw);if(j<=i)throw runtime_error("nonadvancing tile");process(d,vector<int>(v.begin()+i,v.begin()+j));if(j==m)break;i+=max(1,(j-i)/(all?2:1));}}
 }
 vector<int> answer()const{if(best.a<0)return T.order;return Fold(T,best.d,best.dates).materialize(best.mask);}
};
static vector<int> readord(const string&f,int n){ifstream in(f);if(!in)throw runtime_error("unreadable root");vector<int>a;int x;while(in>>x)a.push_back(x-1);if((int)a.size()!=n)throw runtime_error("root count");return a;}
static void point(const Ins&I,const Wins&w){cout<<setprecision(15);cerr<<"{\"score\":"<<I.score(w.z)<<",\"C\":"<<w.z.c<<",\"Gm\":"<<w.z.g<<",\"Rm\":"<<w.z.r<<",\"a\":"<<w.a<<",\"d\":"<<w.d<<",\"k\":"<<w.k<<",\"mask\":"<<w.mask<<",\"seeds\":"<<w.seed<<",\"interval_seeds\":"<<w.roots<<",\"fee_cross\":"<<w.corr<<",\"flipped_left_dates\":[";bool comma=false;for(int i=0;i<(int)w.dates.size();i++)if(w.mask&bit(i)){if(comma)cerr<<',';comma=true;cerr<<w.dates[i];}cerr<<"]}";}
static int main0(int argc,char**argv){ios::sync_with_stdio(false);cin.tie(nullptr);string file;bool audit=false,all=false,pairs=false,rawseed=false;int k=32,c=9,passes=1;for(int i=1;i<argc;i++){string a=argv[i];if(a=="--root")file=argv[++i];else if(a=="--audit")audit=true;else if(a=="--dense")all=true;else if(a=="--pairs")pairs=true;else if(a=="--seed-only")rawseed=true;else if(a=="--width")k=stoi(argv[++i]);else if(a=="--cap")c=stoi(argv[++i]);else if(a=="--passes")passes=stoi(argv[++i]);else throw runtime_error("argument "+a);}if(k<1||k>KMAX||passes<1||passes>10||c<0||c>64)throw runtime_error("settings");Ins I(cin);vector<int>ord;int inputseed=-1;
 if(!file.empty())ord=readord(file,I.n);else{array<double,4> coeff{0.55,1.8,6.5,1e6};for(int i=0;i<4;i++){auto t=I.seed(coeff[i]);if(ord.empty()||I.better(I.measure(t),I.measure(ord))){ord=move(t);inputseed=i;}}}
 Root first(I,ord);cerr<<setprecision(15);
 if(audit){if(I.n>18)throw runtime_error("audit capped to 18 original jobs");ll tested=0,geoms=0,passing=0,needed=0;for(int d=2;d<I.n;d++)for(int k=1;k<=min(d-1,I.n-d);k++)for(int a=0;a+d+k<=I.n;a++){Fold f(first,a,d,k);for(M m=0;m<bit(k);m++){auto w=f.materialize(m);auto v=f.eval(m),rw=I.measure(w);ll q=0;for(int i=0;i<I.n;i++){int x=w[i];q+=(ll)I.L*I.p[x]+(ll)I.o[x]*I.q[x];for(int j=0;j<i;j++)q+=(ll)I.o[w[j]]*I.p[x];}bool g0=I.geom(w);if(m){vector<int> chosen;for(int j=0;j<k;j++)if(m&bit(j))chosen.push_back(a+j);Fold sparse(first,d,chosen);M full=bit(chosen.size())-1;auto sv=sparse.eval(full);if(sv.c!=rw.c||sv.g!=rw.g||sv.r!=rw.r||sparse.geom(full)!=g0)throw runtime_error("sparse-fold audit mismatch");}if(g0!=f.geom(m)||v.c!=rw.c||v.c!=q||v.g!=rw.g||v.r!=rw.r)throw runtime_error("audit mismatch");tested++;geoms+=g0;passing+=g0&&v.c<=I.B;needed+=g0&&(f.expand(m)!=m);}}cerr<<"{\"masks\":"<<tested<<",\"geometry\":"<<geoms<<",\"budget_legal\":"<<passing<<",\"bad_feasible_closure\":"<<needed<<"}\n";return 0;}
 if(rawseed){cerr<<"{\"input_seed\":"<<inputseed<<",\"base\":"<<I.score(first.base)<<"}\n";}
 else for(int r=0;r<passes;r++){Root t(I,ord);Trial tr(t,c,pairs);tr.run(k,all);vector<int>next=tr.answer();if(!I.geom(next))throw runtime_error("decoded DAG/window infeasible");Val got=I.measure(next);if(got.c!=tr.best.z.c||got.g!=tr.best.z.g||got.r!=tr.best.z.r)throw runtime_error("decoded score differs");
  cerr<<"{\"round\":"<<r<<",\"input_seed\":"<<inputseed<<",\"base\":"<<I.score(t.base)<<",\"baseC\":"<<t.base.c<<",\"baseGm\":"<<t.base.g<<",\"baseRm\":"<<t.base.r<<",\"folds\":"<<tr.folds<<",\"live\":"<<tr.live<<",\"examined\":"<<tr.examined<<",\"money_fail\":"<<tr.money_fail<<",\"recruited\":"<<tr.closed<<",\"cooperative\":"<<tr.coop<<",\"explicit_pairs\":"<<tr.strict2<<",\"best\":";point(I,tr.best);cerr<<",\"single\":";point(I,tr.w1);cerr<<",\"up_to_two\":";point(I,tr.w2);cerr<<",\"one_contiguous\":";point(I,tr.wb);cerr<<",\"recruited_interval\":";point(I,tr.wr);cerr<<",\"union\":";point(I,tr.wu);cerr<<"}\n";if(next==ord)break;ord=move(next);}
 for(int i=0;i<I.n;i++)cout<<ord[i]+1<<(i+1==I.n?'\n':' ');return 0;
}
}
static constexpr double CAL_WEIGHTS[3][22]={
{0.752279917043789,-0.761575821166049,0.5446170055469947,-0.10202416486601783,-1.838492407652239,0.5446169771562452,0.9148107125362539,1.5190522463378064,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0},
{0.6509152759060278,-0.6494266076076244,0.4779322161423412,-0.10628865386787882,-1.8333215379735528,0.47793219470848436,0.8767674823424428,1.4719992195827798,-1.8294079783978827,-3.4322457388474685,-1.1250004631406292,0.2775419643759953,0.10738830894628187,1.4847516882788383,0.8591067245163563,-1.450190186480025,1.4538122785328391,0.0,0.0,0.0,0.0,2.3467124409736217},
{0.9499374623619347,-0.9801196024256605,0.7407074477536478,-0.5469758001062551,-1.6254776301154685,0.7407074354705327,1.001532221910686,1.2229191786578462,-0.8684955114456552,-2.732034157342329,-0.892842059124444,0.49554759235763396,0.08346632930161185,0.37041502018815725,0.3623173250290084,0.40711087878473484,0.18230062671884684,-1.8255368582745257,-2.2786547188355915,-2.093741266847257,0.01584244500388914,0.9090533225141283}};
// Input-only CF2291A arc calibrator, paid controls and deterministic original-schedule search.
namespace cal {
using namespace duplex;using Bits=bitset<500>;
constexpr int D=22;
struct Dictionary{
 const Ins&I;int n;vector<int>lo,hi,top,srank;vector<Bits>an,de;array<vector<int>,3> clocks;vector<unsigned char>ok;vector<double>h,sink;vector<float>F;vector<vector<int>> dict;
 int id(int u,int v)const{return u*n+v;}float& at(int z,int feature){return F[(size_t)z*D+feature];}
 vector<int> clockrank(bool rev,const vector<double>&priority){
   const auto&pr=rev?I.suc:I.pre;const auto&su=rev?I.pre:I.suc;vector<int>l(n),r(n),use(n),cnt(n),deg(n),w(n);
   for(int i=0;i<n;i++){l[i]=rev?n-1-hi[i]:lo[i];r[i]=rev?n-1-lo[i]:hi[i];cnt[r[i]]++;deg[i]=pr[i].size();}
   for(int t=0;t<n;t++){int due=0,crit=n-1;for(int j=t;j<n;j++){due+=cnt[j];if(due==j-t+1){crit=j;break;}}int b=-1;for(int x=0;x<n;x++)if(!use[x]&&!deg[x]&&l[x]<=t&&r[x]<=crit&&(b<0||priority[x]<priority[b]))b=x;
     if(b<0)throw runtime_error("Hall clock unavailable");w[b]=rev?n-1-t:t;cnt[r[b]]--;use[b]=1;for(int y:su[b])deg[y]--;}
   return w;
 }
 Dictionary(const Ins&input,int arm,int k):I(input),n(input.n),lo(I.l),hi(I.r),srank(n),an(n),de(n),ok(n*n),h(n*n),sink(n*n),F((size_t)n*n*D),dict(n){
   vector<int>deg(n);queue<int>Q0;for(int i=0;i<n;i++){deg[i]=I.pre[i].size();if(!deg[i])Q0.push(i);}while(!Q0.empty()){int u=Q0.front();Q0.pop();top.push_back(u);for(int v:I.suc[u]){lo[v]=max(lo[v],lo[u]+1);an[v]|=an[u];an[v].set(u);if(!--deg[v])Q0.push(v);}}for(int t=n-1;t>=0;t--){int u=top[t];for(int v:I.suc[u]){hi[u]=min(hi[u],hi[v]-1);de[u]|=de[v];de[u].set(v);}}
   vector<int>so(n);iota(so.begin(),so.end(),0);stable_sort(so.begin(),so.end(),[&](int a,int b){return (ll)I.o[a]*I.p[b]<(ll)I.o[b]*I.p[a];});
   vector<double>pri(n);for(int i=0;i<n;i++){srank[so[i]]=i;pri[i]=double(I.o[i])/I.p[i];}
   clocks[0]=clockrank(false,pri);for(int i=0;i<n;i++)pri[i]=(lo[i]+hi[i])*.5+.08*srank[i];clocks[1]=clockrank(false,pri);
   for(int i=0;i<n;i++)pri[i]=-(double)I.o[i]/I.p[i];clocks[2]=clockrank(true,pri);
   vector<ll>op(n+1),pp(n+1),H1(n);ll minfee=0;for(int r=0;r<n;r++){int u=so[r];minfee+=(I.L+op[r])*I.p[u]+(ll)I.o[u]*I.q[u];op[r+1]=op[r]+I.o[u];pp[r+1]=pp[r]+I.p[u];}
   auto H=[&](ll o,ll p){int l=0,r=n;while(l<r){int m=(l+r)/2;int x=so[m];if((ll)I.o[x]*p<=o*I.p[x])l=m+1;else r=m;}return p*op[l]+o*(pp[n]-pp[l]);};
   for(int u=0;u<n;u++)H1[u]=H(I.o[u],I.p[u]);double ln=log1p(n);vector<vector<int>> tail(n),head(n);
   for(int u=0;u<n;u++)for(int v=0;v<n;v++){int z=id(u,v);double base=n*(I.S[z]/double(max<ll>(1,I.Q+85000LL*(n-1)))-I.R[z]/500000.);h[z]=base;
     if(u==v||an[u][v]||(de[u]&an[v]).any())continue;int vl=max({lo[u],lo[v]-1,int((an[u]|an[v]).count())-int(an[v][u])});int vh=min({hi[u],hi[v]-1,n-2-int((de[u]|de[v]).count())+int(de[u][v])});if(vl>vh)continue;
     ll orig=(ll)I.o[u]*I.p[v],rev=(ll)I.o[v]*I.p[u];ll dj=H((ll)I.o[u]+I.o[v],(ll)I.p[u]+I.p[v])-H1[u]-H1[v]+max(0LL,orig-rev);if(dj<0)throw runtime_error("negative join regret");if(minfee+dj>I.B)continue;
     ok[z]=1;tail[u].push_back(v);head[v].push_back(u);at(z,0)=I.S[z]/100000.;at(z,1)=I.R[z]/1000.;at(z,2)=base;at(z,8)=log1p((double)dj*n/I.B);
     Bits extraA=an[v]&~an[u],extraZ=de[u]&~de[v];extraA.reset(u);extraZ.reset(v);ll r1=0,r2=0;
     for(size_t w=extraA._Find_first();w<500;w=extraA._Find_next(w))r1+=max(0LL,(ll)I.o[w]*I.p[u]-(ll)I.o[u]*I.p[w]);
     for(size_t w=extraZ._Find_first();w<500;w=extraZ._Find_next(w))r2+=max(0LL,(ll)I.o[v]*I.p[w]-(ll)I.o[w]*I.p[v]);
     at(z,9)=log1p((double)r1*n/I.B);at(z,10)=log1p((double)r2*n/I.B);at(z,11)=fabs(double(srank[v]-srank[u])/n);at(z,12)=double(srank[v]-srank[u])/n;at(z,13)=double(vh-vl+1)/n;at(z,14)=double(extraA.count())/n;at(z,15)=double(extraZ.count())/n;at(z,16)=de[u][v];
     int vote=0;for(int j=0;j<3;j++){int diff=clocks[j][v]-clocks[j][u]-1;at(z,17+j)=log1p(abs(diff))/ln;vote+=diff>=0;}at(z,20)=double(vote)/3;
   }
   for(int u=0;u<n;u++){stable_sort(tail[u].begin(),tail[u].end(),[&](int v,int w){return h[id(u,v)]>h[id(u,w)];});stable_sort(head[u].begin(),head[u].end(),[&](int a,int b){return h[id(a,u)]>h[id(b,u)];});
    for(int i=0;i<(int)tail[u].size();i++){int v=tail[u][i],z=id(u,v);at(z,3)=log1p(i)/ln;at(z,5)=h[z]-h[id(u,tail[u][0])];}
    for(int i=0;i<(int)head[u].size();i++){int a=head[u][i],z=id(a,u);at(z,4)=log1p(i)/ln;at(z,6)=h[z]-h[id(head[u][0],u)];}}
   // Positive dummy edges to and from every real job, no dummy self-loop.
   vector<double>m((size_t)n*n),x(n+1),y(n+1,1);for(int u=0;u<n;u++)for(int v:tail[u]){int z=id(u,v);m[z]=exp(clamp(7*h[z],-50.,50.));}
   for(int r=0;r<12;r++){double totaly=0;for(int u=0;u<n;u++){double b=y[n];totaly+=y[u];for(int v:tail[u])b+=m[id(u,v)]*y[v];x[u]=1/max(1.e-30,b);}x[n]=1/max(1.e-30,totaly);
    double totalx=0;for(int v=0;v<n;v++){double b=x[n];totalx+=x[v];for(int u:head[v])b+=m[id(u,v)]*x[u];y[v]=1/max(1.e-30,b);}y[n]=1/max(1.e-30,totalx);}
   vector<double>score(n*n,-1e100);for(int u=0;u<n;u++){for(int v:tail[u]){int z=id(u,v);sink[z]=7*h[z]+log(x[u])+log(y[v]);at(z,7)=sink[z]/ln;at(z,21)=h[z]*(2.-log1p(head[v].size())/ln-log1p(tail[u].size())/ln);
     if(arm==0)score[z]=h[z];else if(arm==1)score[z]=sink[z];else{double s=0;for(int q=0;q<D;q++)s+=at(z,q)*CAL_WEIGHTS[arm-2][q];score[z]=s;}}
    auto& a=dict[u];a=tail[u];sort(a.begin(),a.end(),[&](int v,int w){double x=score[id(u,v)],y=score[id(u,w)];return x!=y?x>y:v<w;});if((int)a.size()>k)a.resize(k);}
 }
};
struct State{
 const Root&t;vector<int>l,r;State(const Root&root):t(root),l(t.I.n),r(t.I.n){int n=t.I.n;vector<int>sl(n),sr(n);int z=-1;for(int i=0;i<n;i++){if(i>=t.I.r[t.order[i]])z=i;sl[i]=z;}z=n;for(int i=n-1;i>=0;i--){if(i<=t.I.l[t.order[i]])z=i;sr[i]=z;}
   for(int i=0;i<n;i++){int x=t.order[i];l[i]=t.I.l[x];r[i]=t.I.r[x];if(i)l[i]=max(l[i],sl[i-1]+1);if(i+1<n)r[i]=min(r[i],sr[i+1]-1);for(int p:t.I.pre[x])l[i]=max(l[i],t.pos[p]+1);for(int s:t.I.suc[x])r[i]=min(r[i],t.pos[s]-1);}
 }
 bool ok(int i,int j)const{return i!=j&&j>=l[i]&&j<=r[i];}
 Val step(int i,int j)const{int x=t.order[i];Val v=t.base;auto&I=t.I;if(i<j)v.c+=(ll)I.p[x]*(t.O[j+1]-t.O[i+1])-(ll)I.o[x]*(t.P[j+1]-t.P[i+1]);else v.c+=(ll)I.o[x]*(t.P[i]-t.P[j])-(ll)I.p[x]*(t.O[i]-t.O[j]);
   auto add=[&](const vector<int>&E){return i<j?t.ed(E,i-1,i+1)+t.ed(E,j,i)+t.ed(E,i,j+1)-t.ed(E,i-1,i)-t.ed(E,i,i+1)-t.ed(E,j,j+1):
    t.ed(E,j-1,i)+t.ed(E,i,j)+t.ed(E,i-1,i+1)-t.ed(E,j-1,j)-t.ed(E,i-1,i)-t.ed(E,i,i+1);};v.g+=add(I.S);v.r+=add(I.R);return v;
 }
};
static void insert(vector<int>&t,int i,int j){int x=t[i];t.erase(t.begin()+i);t.insert(t.begin()+j,x);}
int cli(int argc,char**argv){ios::sync_with_stdio(false);cin.tie(nullptr);int arm=4,k=8,sweeps=24;bool ranks=false;for(int i=1;i<argc;i++){string a=argv[i];if(a=="--arm")arm=stoi(argv[++i]);else if(a=="--k")k=stoi(argv[++i]);else if(a=="--sweeps")sweeps=stoi(argv[++i]);else if(a=="--ranks")ranks=true;else throw runtime_error("argument");}if(arm<0||arm>4||k<1||k>500||sweeps<0||sweeps>1000)throw runtime_error("settings");Ins I(cin);Dictionary d(I,arm,k);if(ranks){for(auto&row:d.dict){for(int v:row)cout<<v+1<<' ';cout<<'\n';}return 0;}
 vector<int>word;Val score;auto save=[&](vector<int>q){Val v=I.measure(q);if(!I.geom(q))throw runtime_error("seed geometry");if(word.empty()||I.better(v,score)){word=move(q);score=v;}};
 for(auto&pos:d.clocks){vector<int>w(I.n);for(int i=0;i<I.n;i++)w[pos[i]]=i;save(move(w));}for(double beta:{0.55,1.8,6.5,1e6})save(I.seed(beta));
 int rescue=0;for(int r=0;r<12&&score.c>I.B;r++){Root t(I,word);State st(t);int a=-1,b=-1;Val val=score;for(int i=0;i<I.n;i++)for(int j=st.l[i];j<=st.r[i];j++)if(i!=j){auto v=st.step(i,j);if(v.c<val.c){val=v;a=i;b=j;}}if(a<0)break;insert(word,a,b);score=val;rescue++;}
 vector<int>initial=word;Val start=score;long long attempts=0,geom=0,legal=0;int moves=0;signed long long proposedArcWins=0;
 for(int round=0;round<sweeps;round++){Root t(I,word);State st(t);int a=-1,b=-1,U=-1,V=-1;Val best=t.base;
   for(int u=0;u<I.n;u++)for(int v:d.dict[u]){int i=t.pos[u],j=t.pos[v];for(auto [x,y]:{pair<int,int>{j,i+(j>i)},pair<int,int>{i,j-(i<j)}}){attempts++;if(!st.ok(x,y))continue;geom++;auto val=st.step(x,y);if(val.c<=I.B)legal++;if(I.better(val,best)){best=val;a=x;b=y;U=u;V=v;}}}
   if(a>=0){insert(word,a,b);moves++;score=best;auto j=find(word.begin(),word.end(),U);if(j+1==word.end()||*(j+1)!=V)throw runtime_error("arc not built");proposedArcWins++;
    auto verify=I.measure(word);if(!I.geom(word)||verify.c!=best.c||verify.g!=best.g||verify.r!=best.r)throw runtime_error("adopted mismatch");}
 }
 vector<int>pos(I.n);for(int i=0;i<I.n;i++)pos[initial[i]]=i;int novel=0;for(int j=1;j<I.n;j++)novel+=pos[word[j-1]]+1!=pos[word[j]];
 cerr<<setprecision(15)<<"{\"arm\":"<<arm<<",\"dense_paid_all_features\":true,\"k\":"<<k<<",\"sweeps\":"<<sweeps<<",\"budget_repair_rounds\":"<<rescue<<",\"initial\":"<<I.score(start)<<",\"initial_C\":"<<start.c<<",\"final\":"<<I.score(score)<<",\"final_C\":"<<score.c<<",\"proposals\":"<<attempts<<",\"geometry\":"<<geom<<",\"legal\":"<<legal<<",\"adopted_physical_arcs\":"<<proposedArcWins<<",\"final_novel_arcs\":"<<novel<<"}\n";for(int j=0;j<I.n;j++)cout<<word[j]+1<<(j+1==I.n?'\n':' ');return 0;
}
}
int main(int argc,char**argv){try{return cal::cli(argc,argv);}catch(const exception&e){cerr<<"calibrator: "<<e.what()<<"\n";return 2;}}
