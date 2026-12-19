namespace rescue{
using namespace cones;using namespace duplex;
struct Repairs{Val v;vector<int>ord;ll visits=0;int moves=0;};
static Repairs insertion(const Ins&I,vector<int>ord,int sweeps,pair<int,int>lock){
 ll checked=0;int moves=0;
 for(int s=0;s<sweeps;s++){
  Root t(I,ord);Val best=t.base;int bi=-1,bj=-1;int n=I.n;vector<int>stopLeft(n),stopRight(n);
  int last=-1;for(int x=0;x<n;x++){int u=ord[x];if(x>=I.r[u])last=x;stopLeft[x]=last;}
  last=n;for(int x=n-1;x>=0;x--){int u=ord[x];if(x<=I.l[u])last=x;stopRight[x]=last;}
  auto locked=[&](int a,int b){return a>=0&&b<n&&ord[a]==lock.first&&ord[b]==lock.second;};
  for(int i=0;i<n;i++){int x=ord[i];int lo=I.l[x],hi=I.r[x];for(int y:I.pre[x])lo=max(lo,t.pos[y]+1);for(int y:I.suc[x])hi=min(hi,t.pos[y]-1);
   if(i)lo=max(lo,stopLeft[i-1]+1);if(i+1<n)hi=min(hi,stopRight[i+1]-1);
   if(lock.first>=0&&(locked(i-1,i)||locked(i,i+1)))continue;
   for(int j=lo;j<=hi;j++)if(i!=j){if(lock.first>=0&&(i<j?locked(j,j+1):locked(j-1,j)))continue;
    Val z=t.base;if(i<j){z.c+=(ll)I.p[x]*(t.O[j+1]-t.O[i+1])-(ll)I.o[x]*(t.P[j+1]-t.P[i+1]);}else{z.c+=(ll)I.o[x]*(t.P[i]-t.P[j])-(ll)I.p[x]*(t.O[i]-t.O[j]);}
    if(z.c>I.B)continue;checked++;
    auto add=[&](const vector<int>&E){return i<j?t.ed(E,i-1,i+1)+t.ed(E,j,i)+t.ed(E,i,j+1)-t.ed(E,i-1,i)-t.ed(E,i,i+1)-t.ed(E,j,j+1):
      t.ed(E,j-1,i)+t.ed(E,i,j)+t.ed(E,i-1,i+1)-t.ed(E,j-1,j)-t.ed(E,i-1,i)-t.ed(E,i,i+1);};
    z.g+=add(I.S);z.r+=add(I.R);if(I.better(z,best)){best=z;bi=i;bj=j;}
   }}
  if(bi>=0){int x=ord[bi];ord.erase(ord.begin()+bi);ord.insert(ord.begin()+bj,x);auto v=I.measure(ord);if(!I.geom(ord)||v.c!=best.c||v.g!=best.g||v.r!=best.r)throw runtime_error("single insertion mismatch");moves++;}
 }
 return {I.measure(ord),move(ord),checked,moves};
}
struct Packed{Val z{};vector<int>A,B;int cut=-1;int na=0;};
static int run(int argc,char**argv){ios::sync_with_stdio(false);cin.tie(nullptr);string file,dump;int sweeps=8,step=5;for(int i=1;i<argc;i++){string a=argv[i];if(a=="--root")file=argv[++i];else if(a=="--dump")dump=argv[++i];else if(a=="--sweeps")sweeps=stoi(argv[++i]);else if(a=="--step")step=stoi(argv[++i]);else throw runtime_error("argument");}
 Ins I(cin);auto ord=readord(file,I.n);Root t(I,ord);if(t.base.c>I.B)throw runtime_error("requires a legal root");auto links=affinities(t);vector<vector<Packed>> bins(6);ll eligible=0;int n=I.n;
 for(int c=1;c<n-1;c+=step){Cut cut(t,c,links);auto L=cut.bank(true,14,90,7,3,4),R=cut.bank(false,14,90,7,3,4);for(int k=3;k<=14;k++)for(const auto&a:L[k])for(const auto&b:R[k]){
  if(!cut.admiss(a,b))continue;auto v=cut.eval(a.h,b.h);if(v.z.c>I.B||v.maxd==v.mind||v.maxd<max(5,n/24)||v.n_new_int==0)continue;eligible++;int bucket=(k==3?0:k<=6?1:2)*2+(v.maxd>n/8);auto&bin=bins[bucket];
  if(bin.size()==2&&!I.better(v.z,bin.back().z))continue;bool exists=false;for(auto&p:bin)exists|=(p.A==a.h&&p.B==b.h);if(exists)continue;bin.push_back({v.z,a.h,b.h,c,v.n_new_int});stable_sort(bin.begin(),bin.end(),[&](auto&u,auto&v){return I.better(u.z,v.z);});if(bin.size()>2)bin.pop_back();
 }}
 auto base=insertion(I,ord,sweeps,{-1,-1});vector<int>answer=base.ord;Val top=base.v;int idx=0;
 auto emit=[&](const string&name,const vector<int>&ww){if(dump.empty())return;filesystem::create_directories(dump);ofstream out(filesystem::path(dump)/(name+".ord"));if(!out)throw runtime_error("dump failure");for(int i=0;i<(int)ww.size();i++)out<<ww[i]+1<<(i+1==(int)ww.size()?'\n':' ');};emit("baseline",base.ord);
 cerr<<setprecision(15)<<"{\"base_score\":"<<I.score(t.base)<<",\"root_repaired\":"<<I.score(base.v)<<",\"base_repairs\":"<<base.moves<<",\"base_evals\":"<<base.visits<<",\"eligible_occurrences\":"<<eligible<<",\"sweeps\":"<<sweeps<<",\"alternatives\":[";bool comma=false;
 for(int h=0;h<6;h++)for(auto&p:bins[h]){auto w=ord;for(int s=0;s<(int)p.A.size();s++)swap(w[p.A[s]],w[p.B[s]]);if(!I.geom(w))throw runtime_error("bad packet");vector<pair<int,int>> interior;
  for(int s=1;s<(int)p.A.size();s++){bool l=p.A[s]==p.A[s-1]+1,r=p.B[s]==p.B[s-1]+1;if(l==r)continue;if(l)interior.push_back({ord[p.B[s-1]],ord[p.B[s]]});else interior.push_back({ord[p.A[s-1]],ord[p.A[s]]});}
  if(interior.empty())throw runtime_error("no birth");auto price=[&](pair<int,int>e){int k=e.first*n+e.second;return (double)I.S[k]/max<ll>(1,I.Q+t.base.g)-(double)I.R[k]/500000;};sort(interior.begin(),interior.end(),[&](auto&x,auto&y){return price(x)>price(y);});
  auto unlocked=insertion(I,w,sweeps,{-1,-1});auto locked=insertion(I,w,sweeps,interior[0]);auto persist=[&](const vector<int>&seq){vector<int>pos(n);for(int k=0;k<n;k++)pos[seq[k]]=k;int z=0;for(auto [x,y]:interior)z+=pos[x]+1==pos[y];return z;};
  if(I.better(unlocked.v,top)){top=unlocked.v;answer=unlocked.ord;}if(I.better(locked.v,top)){top=locked.v;answer=locked.ord;}
  emit(to_string(idx)+"-initial",w);emit(to_string(idx)+"-free",unlocked.ord);emit(to_string(idx)+"-lock",locked.ord);if(comma)cerr<<',';comma=true;cerr<<"{\"idx\":"<<idx++<<",\"bin\":"<<h<<",\"k\":"<<p.A.size()<<",\"guard\":"<<p.cut<<",\"initial\":"<<I.score(p.z)<<",\"free\":"<<I.score(unlocked.v)<<",\"lock\":"<<I.score(locked.v)<<",\"free_evals\":"<<unlocked.visits<<",\"lock_evals\":"<<locked.visits<<",\"free_moves\":"<<unlocked.moves<<",\"lock_moves\":"<<locked.moves<<",\"born\":"<<interior.size()<<",\"survive_free\":"<<persist(unlocked.ord)<<",\"survive_lock\":"<<persist(locked.ord)<<",\"A\":[";for(int i=0;i<(int)p.A.size();i++)cerr<<(i?",":"")<<p.A[i];cerr<<"],\"B\":[";for(int i=0;i<(int)p.B.size();i++)cerr<<(i?",":"")<<p.B[i];cerr<<"]}";
 }
 cerr<<"],\"best_including_native\":"<<I.score(top)<<"}\n";for(int j=0;j<n;j++)cout<<answer[j]+1<<(j+1==n?'\n':' ');return 0;
}
}
int main(int argc,char**argv){try{return rescue::run(argc,argv);}catch(const exception&e){cerr<<"rescue: "<<e.what()<<"\n";return 2;}}
