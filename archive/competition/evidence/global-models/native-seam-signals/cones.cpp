/* CF2291A-specific heterogeneous crossed-cone exchange across one original guard. */
#define main duplex_parentless_cli
#include "duplex.cpp"
#undef main
namespace cones{
using namespace duplex;using Bits=bitset<500>;
struct Cone{Bits set,ban;vector<int>h;double rank=0;int kind=0;};
struct Cut{
 const Root&t;int c,n;vector<Bits>need,ban;vector<int>lim;Bits dead;vector<vector<int>> link;vector<double> edgeQuote;
 double Qden;
 Cut(const Root&tt,int guard,const vector<vector<int>>&links):t(tt),c(guard),n(t.I.n),need(n),ban(n),lim(n),link(links),Qden(max<ll>(1,t.I.Q+t.base.g)){
  for(int i=0;i<n;i++){need[i].set(i);lim[i]=i<c?t.I.r[t.order[i]]:t.I.l[t.order[i]];}
  dead.set(c);for(int i=c-1;i>=0;i--){for(int y:t.I.suc[t.order[i]]){int j=t.pos[y];if(j<c){need[i]|=need[j];if(dead[j])dead.set(i);}else if(j==c)dead.set(i);else{ban[i].set(j);lim[i]=min(lim[i],j-1);}}if(lim[i]<=c)dead.set(i);}
  for(int j=c+1;j<n;j++){for(int x:t.I.pre[t.order[j]]){int i=t.pos[x];if(i>c){need[j]|=need[i];if(dead[i])dead.set(j);}else if(i==c)dead.set(j);else{ban[j].set(i);lim[j]=max(lim[j],i+1);}}if(lim[j]>=c)dead.set(j);}
 }
 static vector<int> dates(const Bits&x){vector<int>p;for(size_t i=x._Find_first();i<500;i=x._Find_next(i))p.push_back(int(i));return p;}
 double quote(int i,int j)const{if(i<0||j<0||i>=n||j>=n)return 0;int z=t.order[i]*n+t.order[j];return t.I.S[z]/Qden-t.I.R[z]/500000.;}
 Bits closure(Bits x)const{Bits z;for(size_t i=x._Find_first();i<500;i=x._Find_next(i))z|=need[i];return z;}
 bool closed(const Bits&x)const{return !(x&dead).any()&&closure(x)==x;}
 bool admiss(const Cone&a,const Cone&b)const{
  if(a.h.size()!=b.h.size()||(a.ban&b.set).any())return false;
  for(int u=0;u<(int)a.h.size();u++){int i=a.h[u],j=b.h[u];if(j>lim[i]||i<lim[j])return false;}return true;
 }
 struct P{Val z;ll cross;int maxd,mind,n_new_int;};
 P eval(const vector<int>&A,const vector<int>&B)const{
  Val result=t.base;ll ou=0,pv=0,corr=0;int mind=n+1,maxd=0,intbirth=0;
  for(int z=0;z<(int)A.size();z++){int i=A[z],j=B[z],x=t.order[i],y=t.order[j];ll u=t.I.o[y]-t.I.o[x],v=t.I.p[y]-t.I.p[x];result.c+=u*(t.P[j]-t.P[i+1])-v*(t.O[j]-t.O[i+1])+(ll)t.I.o[y]*t.I.p[x]-(ll)t.I.o[x]*t.I.p[y];corr+=ou*v-pv*u;ou+=u;pv+=v;mind=min(mind,j-i);maxd=max(maxd,j-i);
   auto change=[&](const vector<int>&E){return t.ed(E,i-1,j)+t.ed(E,j,i+1)+t.ed(E,j-1,i)+t.ed(E,i,j+1)-t.ed(E,i-1,i)-t.ed(E,i,i+1)-t.ed(E,j-1,j)-t.ed(E,j,j+1);};
   result.g+=change(t.I.S);result.r+=change(t.I.R);
   if(z){int h=A[z-1],v=B[z-1];int aa=(h+1==i),bb=(v+1==j),mult=aa+bb;if(mult){auto pairval=[&](const vector<int>&E){return mult*(t.ed(E,h,i)+t.ed(E,v,j)-t.ed(E,h,j)-t.ed(E,v,i));};result.g+=pairval(t.I.S);result.r+=pairval(t.I.R);}intbirth+=(aa!=bb);}
  }result.c+=corr;return{result,corr,maxd,mind,intbirth};
 }
 vector<int> mat(const vector<int>&A,const vector<int>&B)const{auto w=t.order;for(int i=0;i<(int)A.size();i++)swap(w[A[i]],w[B[i]]);return w;}
 vector<vector<Cone>> bank(bool left,int kmax,int cap,int reach,int native,int windowLen)const{
  int l=left?0:c+1,r=left?c:n;unordered_set<Bits>seen;vector<vector<Cone>> buckets(kmax+1);
  auto put=[&](const Bits&b,int kind){int k=b.count();if(!k||k>kmax||(b&dead).any()||!seen.insert(b).second)return;Cone p;p.set=b;p.h=dates(b);p.kind=kind;
    double net=0;int ports=0;for(int i:p.h){p.ban|=ban[i];if(i==0||!b[i-1]){net-=quote(i-1,i);ports++;}if(i+1>=n||!b[i+1]){net-=quote(i,i+1);ports++;}}
    // Original replacement averages only rank the small reservoirs; adoption uses the actual two settings.
    p.rank=net+ports*(55000./Qden-500./500000.);for(int s=1;s<k;s++)if(p.h[s]!=p.h[s-1]+1)p.rank+=0.15*(quote(p.h[s-1],p.h[s])-(55000./Qden-500./500000.));
    buckets[k].push_back(move(p));};
  for(int i=l;i<r;i++)if(!dead[i]){
   put(need[i],0);Bits x=need[i];for(int j=i+1;j<r&&j<i+windowLen;j++){if(dead[j])break;x|=need[j];put(x,1);}
   for(int j=i+2;j<r&&j<=i+reach;j++)if(!dead[j])put(need[i]|need[j],2);
   int c1=0;for(int j:link[i]){if(j>=r||j<l||j<=i+1||dead[j])continue;if(c1++>=native)break;Bits y=need[i]|need[j];put(y,3);int c2=0;
    for(int v:link[j]){if(v>=r||v<l||v<=j||dead[v])continue;if(c2++>=min(2,native))break;put(y|need[v],4);}}
  }
  if(cap>0)for(auto&bucket:buckets)if((int)bucket.size()>cap){
   // Preserve a fixed quota by physical start quantile before filling from the global native port ranking.
   sort(bucket.begin(),bucket.end(),[](auto&x,auto&y){if(x.rank!=y.rank)return x.rank>y.rank;return x.h<y.h;});
   vector<Cone>sel;vector<int> by(8);vector<char> keep(bucket.size());for(int z=0;z<(int)bucket.size()&&(int)sel.size()<cap;z++){
    int g=min(7,8*(bucket[z].h.front()-l)/max(1,r-l));if(by[g]<max(1,cap/16)){keep[z]=1;by[g]++;sel.push_back(bucket[z]);}}
   for(int z=0;z<(int)bucket.size()&&(int)sel.size()<cap;z++)if(!keep[z])sel.push_back(move(bucket[z]));bucket=move(sel);
  }
  return buckets;
 }
};
static vector<vector<int>> affinities(const Root&t){int n=t.I.n;double q=max<ll>(1,t.I.Q+t.base.g);vector<vector<int>>z(n);for(int i=0;i<n;i++){
 for(int j=i+1;j<n;j++)z[i].push_back(j);sort(z[i].begin(),z[i].end(),[&](int a,int b){auto f=[&](int j){int e=t.order[i]*n+t.order[j];return t.I.S[e]/q-t.I.R[e]/500000.;};double x=f(a),y=f(b);return x!=y?x>y:a<b;});}return z;}
struct Best{Val v;int c=-1,Lkind=0,Rkind=0,maxd=0,mind=0,internal=0;ll area=0;vector<int>A,B;};
static void print(const Ins&I,const Best&b){cerr<<"{\"score\":"<<I.score(b.v)<<",\"C\":"<<b.v.c<<",\"Gm\":"<<b.v.g<<",\"Rm\":"<<b.v.r<<",\"guard\":"<<b.c<<",\"k\":"<<b.A.size()<<",\"left_kind\":"<<b.Lkind<<",\"right_kind\":"<<b.Rkind<<",\"dmin\":"<<b.mind<<",\"dmax\":"<<b.maxd<<",\"interior_born\":"<<b.internal<<",\"area_fee\":"<<b.area<<",\"A\":[";for(int i=0;i<(int)b.A.size();i++)cerr<<(i?",":"")<<b.A[i];cerr<<"],\"B\":[";for(int i=0;i<(int)b.B.size();i++)cerr<<(i?",":"")<<b.B[i];cerr<<"]}";}
int cli(int argc,char**argv){ios::sync_with_stdio(false);cin.tie(nullptr);string root;bool audit=false;int k=14,cap=90,reach=7,native=3,step=5,wlen=4;for(int i=1;i<argc;i++){string s=argv[i];if(s=="--root")root=argv[++i];else if(s=="--audit")audit=true;else if(s=="--width")k=stoi(argv[++i]);else if(s=="--cap")cap=stoi(argv[++i]);else if(s=="--gap")reach=stoi(argv[++i]);else if(s=="--native")native=stoi(argv[++i]);else if(s=="--step")step=stoi(argv[++i]);else if(s=="--run")wlen=stoi(argv[++i]);else throw runtime_error("settings");}if(k<1||k>48||step<1||cap<0||wlen<1||reach<0||native<0)throw runtime_error("bounds");Ins I(cin);vector<int>order;int seed=-1;if(!root.empty())order=readord(root,I.n);else{array<double,4>coeff{.55,1.8,6.5,1e6};for(int q=0;q<4;q++){auto s=I.seed(coeff[q]);if(order.empty()||I.better(I.measure(s),I.measure(order))){order=move(s);seed=q;}}}Root t(I,order);auto links=affinities(t);
 ll all=0,geo=0,money=0,het=0,heter3=0,rawborn=0,ng=0;Best best,distinct,b3;best.v=distinct.v=b3.v=t.base;
 for(int c=1;c<I.n-1;c+=(audit?1:step)){Cut cut(t,c,links);
  if(audit){if(I.n>16)throw runtime_error("audit bounded");auto ca=[&](Bits x){Cone z;z.set=x;z.h=Cut::dates(x);for(int p:z.h)z.ban|=cut.ban[p];return z;};
   for(M aa=0;aa<bit(c);aa++)for(M bb=0;bb<bit(I.n-c-1);bb++){if(countbit(aa)!=countbit(bb))continue;Bits u(aa),v(bb<<(c+1));auto A=ca(u),B=ca(v);auto ord=cut.mat(A.h,B.h);bool z=cut.closed(u)&&cut.closed(v)&&cut.admiss(A,B);if(z!=I.geom(ord))throw runtime_error("cone geometry mismatch");auto h=I.measure(ord);auto e=cut.eval(A.h,B.h);if(h.c!=e.z.c||h.g!=e.z.g||h.r!=e.z.r)throw runtime_error("cone scalar mismatch");all++;geo+=z;money+=z&&h.c<=I.B;het+=z&&e.maxd>e.mind;heter3+=z&&e.maxd>e.mind&&A.h.size()>=3;}continue;}
  auto la=cut.bank(true,k,cap,reach,native,wlen),rb=cut.bank(false,k,cap,reach,native,wlen);ng++;for(int r=1;r<=k;r++)for(const auto&a:la[r])for(const auto&b:rb[r]){all++;if(!cut.admiss(a,b))continue;auto v=cut.eval(a.h,b.h);geo++;money+=v.z.c<=I.B;het+=v.maxd>v.mind;heter3+=v.maxd>v.mind&&r>=3;rawborn+=v.n_new_int;
   auto save=[&](Best&z){if(I.better(v.z,z.v))z={v.z,c,a.kind,b.kind,v.maxd,v.mind,v.n_new_int,v.cross,a.h,b.h};};save(best);if(v.maxd>v.mind)save(distinct);if(v.maxd>v.mind&&r>=3)save(b3);
  }
 }
 if(audit){cerr<<"{\"masks\":"<<all<<",\"geometry\":"<<geo<<",\"budget_legal\":"<<money<<",\"heterogeneous\":"<<het<<",\"heterogeneous_k3\":"<<heter3<<"}\n";return 0;}
 auto out=order;for(int i=0;i<(int)best.A.size();i++)swap(out[best.A[i]],out[best.B[i]]);auto m=I.measure(out);if(!I.geom(out)||m.c!=best.v.c||m.g!=best.v.g||m.r!=best.v.r)throw runtime_error("candidate replay");
 cerr<<setprecision(15)<<"{\"root_score\":"<<I.score(t.base)<<",\"input_seed\":"<<seed<<",\"guards\":"<<ng<<",\"pool_pairs\":"<<all<<",\"geom\":"<<geo<<",\"hard_legal\":"<<money<<",\"heterogeneous\":"<<het<<",\"heterogeneous_k3\":"<<heter3<<",\"new_interior_arc_evaluations\":"<<rawborn<<",\"best\":";print(I,best);cerr<<",\"hetero_best\":";print(I,distinct);cerr<<",\"hetero_k3_best\":";print(I,b3);cerr<<"}\n";for(int i=0;i<I.n;i++)cout<<out[i]+1<<(i+1==I.n?'\n':' ');return 0;
}
}
int main(int argc,char**argv){try{return cones::cli(argc,argv);}catch(const exception&e){cerr<<"cones: "<<e.what()<<"\n";return 2;}}
