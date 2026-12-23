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
static vector<int> readord(const string&f,int n){ifstream in(f);if(!in)throw runtime_error("unreadable root");vector<int>a;int x;while(in>>x)a.push_back(x-1);if((int)a.size()!=n)throw runtime_error("root count");return a;}
}
namespace wordswitch{using namespace duplex;}
namespace wordswitch{
// Bounded ordinary intact-word fee repair; no assumption that all attainable feasible bills can be reached.
vector<int>feerepair(const Ins&I,vector<int>w,int turns,int&used){int n=I.n;for(int rr=0;rr<turns;rr++){if(I.measure(w).c<=I.B)break;vector<int>pos(n);vector<ll>O(n+1),P(n+1);for(int i=0;i<n;i++)pos[w[i]]=i,O[i+1]=O[i]+I.o[w[i]],P[i+1]=P[i]+I.p[w[i]];ll best=0;int ai=0,aj=0,ak=0;for(int k=1;k<=min(n,8);k++){int left=-1;vector<int>upper(n,n);for(int t=n-1,b=n;t>=0;t--){if(t-k<I.l[w[t]])b=t;upper[t]=b;}for(int i=0;i+k<=n;i++){if(i&&i-1+k>I.r[w[i-1]])left=i-1;int a=left+1,b=(i+k<n?upper[i+k]:n)-k;for(int t=i;t<i+k;t++){int u=w[t];a=max(a,I.l[u]-(t-i));b=min(b,I.r[u]-(t-i));for(int v:I.pre[u])if(pos[v]<i)a=max(a,pos[v]+1);for(int v:I.suc[u])if(pos[v]>=i+k)b=min(b,pos[v]-k);}ll o=O[i+k]-O[i],p=P[i+k]-P[i];for(int j=a;j<i;j++){ll d=o*(P[i]-P[j])-p*(O[i]-O[j]);if(d<best)best=d,ai=i,aj=j,ak=k;}for(int j=i+1;j<=b&&!w.empty();j++){ll d=p*(O[j+k]-O[i+k])-o*(P[j+k]-P[i+k]);if(d<best)best=d,ai=i,aj=j,ak=k;}}}
 if(!ak)break;ll old=I.measure(w).c;if(aj<ai)rotate(w.begin()+aj,w.begin()+ai,w.begin()+ai+ak);else rotate(w.begin()+ai,w.begin()+ai+ak,w.begin()+aj+ak);if(!I.geom(w)||I.measure(w).c-old!=best)throw runtime_error("word-fee repair delta");used++;}return w;}
}
namespace cells{
using namespace duplex;using Z=__int128_t;
struct Domain{const Ins&I;int n;vector<int>e,d;vector<vector<int>>out,pred;vector<bitset<500>>arrow;vector<int>in;Domain(const Ins&i,const vector<int>&topo):I(i),n(i.n),e(i.l),d(i.r),out(n),pred(n),arrow(n),in(n){for(auto[u,v]:I.arcs)if(!arrow[u][v])arrow[u].set(v),out[u].push_back(v),pred[v].push_back(u),in[v]++;for(int u:topo)for(int v:out[u])e[v]=max(e[v],e[u]+1);for(auto it=topo.rbegin();it!=topo.rend();it++)for(int v:out[*it])d[*it]=min(d[*it],d[v]-1);for(int q=0;q<n;q++)if(e[q]>d[q])throw runtime_error("incompatible native windows");}};
struct Prefix{const Domain&g;int n,t=0,last=-1;vector<int>in,byD,live,slack;vector<char>done;int zero,oneAfter,zeroAfter;Prefix(const Domain&gg):g(gg),n(g.n),in(g.in),byD(n),live(n),slack(n),done(n){for(int d:g.d)byD[d]++;iota(live.begin(),live.end(),0);}
 void analyze(){zero=zeroAfter=oneAfter=n;int count=0;for(int d=t;d<n;d++){count+=byD[d];int s=slack[d]=d-t+1-count;if(s<0)throw runtime_error("known prefix has lost its hard-window completion");if(s==0){if(zero==n)zero=d;if(d>t&&zeroAfter==n)zeroAfter=d;}if(s==1&&d>t&&oneAfter==n)oneAfter=d;}if(t<n&&zero==n)throw runtime_error("last due day not tight");}
 bool eligible(int x)const{return !done[x]&&!in[x]&&g.e[x]<=t&&g.d[x]<=zero;}
 int criticalAfter(int j)const{return oneAfter<g.d[j]?min(oneAfter,zeroAfter):zeroAfter;}
 bool follows(int j,int x)const{return j!=x&&!done[x]&&t+1<n&&g.e[x]<=t+1&&g.d[x]<=criticalAfter(j)&&in[x]==(g.arrow[j][x]?1:0);}
 void take(int x){if(!eligible(x))throw runtime_error("bad original prefix release");done[x]=true;--byD[g.d[x]];for(int y:g.out[x])in[y]--;last=x;t++;}
 // tau_j for a prefix of h following names and next tight date (j=0..h). Independent of which names will be selected.
 struct Tau{vector<int>valid,next;};Tau criticals(int h)const{Tau v{vector<int>(h,n),vector<int>(h+1,n)};for(int d=max(t,t+h-1);d<n;d++){int s=slack[d];if(s<0||s>h)continue;if(s<h&&v.valid[s]==n)v.valid[s]=d;if(d>=t+h&&v.next[s]==n)v.next[s]=d;}return v;}
 bool word(const vector<int>&x,const Tau&tau,int&next)const{int h=x.size();if(t+h>n||(int)tau.next.size()!=h+1)return false;bitset<500>seen;vector<int>due;for(int i=0;i<h;i++){int v=x[i];if(v<0||v>=n||done[v]||seen[v]||g.e[v]>t+i||g.d[v]<t+i)return false;for(int u:g.pred[v])if(!done[u]&&!seen[u])return false;seen.set(v);due.push_back(g.d[v]);}sort(due.begin(),due.end());for(int j=0;j<h;j++)if(tau.valid[j]<n&&due[h-j-1]>tau.valid[j])return false;next=n;for(int j=0;j<=h;j++)if(tau.next[j]<n){int f=due.end()-upper_bound(due.begin(),due.end(),tau.next[j]);if(f==j)next=min(next,tau.next[j]);}return true;}
};
}
namespace cells{
struct Q{long long p=0,q=1;Q(long long a=0,long long b=1){if(!b)throw runtime_error("finite rational required");if(b<0)a=-a,b=-b;auto g=gcd(llabs(a),b);p=a/g;q=b/g;}double f()const{return (double)p/q;}friend bool operator<(Q a,Q b){return (Z)a.p*b.q<(Z)b.p*a.q;}friend bool operator==(Q a,Q b){return a.p==b.p&&a.q==b.q;}friend bool operator!=(Q a,Q b){return !(a==b);}};
struct At{Q x;int dir=0;bool operator<(const At&b)const{return x!=b.x?x<b.x:dir<b.dir;}};
struct Interval{Q lo{0},hi{1};int incL=1,incH=1,empty=0;int dl=-1,dh=-1;void clip(int a,int b,bool weak,int t){if(!b){if(a<0||(!a&&!weak))empty=1;return;}Q s{-(ll)a,b};if(b>0){if(lo<s)lo=s,incL=weak,dl=t;else if(lo==s)incL&=weak;}else{if(s<hi)hi=s,incH=weak,dh=t;else if(s==hi)incH&=weak;}if(hi<lo||(hi==lo&&!(incL&&incH)))empty=1;}
 bool contains(At z)const{if(empty||z.x<lo||hi<z.x)return false;if(z.x==lo&&(z.dir<0||(z.dir==0&&!incL)))return false;if(z.x==hi&&(z.dir>0||(z.dir==0&&!incH)))return false;return true;}
 double mass()const{return max(0.,hi.f()-lo.f());}
};
Q mediant(Q a,Q b){return Q(a.p+b.p,a.q+b.q);}
void fq(ostream&o,Q v){o<<'['<<v.p<<','<<v.q<<']';}
}
namespace cells{
struct Choice{int x,a,b,c;}; // integer native contexts; mixture score=a+alpha*(b-a)+beta*(c-a)
struct Model{const Ins&I;const vector<int>&anchor;const int n;Domain geom;vector<int>rank,edge,globalOpen,staticB,staticC;vector<vector<int>>fwd;ll X;int K=12;Model(const Ins&i,const vector<int>&q):I(i),anchor(q),n(i.n),geom(i,q),rank(n),edge(n*n),globalOpen(n),staticB(n),staticC(n),fwd(n),X(max<ll>(1,I.Q+I.measure(anchor).g)){for(int t=0;t<n;t++)rank[anchor[t]]=t;
 ll O=accumulate(I.o.begin(),I.o.end(),0LL),P=accumulate(I.p.begin(),I.p.end(),0LL);
 for(int x=0;x<n;x++)for(int y=0;y<n;y++)edge[x*n+y]=unit(I.S[x*n+y],X)-unit(I.R[x*n+y],500000);
 for(int x=0;x<n;x++){vector<pair<int,int>>s;int in=-100000000;for(int y=0;y<n;y++)if(y!=x){s.emplace_back(-edge[x*n+y],y);in=max(in,edge[y*n+x]);}int h=min<int>(K,s.size());partial_sort(s.begin(),s.begin()+h,s.end());for(int j=0;j<h;j++)fwd[x].push_back(s[j].second);globalOpen[x]=h?-s[0].first:0;int smith=unit(O*I.p[x]-P*I.o[x],I.B);staticB[x]=(globalOpen[x]+(n>1?in:0))/2+smith/3-110*rank[x];staticC[x]=smith+globalOpen[x]/4-45*geom.d[x];}}
 int unit(ll a,ll b)const{Z x=(Z)10000*n*a/b;return (int)max<Z>(-3000000,min<Z>(3000000,x));}
 int arc(int x,int y)const{return x<0||y<0?0:edge[x*n+y];}
};
struct Tokens{int64_t cells=0,available=0,consider=0,follower=0;};
struct Context{const Model&m;Prefix p;vector<int>res;ll so,sp;Context(const Model&mm):m(mm),p(m.geom),res(m.anchor),so(accumulate(m.I.o.begin(),m.I.o.end(),0LL)),sp(accumulate(m.I.p.begin(),m.I.p.end(),0LL)){}
 void choices(vector<Choice>&v,int mode,Tokens&count){p.analyze();auto&I=m.I;int t=p.t,prev=p.last,first=res[0];vector<int>next0,next1;if(mode==2&&t+1<m.n){for(int x:res)if(!p.in[x]&&m.geom.e[x]<=t+1){if(m.geom.d[x]<=p.zeroAfter)next0.push_back(x);if(m.geom.d[x]<=min(p.oneAfter,p.zeroAfter))next1.push_back(x);}}ll beforeO=0,beforeP=0;int rank=0;v.clear();for(int x:res){if(p.eligible(x)){count.available++;int a=-230*rank,b=0,c=0;
 if(mode==0)b=m.staticB[x],c=m.staticC[x];else{int now=m.arc(prev,x),baseEdge=m.arc(prev,first),follow=0;if(t+1<m.n){if(mode==1)follow=m.globalOpen[x];else if(mode==2){bool got=false;for(int y:m.fwd[x]){count.follower++;if(p.follows(x,y)){follow=m.arc(x,y);got=true;break;}}if(!got){ // No retained candidate: a feasible second original name always exists. Find the best of all actual next names.
  follow=INT_MIN;auto&U=p.criticalAfter(x)==p.zeroAfter?next0:next1;for(int y:U)if(y!=x)follow=max(follow,m.arc(x,y));for(int y:m.geom.out[x])if(p.in[y]==1&&m.geom.e[y]<=t+1&&m.geom.d[y]<=p.criticalAfter(x))follow=max(follow,m.arc(x,y));if(follow==INT_MIN)throw runtime_error("conditional legal original first has no second");}}}
 int seam=0;if(rank){int l=res[rank-1],r=rank+1<(int)res.size()?res[rank+1]:-1;seam=m.arc(l,r)-m.arc(l,x)-m.arc(x,r)+now+m.arc(x,first)-baseEdge;}
 ll delta=(ll)I.o[x]*beforeP-(ll)I.p[x]*beforeO;int paid=seam-m.unit(delta,I.B),fee= m.unit(so*I.p[x]-sp*I.o[x],I.B);b=paid+(now-baseEdge)/3+follow/3+fee/18-38*rank;c=now+follow*7/8+fee/4-m.unit(delta,I.B)/5-8*rank;
 if(mode==3){ // real immediately visible contact alone, no remote second-step forecast or change in pre-existing seams
 b=now-baseEdge-m.unit(delta,I.B)-38*rank;c=now+fee/4-8*rank;}}
 v.push_back({x,a,b,c});}beforeO+=I.o[x];beforeP+=I.p[x];rank++;}if(v.empty())throw runtime_error("exact native topological/window context empty");count.cells++;count.consider+=res.size();}
 void take(int x){p.take(x);auto i=find(res.begin(),res.end(),x);if(i==res.end())throw runtime_error("residual anchor lost job");res.erase(i);so-=m.I.o[x];sp-=m.I.p[x];}
};
struct Schedule{vector<int>cal;Interval region;Val v;Tokens work;int maxd=0,changed=0,oldarcs=0,lateFirst=-1;};
struct Payment{Q x;int ray;}; // alpha=(4-ray)/4*x, beta=ray/4*x
Schedule decode(const Model&m,At at,int ray,int mode){Schedule z;Context ctx(m);vector<Choice>v;for(int t=0;t<m.n;t++){ctx.choices(v,mode,z.work);int chosen=-1,a0=0,b0=0;Z high=0;int slope=0;auto line=[&](Choice q){return pair{4*q.a,(4-ray)*(q.b-q.a)+ray*(q.c-q.a)};};for(auto c:v){auto[a,b]=line(c);Z val=(Z)a*at.x.q+(Z)b*at.x.p;int sl=at.dir*b;if(chosen<0||val>high||(val==high&&(sl>slope||(sl==slope&&c.x<chosen))))chosen=c.x,a0=a,b0=b,high=val,slope=sl;}for(auto c:v)if(c.x!=chosen){auto[a,b]=line(c);z.region.clip(a0-a,b0-b,chosen<c.x,t);}z.cal.push_back(chosen);z.changed+=chosen!=m.anchor[t];z.maxd=max(z.maxd,abs(m.rank[chosen]-t));if(z.lateFirst<0&&chosen!=m.anchor[t])z.lateFirst=t;if(t&&m.rank[chosen]==m.rank[z.cal[t-1]]+1)z.oldarcs++;ctx.take(chosen);}if(z.region.empty||!z.region.contains(at)||!m.I.geom(z.cal))throw runtime_error("decoded individual physical cell containment");z.v=m.I.measure(z.cal);return z;}
}
namespace cells{
uint64_t sig(const vector<int>&a){uint64_t z=1469598103934665603ULL;for(int x:a){z^=x+1;z*=1099511628211ULL;}return z;}
struct Rec{At ask;Schedule s;int seen=1;};
struct Ray{const Model&m;int mode,rho;vector<Rec>rec;vector<int>history;set<At>asked;int best=-1,calls=0;bool all=false;Tokens work;Ray(const Model&mm,int md,int r):m(mm),mode(md),rho(r){}
 int cover(At x)const{for(int i=0;i<(int)rec.size();i++)if(rec[i].s.region.contains(x))return i;return -1;}
 int call(At a){int predicted=cover(a);auto p=decode(m,a,rho,mode);calls++;asked.insert(a);work.cells+=p.work.cells;work.consider+=p.work.consider;work.follower+=p.work.follower;work.available+=p.work.available;int id=-1;for(int j=0;j<(int)rec.size();j++)if(rec[j].s.cal==p.cal){id=j;auto&r=rec[j].s.region;if(r.lo!=p.region.lo||r.hi!=p.region.hi||r.incL!=p.region.incL||r.incH!=p.region.incH)throw runtime_error("same policy calendar has different parameter cell");break;}
 if(predicted>=0&&predicted!=id)throw runtime_error("policy identity predicted incorrectly from the existing exact cell");if(id<0){id=rec.size();for(auto&v:rec){auto&r=v.s.region;if(max(r.lo,p.region.lo)<min(r.hi,p.region.hi)||(r.contains({p.region.lo,0})&&p.region.incL)||(r.contains({p.region.hi,0})&&p.region.incH))throw runtime_error("different physical policy cells overlap");}rec.push_back({a,move(p),1});}else rec[id].seen++;history.push_back(id);if(best<0||m.I.better(rec[id].s.v,rec[best].s.v))best=id;return id;}
 struct Gap{Q a,b;double w;};vector<Gap>gaps()const{vector<pair<Q,Q>>z;for(auto&u:rec)z.emplace_back(u.s.region.lo,u.s.region.hi);sort(z.begin(),z.end());Q at=0;vector<Gap>r;for(auto[l,h]:z){if(at<l)r.push_back({at,l,l.f()-at.f()});at=max(at,h);}if(at<Q{1})r.push_back({at,Q{1},1-at.f()});sort(r.begin(),r.end(),[](auto&a,auto&b){return a.w!=b.w?a.w>b.w:a.a<b.a;});return r;}
 vector<pair<double,At>>near()const{vector<pair<double,At>>v;for(auto&b:rec){auto&r=b.s.region;double s=m.I.score(b.s.v);if(!r.incL&&cover({r.lo,0})<0)v.push_back({s+.00001,{r.lo,0}});if(!r.incH&&cover({r.hi,0})<0)v.push_back({s+.00001,{r.hi,0}});if(Q{0}<r.lo&&cover({r.lo,-1})<0)v.push_back({s,{r.lo,-1}});if(r.hi<Q{1}&&cover({r.hi,1})<0)v.push_back({s,{r.hi,1}});}sort(v.begin(),v.end(),[](auto&a,auto&b){return a.first!=b.first?a.first>b.first:a.second<b.second;});return v;}
 void grid(int count){for(int i=0;i<count;i++)call({Q(i,max(1,count-1)),0});}
 void adaptive(int lim){vector<Q>init={0,1,Q(1,2),Q(3,4),Q(1,4),Q(15,16),Q(1,16)};for(Q x:init)if(calls<lim&&cover({x,0})<0)call({x,0});for(;calls<lim;){auto g=gaps();auto h=near();if(g.empty()&&h.empty()){all=true;break;}if(!g.empty()&&(calls%4==2||h.empty()))call({mediant(g.front().a,g.front().b),0});else call(h.front().second);}}
 void exhaustive(int cap){call({Q{0},0});Q at=0;while(at<Q{1}){if(calls>cap)throw runtime_error("bounded policy ray verification cap exceeded");int i=cover({at,1});if(i<0)i=call({at,1});Q next=rec[i].s.region.hi;if(!(at<next))throw runtime_error("symbolic sweep did not advance");if(cover({next,0})<0)call({next,0});at=next;}all=true;if(!near().empty()||!gaps().empty())throw runtime_error("incomplete exact parameter ray");}
 double coverage()const{double n=0;for(auto&x:rec)n+=x.s.region.mass();return n;}
};
}
namespace cells{
void ar(ostream&o,const vector<int>&v){o<<'[';for(int i=0;i<(int)v.size();i++){if(i)o<<',';o<<v[i];}o<<']';}
struct Audit{int rawPrefixes=0,eligiblePairs=0,points=0,probes=0,domain=0,onlyPoint=0;};
Audit independent(const Model&m,int md,int rho,Ray&ray){if(m.n>8)throw runtime_error("bounded audit supports at most 8 original names");Audit z;set<vector<int>>pref;vector<int>ord(m.n);iota(ord.begin(),ord.end(),0);do{if(m.I.geom(ord))for(int j=0;j<m.n;j++)pref.emplace(ord.begin(),ord.begin()+j);}while(next_permutation(ord.begin(),ord.end()));set<Q>events{{0},{1}};vector<Choice>ret;map<vector<int>,vector<Choice>>cache;for(auto&q:pref){Context c(m);for(int u:q){c.p.analyze();c.take(u);}Tokens work;c.choices(ret,md,work);cache[q]=ret;z.rawPrefixes++;for(int i=0;i<(int)ret.size();i++)for(int j=0;j<i;j++){auto x=ret[i],y=ret[j];ll A=4*(x.a-y.a),B=(4-rho)*(x.b-x.a-y.b+y.a)+rho*(x.c-x.a-y.c+y.a);if(!B)continue;Q f{-A,B};if(!(f<Q{0})&&!(Q{1}<f))events.insert(f);z.eligiblePairs++;}}
 // Deliberately no cell clipping in this oracle; replay independent prefix competition at every global event and in every open interval. Prefixes recovered from all actual full original orders, not from sweep.
 auto direct=[&](Q x){vector<int>q;for(int t=0;t<m.n;t++){auto&v=cache.at(q);Z mx=0;int u=-1;for(auto c:v){Z value=(Z)4*c.a*x.q+(Z)((4-rho)*(c.b-c.a)+rho*(c.c-c.a))*x.p;if(u<0||value>mx||(value==mx&&c.x<u))mx=value,u=c.x;}q.push_back(u);}int j=ray.cover({x,0});if(j<0||ray.rec[j].s.cal!=q)throw runtime_error("direct policy ray all-prefix arrangement mismatch");z.probes++;};Q prior;int j=0;for(Q x:events){direct(x);if(j++)direct(mediant(prior,x));prior=x;}z.points=events.size();z.domain=ray.rec.size();for(auto&v:ray.rec)z.onlyPoint+=v.s.region.lo==v.s.region.hi;return z;}
int mainpolicy(int argc,char**argv){ios::sync_with_stdio(false);cin.tie(nullptr);string rr;int mode=2,count=21,rho=2,arm=1,trace=0,audit=0;for(int j=1;j<argc;j++){string s=argv[j];if(s=="--root")rr=argv[++j];else if(s=="--mode")mode=stoi(argv[++j]);else if(s=="--ray")rho=stoi(argv[++j]);else if(s=="--calls")count=stoi(argv[++j]);else if(s=="--arm")arm=stoi(argv[++j]);else if(s=="--trace")trace=1;else if(s=="--audit")audit=1;else throw runtime_error("policy ray args");}if(mode<0||mode>3||rho<0||rho>4||arm<0||arm>2||count<1||count>1800)throw runtime_error("bounded contextual ray");Ins I(cin);vector<int>r;int repairs=0;if(rr.empty()){for(double v:{.07,.32,1.,2.4,9.,1e6}){auto c=I.seed(v);if(r.empty()||I.better(I.measure(c),I.measure(r)))r=move(c);}if(I.measure(r).c>I.B)r=wordswitch::feerepair(I,r,96,repairs);}else r=readord(rr,I.n);Model m(I,r);Ray ray(m,mode,rho);if(arm==0)ray.grid(count);else if(arm==1)ray.adaptive(count);else ray.exhaustive(count);Audit au;if(audit){if(arm!=2)throw runtime_error("all-prefix original audit requires sweep");au=independent(m,mode,rho,ray);}int win=ray.best;auto&bv=ray.rec[win].s;auto out=I.better(bv.v,I.measure(r))?bv.cal:r;auto v=I.measure(out);if(!I.geom(out))throw runtime_error("real final output invalid");if(argc>1){cerr<<setprecision(17)<<"{\"n\":"<<I.n<<",\"repairs\":"<<repairs<<",\"mode\":"<<mode<<",\"ray\":"<<rho<<",\"arm\":"<<arm<<",\"calls\":"<<ray.calls<<",\"cells\":"<<ray.rec.size()<<",\"full_ray_visited\":"<<(ray.all?"true":"false")<<",\"covered_length_not_points\":"<<ray.coverage()<<",\"base\":"<<I.score(I.measure(r))<<",\"base_C\":"<<I.measure(r).c<<",\"B\":"<<I.B<<",\"winner0\":"<<win<<",\"final\":"<<I.score(v)<<",\"C\":"<<v.c<<",\"work\":["<<ray.work.cells<<','<<ray.work.consider<<','<<ray.work.available<<','<<ray.work.follower<<"],\"history0\":";ar(cerr,ray.history);cerr<<",\"independent_micro\":["<<au.rawPrefixes<<','<<au.eligiblePairs<<','<<au.points<<','<<au.probes<<','<<au.domain<<','<<au.onlyPoint<<"],\"records\":[";for(int i=0;i<(int)ray.rec.size();i++){auto&x=ray.rec[i];auto&s=x.s;if(i)cerr<<',';cerr<<"{\"query\":";fq(cerr,x.ask.x);cerr<<",\"direction\":"<<x.ask.dir<<",\"lo\":";fq(cerr,s.region.lo);cerr<<",\"hi\":";fq(cerr,s.region.hi);cerr<<",\"closed\":["<<s.region.incL<<','<<s.region.incH<<"],\"tight_slot0\":["<<s.region.dl<<','<<s.region.dh<<"],\"multiplicity\":"<<x.seen<<",\"native\":["<<s.v.c<<','<<s.v.g<<','<<s.v.r<<','<<I.score(s.v)<<"],\"first_change0\":"<<s.lateFirst<<",\"changed\":"<<s.changed<<",\"largest_displacement\":"<<s.maxd<<",\"new_arcs\":"<<(I.n-1-s.oldarcs)<<",\"hash\":\""<<sig(s.cal)<<"\"";if(trace){cerr<<",\"order0\":";ar(cerr,s.cal);}cerr<<'}';}cerr<<"]}\n";}for(int x:out)cout<<x+1<<' ';cout<<'\n';return 0;}
}
int main(int argc,char**argv){try{return cells::mainpolicy(argc,argv);}catch(const exception&e){cerr<<e.what()<<'\n';return 2;}}
