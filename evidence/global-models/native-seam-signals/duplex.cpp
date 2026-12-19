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
int main(int argc,char**argv){try{return duplex::main0(argc,argv);}catch(const exception&e){cerr<<"duplex: "<<e.what()<<"\n";return 2;}}
