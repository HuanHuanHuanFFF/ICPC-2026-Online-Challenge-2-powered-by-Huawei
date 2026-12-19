/* Independent displacement-wide geometry index and rigorous tangent upper for ordinary CF2291A roots.
   Uses a standard attractive binary min-cut on doubled variables. See FULL-BOUND.md for envelope.
   Compile as standalone; calls neither the duplex candidate scanner nor a generic permutation solver. */
#define main duplex_private_cli
#include "duplex.cpp"
#undef main
namespace cert {
using namespace duplex;
using Z=__int128_t;using Bits=bitset<500>;
constexpr Z INF=Z(1)<<120;
string fmt(Z a){if(a<0)return "-"+fmt(-a);string s;do{s+=char('0'+a%10);a/=10;}while(a);reverse(s.begin(),s.end());return s;}
struct Dinic{
 struct E{Z cap;int to,rev;};int n;vector<vector<E>>G;vector<int>lvl,it;Dinic(int n):n(n),G(n),lvl(n),it(n){}
 void edge(int i,int j,Z cap){if(cap<=0||i==j)return;int a=G[i].size(),b=G[j].size();G[i].push_back({cap,j,b});G[j].push_back({0,i,a});}
 bool level(int s,int sink){fill(lvl.begin(),lvl.end(),-1);queue<int>q;q.push(s);lvl[s]=0;while(!q.empty()){int x=q.front();q.pop();for(const E&e:G[x])if(e.cap>0&&lvl[e.to]<0){lvl[e.to]=lvl[x]+1;q.push(e.to);}}return lvl[sink]>=0;}
 Z push(int i,int t,Z f){if(i==t)return f;for(int&j=it[i];j<(int)G[i].size();j++){auto&e=G[i][j];if(e.cap<=0||lvl[e.to]!=lvl[i]+1)continue;Z z=push(e.to,t,min(f,e.cap));if(z){e.cap-=z;G[e.to][e.rev].cap+=z;return z;}}return 0;}
 Z flow(int s,int t){Z w=0;while(level(s,t)){fill(it.begin(),it.end(),0);for(;;){Z z=push(s,t,INF);if(!z)break;w+=z;}}return w;}
};
struct Index{
 const Root&T;int d,N;vector<Bits> req,raw,con,ban;Bits dead;vector<int> lo,hi;vector<ll>u,v,h;vector<int> sH,rH;vector<pair<int,int>>imp,exc;
 Index(const Root& t,int dd):T(t),d(dd),N(t.I.n-dd),req(N),raw(N),con(N),ban(N),lo(N),hi(N),u(N),v(N),h(N),sH(N+1),rH(N+1){
  const auto&I=T.I;for(int i=0;i<N;i++){int x=T.order[i],y=T.order[i+d];if(i+d>I.r[x]||i<I.l[y])dead.set(i);req[i].set(i);u[i]=I.o[y]-I.o[x];v[i]=I.p[y]-I.p[x];h[i]=u[i]*(T.P[i+d]-T.P[i+1])-v[i]*(T.O[i+d]-T.O[i+1])+(ll)I.o[y]*I.p[x]-(ll)I.o[x]*I.p[y];}
  for(int i=-1;i<N;i++){auto w=[&](const vector<int>&E){return T.ed(E,i,i+d+1)+T.ed(E,i+d,i+1)-T.ed(E,i,i+1)-T.ed(E,i+d,i+d+1);};sH[i+1]=w(I.S);rH[i+1]=w(I.R);}
  auto require=[&](int i,int j){if(j<0||j>=N)dead.set(i);else if(i!=j){req[i].set(j);imp.emplace_back(i,j);}};
  for(auto [x,y]:I.arcs){int a=T.pos[x],b=T.pos[y];if(a>=b)throw runtime_error("base DAG");if(b-a<=d){
    if(a<N){if(b-a==d)dead.set(a);else require(a,b);}
    if(b>=d){if(b-a==d)dead.set(b-d);else require(b-d,a-d);}
   }
   if(a<N&&b>=d&&b-a<=2*d){int j=b-d;if(a==j)dead.set(a);else{con[a].set(j);con[j].set(a);exc.emplace_back(a,j);}}
  }
  raw=req;for(int q=0;q<N;q++)for(int i=0;i<N;i++)if(req[i][q])req[i]|=req[q];Bits original=dead;
  for(int i=0;i<N;i++){
   lo[i]=N;hi[i]=-1;for(int j=req[i]._Find_first();j<N;j=req[i]._Find_next(j)){lo[i]=min(lo[i],j);hi[i]=max(hi[i],j);ban[i]|=con[j];}
   if(hi[i]-lo[i]>d-2 || (req[i]&original).any() || (req[i]&ban[i]).any())dead.set(i);
  }
 }
 bool joint(int i,int j)const{return max(hi[i],hi[j])-min(lo[i],lo[j])<=d-2 && !(ban[i]&req[j]).any();}
 bool geom(const Bits&x)const{if((dead&x).any())return false;int st=x._Find_first();if(st>=N)return true;for(int i=st;i<N;i=x._Find_next(i))if(i-st>d-2||(req[i]&~x).any()||(con[i]&x).any())return false;return true;}
 vector<int> order(const Bits&s)const{auto w=T.order;for(int i=s._Find_first();i<N;i=s._Find_next(i))swap(w[i],w[i+d]);return w;}
};
struct Price{Z A,F,R;Price(const Root&t):A(Z(500000)*t.I.B),F(Z(500000)*(t.I.Q+t.base.g)),R(Z(t.I.B)*(t.I.Q+t.base.g)){}Z delta(Val x,Val base)const{return A*(x.g-base.g)-F*(x.c-base.c)-R*(x.r-base.r);}};
struct Pair{int i,j;Z z;};
struct Bound{Z twice=0;int live=0,coherent=0;long long quadratic=0;Bits persist;};
Bound roof(const Index&g,const Price&P,int left=-1,int right=-1,int mandatory=-1){int N=g.N;
 if(left<0)left=0;if(right<0)right=N-1;vector<int> cols,ix(N,-1);for(int i=left;i<=right;i++)if(!g.dead[i]&&g.lo[i]>=left&&g.hi[i]<=right){ix[i]=cols.size();cols.push_back(i);}
 int k=cols.size();if(!k||(mandatory>=0&&ix[mandatory]<0))return Bound{};vector<Z>b(k),W(N+1);for(int i=0;i<=N;i++)W[i]=P.A*g.sH[i]-P.R*g.rH[i];for(int i=0;i<k;i++){int x=cols[i];b[i]=W[x]+W[x+1]-P.F*g.h[x];}
 vector<Pair>pairs;for(int i=0;i<k;i++)for(int j=i+1;j<k;j++){int x=cols[i],y=cols[j];if(!g.joint(x,y))continue;Z z=-P.F*(g.u[x]*g.v[y]-g.v[x]*g.u[y]);if(y==x+1)z-=2*W[y];if(!z)continue;
   if(g.req[x][y])b[i]+=z;else if(g.req[y][x])b[j]+=z;else pairs.push_back({i,j,z});}
 // The two suffix/prefix spines impose all mutual exclusions when date differences exceed d-2 with only O(k) auxiliary vertices.
 int S=4*k,T=S+1;Dinic net(T+1);vector<Z> un(2*k);Z constant=0;
 for(int i=0;i<k;i++){un[i]+=b[i];un[k+i]-=b[i];constant+=b[i];}
 auto pos=[&](int i,int j,Z w){un[i]+=w;net.edge(i,j,w);};
 for(auto [i,j,z]:pairs){if(z>0){constant+=z;un[k+i]-=z;un[k+j]-=z;pos(i,j,z);pos(k+i,k+j,z);}else{un[i]+=z;un[j]+=z;pos(i,k+j,-z);pos(k+i,j,-z);}}
 for(auto [a,b]:g.imp){int i=ix[a],j=ix[b];if(i<0)continue;if(j<0)throw runtime_error("live closure escaped");net.edge(i,j,INF);net.edge(j+k,i+k,INF);}
 for(auto [a,b]:g.exc){int i=ix[a],j=ix[b];if(i<0||j<0)continue;net.edge(i,j+k,INF);net.edge(j,i+k,INF);}
 for(int i=0;i<k;i++){
  net.edge(2*k+i,k+i,INF);net.edge(3*k+i,k+i,INF);
  if(i+1<k)net.edge(2*k+i,2*k+i+1,INF);if(i)net.edge(3*k+i,3*k+i-1,INF);
  int hi=lower_bound(cols.begin(),cols.end(),cols[i]+g.d-1)-cols.begin();if(hi<k)net.edge(i,2*k+hi,INF);
  int lo=upper_bound(cols.begin(),cols.end(),cols[i]-(g.d-1))-cols.begin()-1;if(lo>=0)net.edge(i,3*k+lo,INF);
 }
 for(int i=0;i<2*k;i++){if(un[i]>0){constant+=un[i];net.edge(S,i,un[i]);}else net.edge(i,T,-un[i]);}
 if(mandatory>=0){int i=ix[mandatory];net.edge(S,i,INF);net.edge(k+i,T,INF);}
 Z ans=constant-net.flow(S,T);if(mandatory<0&&ans<0)throw runtime_error("lost zero solution");int coherent=0;Bits y;
 for(int i=0;i<k;i++){bool a=net.lvl[i]>=0,b=net.lvl[k+i]>=0;if(a!=b)coherent++;if(a&&!b)y.set(cols[i]);}
 return {ans,k,coherent,(ll)pairs.size(),y};
}
static int cli(int argc,char**argv){ios::sync_with_stdio(false);cin.tie(nullptr);string root;bool audit=false,split=false;int only=0;for(int i=1;i<argc;i++){string a=argv[i];if(a=="--root")root=argv[++i];else if(a=="--audit")audit=true;else if(a=="--split")split=true;else if(a=="--d")only=stoi(argv[++i]);else throw runtime_error("argument");}
 Ins I(cin);auto w=root.empty()?I.seed(1.8):duplex::readord(root,I.n);Root t(I,w);if(!audit&&(t.base.c>I.B||I.Q+t.base.g==0))throw runtime_error("proof requires legal root and positive quality");if(audit&&I.n>18)throw runtime_error("audit bounded");Price p(t);int activeD=0,posD=0,splitCases=0,splitWins=0,dMax=-1;ll live=0,pp=0,checked=0,ge=0;Z upper=0,maxtrue=0;vector<int>possible;Val discovered=t.base;int candD=-1;Bits bestbits;
 for(int d=2;d<I.n;d++){if(only&&only!=d)continue;Index g(t,d);Bound b=roof(g,p);live+=b.live;pp+=b.quadratic;activeD+=b.live>0;
  if(b.twice>0&&split){ // Cover every legal mask by its unique smallest switched date s. Fixed d formulas hold across the full width, including holes.
   Z hi=0;for(int s=0;s<g.N;s++){if(g.dead[s]||g.lo[s]<s)continue;int e=min(g.N-1,s+d-2);if(g.hi[s]>e)continue;Bound v=roof(g,p,s,e,s);hi=max(hi,v.twice);splitCases++;if(g.geom(v.persist)){Val zz=I.measure(g.order(v.persist));if(I.better(zz,discovered)){discovered=zz;candD=d;bestbits=v.persist;}}}if(hi<b.twice){splitWins++;b.twice=hi;}}
  if(b.twice>0){posD++;possible.push_back(d);}if(b.twice>upper){upper=b.twice;dMax=d;}if(g.geom(b.persist)){Val zz=I.measure(g.order(b.persist));if(I.better(zz,discovered)){discovered=zz;candD=d;bestbits=b.persist;}}
  if(audit){Z mx=0;for(M z=0;z<bit(g.N);z++){Bits mask(z);if(z){int lo=firstbit(z),hi=63-__builtin_clzll(z);if(hi-lo>d-2)continue;}auto v=g.order(mask);bool ok=I.geom(v);if(ok!=g.geom(mask))throw runtime_error("global implication mismatch");checked++;ge+=ok;if(ok)mx=max(mx,p.delta(I.measure(v),t.base));}if(2*mx>b.twice)throw runtime_error("upper violated");maxtrue=max(maxtrue,mx);}
 }
 double rr=I.score(t.base),ratio=I.Q+t.base.g?double((long double)upper/(2*(long double)p.F*I.B)):0;
 cout<<setprecision(16)<<"{\"n\":"<<I.n<<",\"root_score\":"<<rr<<",\"d_with_live_column\":"<<activeD<<",\"individually_reachable_cols\":"<<live<<",\"free_pair_terms\":"<<pp<<",\"d_with_positive_upper\":"<<posD<<",\"d_argmax\":"<<dMax<<",\"full_numerator_upper_twice\":\""<<fmt(upper)<<"\",\"upper_log_gain\":"<<ratio<<",\"upper_raw_gain\":"<<rr*expm1(ratio)<<",\"audit_masks\":"<<checked<<",\"audit_geometric\":"<<ge<<",\"audit_true_max_numerator\":\""<<fmt(maxtrue)<<"\",\"decoded_score\":"<<I.score(discovered)<<",\"decoded_d\":"<<candD<<",\"split_frames\":"<<splitCases<<",\"split_tightened_d\":"<<splitWins<<",\"positive_offsets\":[";for(int i=0;i<(int)possible.size();i++)cout<<(i?",":"")<<possible[i];cout<<"]}\n";return 0;}
}
int main(int argc,char**argv){try{return cert::cli(argc,argv);}catch(const exception&e){cerr<<"fold_bound: "<<e.what()<<"\n";return 2;}}
