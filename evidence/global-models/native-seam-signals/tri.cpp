/* Three-cohort cyclic exchange, an input-native CF2291A scheduling experiment. */
#define main duplex_triail_cli
#include "duplex.cpp"
#undef main
namespace tri {
using namespace duplex;using Bits=bitset<500>;
struct Proposal{Bits claimed,forbid;array<int,3>cnt{};double mark=0;int kind,seedrow;};
struct Move{Val s;ll cross=0;int mixed=0,affected=0,span=0;};
struct Tri{
 const Root&t;int n,g,h,z;array<int,3> st,en,to,from;vector<int>role,dest,event;vector<Bits>req,ex,fex;Bits dead;const vector<vector<int>>&native;double X;
 Tri(const Root&r,int first,int second,int deststep,const vector<vector<int>>&links):t(r),n(t.I.n),g(first),h(second),z(deststep),st{0,first+1,second+1},en{first,second,n},role(n,-1),dest(n,-1),event(n),req(n),ex(n),fex(n),native(links),X(max<ll>(1,t.I.Q+t.base.g)){
  for(int q=0;q<3;q++){to[q]=(q+z)%3;from[q]=(q+3-z)%3;for(int a=st[q];a<en[q];a++){role[a]=q;dest[a]=to[q];event[a]=2*q;req[a].set(a);}}
  event[g]=1;event[h]=3;dead.set(g);dead.set(h);
  for(int a=0;a<n;a++)if(role[a]>=0){int x=t.order[a],r=dest[a];if(max(t.I.l[x],st[r])>=min(t.I.r[x]+1,en[r]))dead.set(a);}
  auto imply=[&](int a,int b){if(role[b]<0)dead.set(a);else req[a].set(b);};
  for(auto [x,y]:t.I.arcs){int i=t.pos[x],j=t.pos[y];if(role[i]>=0 && 2*dest[i]>event[j])imply(i,j);if(role[j]>=0 && event[i]>2*dest[j])imply(j,i);
   if(role[i]>=0&&role[j]>=0&&dest[i]>dest[j]){ex[i].set(j);ex[j].set(i);}
  }
  for(int u=0;u<n;u++)if(role[u]>=0)for(int i=0;i<n;i++)if(req[i][u])req[i]|=req[u];
  Bits initial=dead;for(int i=0;i<n;i++)if(role[i]>=0){for(size_t j=req[i]._Find_first();j<500;j=req[i]._Find_next(j))fex[i]|=ex[j];if((req[i]&initial).any()||(req[i]&fex[i]).any())dead.set(i);}
 }
 double E(int x,int y)const{return x<0||y<0||x>=n||y>=n?0: t.ed(t.I.S,x,y)/X-t.ed(t.I.R,x,y)/500000.;}
 bool extendable(Bits a)const{if((a&dead).any())return false;for(size_t u=a._Find_first();u<500;u=a._Find_next(u))if((req[u]&~a).any()||(ex[u]&a).any())return false;return true;}
 array<vector<int>,3> groups(Bits a)const{array<vector<int>,3>v;for(size_t u=a._Find_first();u<500;u=a._Find_next(u)){int row=role[u];if(row<0)throw runtime_error("guard");v[row].push_back(u);}return v;}
 // Geometric check after the date-free implications: window and same-boundary comparisons, no whole-order recomputation needed.
 bool geometry(const array<vector<int>,3>&a,Bits selected)const{
  int k=a[0].size();if(a[1].size()!=size_t(k)||a[2].size()!=size_t(k))return false;
  for(int u=0;u<3;u++)for(int j=0;j<k;j++){int p=a[u][j],s=a[to[u]][j],x=t.order[p];if(s<t.I.l[x]||s>t.I.r[x])return false;
   if(s>p){for(int y:t.I.suc[x]){int v=t.pos[y];if(!selected[v]&&v<=s)return false;}}
   else{for(int y:t.I.pre[x]){int v=t.pos[y];if(!selected[v]&&v>=s)return false;}}
  }return true; // caller also checks transitive closure and mutual exclusions for the chosen names
 }
 Move eval(const array<vector<int>,3>&a)const{int k=a[0].size();Val v=t.base;array<ll,3>up{},vp{};ll area=0;int mixed=0,span=0,affected=0;
  for(int s=0;s<k;s++){array<ll,3>u{},p{};for(int r=0;r<3;r++){int i=a[r][s],j=a[from[r]][s];int old=t.order[i],neo=t.order[j];u[r]=t.I.o[neo]-t.I.o[old];p[r]=t.I.p[neo]-t.I.p[old];
    v.c+=u[r]*(t.P[n]-t.P[i+1])+p[r]*t.O[i];span=max(span,abs(i-j));
    v.g+=t.ed(t.I.S,i-1,j)+t.ed(t.I.S,j,i+1)-t.ed(t.I.S,i-1,i)-t.ed(t.I.S,i,i+1);
    v.r+=t.ed(t.I.R,i-1,j)+t.ed(t.I.R,j,i+1)-t.ed(t.I.R,i-1,i)-t.ed(t.I.R,i,i+1);
    if(!s||a[r][s-1]+1!=i)affected++;if(s+1==k||i+1!=a[r][s+1])affected++;
    if(s&&a[r][s-1]+1==i){int pr=a[r][s-1],src=a[from[r]][s-1];auto fix=[&](const vector<int>&M){return t.ed(M,src,j)-t.ed(M,src,i)-t.ed(M,pr,j)+t.ed(M,pr,i);};v.g+=fix(t.I.S);v.r+=fix(t.I.R);mixed+=src+1!=j;}
   }
   for(int q=0;q<3;q++)for(int r=0;r<3;r++){if(q<r)v.c+=u[q]*p[r];if(q<=r)area+=up[q]*p[r];else area+=u[r]*vp[q];}
   for(int q=0;q<3;q++){up[q]+=u[q];vp[q]+=p[q];}
  }v.c+=area;return {v,area,mixed,affected,span};
 }
 vector<int> mat(const array<vector<int>,3>&a)const{auto w=t.order;for(int r=0;r<3;r++)for(int s=0;s<(int)a[r].size();s++)w[a[to[r]][s]]=t.order[a[r][s]];return w;}
 vector<vector<vector<Proposal>>> banks(int kmax,int cap,int wid,int nativeDegree)const{
  vector<vector<vector<Proposal>>> bank(3,vector<vector<Proposal>>(kmax+1));array<unordered_set<Bits>,3>seen;
  for(int r=0;r<3;r++){
   auto put=[&](Bits a,int kind){if((a&dead).any()||!seen[r].insert(a).second)return;Proposal b;b.claimed=a;b.kind=kind;b.seedrow=r;int ports=0;double loss=0;
    for(size_t p=a._Find_first();p<500;p=a._Find_next(p)){int t0=(int)p;b.cnt[role[t0]]++;b.forbid|=ex[t0];if(!t0||!a[t0-1]){ports++;loss+=E(t0-1,t0);}if(t0+1>=n||!a[t0+1]){ports++;loss+=E(t0,t0+1);}}
    if((a&b.forbid).any())return;int K=*max_element(b.cnt.begin(),b.cnt.end());if(K>kmax)return;
    // weak native outgoing-boundary cost; a shape signal only. Full price is deliberately not used without all three repeated quotas.
    b.mark=ports*(55000./X-500./500000.)-loss+0.00003*(a.count()-K);bank[r][b.cnt[r]].push_back(b);};
   for(int i=st[r];i<en[r];i++)if(!dead[i]){put(req[i],0);Bits a=req[i];for(int j=i+1;j<en[r]&&j<i+wid;j++){if(dead[j])break;a|=req[j];put(a,1);}for(int p=i+2;p<en[r]&&p<=i+6;p++)if(!dead[p])put(req[i]|req[p],2);
    int used=0;for(int j:native[i]){if(j<=i+1||j>=en[r]||dead[j])continue;if(used++>=nativeDegree)break;Bits x=req[i]|req[j];put(x,3);int more=0;for(int b:native[j]){if(b<=j||b>=en[r]||dead[b])continue;if(more++>=min(2,nativeDegree))break;put(x|req[b],4);}}}
   for(auto&v:bank[r])if((int)v.size()>cap){stable_sort(v.begin(),v.end(),[](const auto&a,const auto&b){return a.mark>b.mark;});vector<Proposal>w;vector<bool> chosen(v.size());array<int,6>quota{};for(int q=0;q<(int)v.size()&&(int)w.size()<cap;q++){int x=st[r];while(x<en[r]&&!v[q].claimed[x])x++;int seg=min(5,(x-st[r])*6/max(1,en[r]-st[r]));if(quota[seg]<max(1,cap/12)){quota[seg]++;chosen[q]=true;w.push_back(v[q]);}}for(int i=0;i<(int)v.size()&&(int)w.size()<cap;i++)if(!chosen[i])w.push_back(v[i]);v=move(w);}
  }return bank;
 }
};
struct Win{Val z;int g=-1,h=-1,dir=-1,mix=0,edges=0,span=0;ll area=0;array<vector<int>,3>rows;};
static void emit(const Ins&I,const Win&w){cerr<<"{\"score\":"<<I.score(w.z)<<",\"C\":"<<w.z.c<<",\"Gm\":"<<w.z.g<<",\"Rm\":"<<w.z.r<<",\"g\":"<<w.g<<",\"h\":"<<w.h<<",\"direction\":"<<w.dir<<",\"partial_internal_born\":"<<w.mix<<",\"boundary_incidents\":"<<w.edges<<",\"span\":"<<w.span<<",\"cross_fee\":"<<w.area<<",\"k\":"<<w.rows[0].size()<<",\"date_sets\":[";for(int r=0;r<3;r++){cerr<<(r?",[":"[");for(int i=0;i<(int)w.rows[r].size();i++)cerr<<(i?",":"")<<w.rows[r][i];cerr<<']';}cerr<<"]}";}
int cli(int argc,char**argv){ios::sync_with_stdio(false);cin.tie(nullptr);string file;bool audit=false;int kmax=8,cap=12;for(int i=1;i<argc;i++){string a=argv[i];if(a=="--root")file=argv[++i];else if(a=="--audit")audit=true;else if(a=="--cap")cap=stoi(argv[++i]);else if(a=="--width")kmax=stoi(argv[++i]);else throw runtime_error("arg");}Ins I(cin);int n=I.n;vector<int>ord;int seed=-1;if(!file.empty())ord=readord(file,n);else{array<double,4>coeff{.55,1.8,6.5,1e6};for(int i=0;i<4;i++){auto q=I.seed(coeff[i]);if(ord.empty()||I.better(I.measure(q),I.measure(ord))){ord=move(q);seed=i;}}}Root t(I,ord);vector<vector<int>>links(n);double den=max<ll>(1,I.Q+t.base.g);for(int i=0;i<n;i++){for(int j=i+1;j<n;j++)links[i].push_back(j);stable_sort(links[i].begin(),links[i].end(),[&](int x,int y){auto f=[&](int j){return t.ed(I.S,i,j)/den-t.ed(I.R,i,j)/500000.;};return f(x)>f(y);});}
 set<pair<int,int>> guards;if(audit){if(n>15)throw runtime_error("micro limit");for(int g=1;g<n-2;g++)for(int h=g+2;h<n-1;h++)guards.emplace(g,h);}
 else for(int q=1;q<=7;q++){int g=q*n/8;for(int gap:{5,12,24,max(4,n/8),max(6,n/4),max(8,n/2)})if(g>0&&g+gap<n-1)guards.emplace(g,g+gap);}
 ll proposals=0,closed=0,balanced=0,geom=0,legal=0,large=0,crossClosure=0,born=0,audits=0;
 Win best,wide,birth;best.z=wide.z=birth.z=t.base;
 for(auto [g,h]:guards)for(int dir:{1,2}){Tri x(t,g,h,dir,links);
  if(audit){for(M m=0;m<bit(n);m++){if((m&bit(g))||(m&bit(h)))continue;Bits b(m);auto a=x.groups(b);if(a[0].size()!=a[1].size()||a[1].size()!=a[2].size())continue;audits++;auto w=x.mat(a);bool ok=I.geom(w),claim=x.extendable(b)&&x.geometry(a,b);if(ok!=claim)throw runtime_error("tri geometry mismatch");auto val=x.eval(a);auto real=I.measure(w);if(val.s.c!=real.c||val.s.g!=real.g||val.s.r!=real.r)throw runtime_error("tri component mismatch");geom+=ok;legal+=ok&&real.c<=I.B;large+=ok&&a[0].size()>=2;born+=ok&&val.mixed>0;}continue;}
  auto bs=x.banks(kmax,cap,4,3);unordered_set<Bits>tested;for(int k=1;k<=kmax;k++){// one independently generated parcel per source, with bounded count mismatch due cross-rail recruits
   for(int a0=max(1,k-1);a0<=k;a0++)for(int a1=max(1,k-1);a1<=k;a1++)for(int a2=max(1,k-1);a2<=k;a2++){if(max({a0,a1,a2})!=k)continue;
    for(const auto&A:bs[0][a0])for(const auto&B:bs[1][a1]){if((A.forbid&B.claimed).any())continue;Bits ab=A.claimed|B.claimed,fb=A.forbid|B.forbid;
     for(const auto&C:bs[2][a2]){proposals++;if((fb&C.claimed).any())continue;Bits u=ab|C.claimed;if(!tested.insert(u).second)continue;closed++;auto a=x.groups(u);if(a[0].size()!=a[1].size()||a[1].size()!=a[2].size()||a[0].size()>(size_t)kmax)continue;balanced++;if(!x.geometry(a,u))continue;geom++;auto v=x.eval(a);legal+=v.s.c<=I.B;large+=a[0].size()>=2;born+=v.mixed>0;crossClosure+=A.cnt[1]+A.cnt[2]+B.cnt[0]+B.cnt[2]+C.cnt[0]+C.cnt[1]>0;
      auto save=[&](Win&ww){if(I.better(v.s,ww.z))ww={v.s,g,h,dir,v.mixed,v.affected,v.span,v.cross,a};};save(best);if(a[0].size()>=2)save(wide);if(a[0].size()>=2&&v.mixed>0)save(birth);
     }
    }
   }
  }
 }
 if(audit){cerr<<"{\"audited_full_orders\":"<<audits<<",\"geometry\":"<<geom<<",\"legal\":"<<legal<<",\"at_least_two_triples\":"<<large<<",\"born_internal\":"<<born<<"}\n";return 0;}
 vector<int>out=ord;if(best.g>=0){Tri x(t,best.g,best.h,best.dir,links);out=x.mat(best.rows);}auto m=I.measure(out);if(!I.geom(out)||m.c!=best.z.c||m.g!=best.z.g||m.r!=best.z.r)throw runtime_error("tri final");
 cerr<<setprecision(16)<<"{\"root_score\":"<<I.score(t.base)<<",\"input_seed\":"<<seed<<",\"guard_pairs\":"<<guards.size()<<",\"tested\":"<<proposals<<",\"distinct_closures\":"<<closed<<",\"balanced\":"<<balanced<<",\"geometry\":"<<geom<<",\"legal\":"<<legal<<",\"at_least_two_triples\":"<<large<<",\"cross_rail_recruited\":"<<crossClosure<<",\"born_internal\":"<<born<<",\"best\":";emit(I,best);cerr<<",\"multi\":";emit(I,wide);cerr<<",\"multi_internal\":";emit(I,birth);cerr<<"}\n";
 for(int i=0;i<n;i++)cout<<out[i]+1<<(i+1==n?'\n':' ');return 0;}
}
int main(int argc,char**argv){try{return tri::cli(argc,argv);}catch(const exception&e){cerr<<"tri: "<<e.what()<<"\n";return 2;}}
