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
namespace macrocell{
using namespace cells;
struct Dlt{ll c=0;int g=0,r=0;};Dlt operator+(Dlt a,Dlt b){return {a.c+b.c,a.g+b.g,a.r+b.r};}Val plus(Val v,Dlt d){return {v.c+d.c,v.g+d.g,v.r+d.r};}
struct Ledger{const Model&m;vector<ll>pen,initialDue;ll start=0;int imp=0;Ledger(const Model&z):m(z),pen(m.n*m.n),initialDue(m.n){int n=m.n;auto&I=m.I;auto reach=m.geom.arrow;for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(m.geom.d[i]<m.geom.e[j])reach[i].set(j);for(int t=n-1;t>=0;t--){int x=m.anchor[t];for(int u=t+1;u<n;u++){int y=m.anchor[u];if(reach[x].test(y))reach[x]|=reach[y];}}
 for(int x=0;x<n;x++)start+=(ll)I.L*I.p[x]+(ll)I.o[x]*I.q[x];for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){int x=m.anchor[a],y=m.anchor[b];ll xy=(ll)I.o[x]*I.p[y],yx=(ll)I.o[y]*I.p[x];if(reach[x].test(y)){start+=xy;imp++;}else{ll v=min(xy,yx);start+=v;pen[x*n+y]=xy-v;pen[y*n+x]=yx-v;initialDue[x]+=xy-v;initialDue[y]+=yx-v;}}if(start>m.I.measure(m.anchor).c)throw runtime_error("native pair floor above known explicit order");}
};
struct Word{array<int,5>v{-1,-1,-1,-1,-1};int r=0,inv=0,earned=0,hardMiss=0,deadline=0,future=0,A=0,B=0,C=0;ll costDebt=0;Dlt d;};
inline bool same(const Word&a,const Word&b){return a.r==b.r&&a.v==b.v;}
struct Counts{ll epoch=0,generated=0,terminal=0,tailGeom=0,tailPaid=0,lowerCut=0,possible=0,verified=0,correlated=0;};
struct Record{Val v;vector<int>cal;int t=-1,diff=0,actual=0;};
struct State{const Ledger&L;const Model&m;const Ins&I;int n;const int maxh;Prefix p;vector<int>res,prior,pos;vector<ll>due,so,sp;ll floor;vector<Prefix::Tau>tau;vector<array<int,6>>bad;Val base;Counts q;array<Record,3>best;int proof=0;
 State(const Ledger&l,int h,bool audit):L(l),m(l.m),I(m.I),n(m.n),maxh(h),p(m.geom),res(m.anchor),pos(n),due(l.initialDue),so(n+1),sp(n+1),floor(l.start),tau(h+1),bad(n+1),base(I.measure(m.anchor)),proof(audit){for(auto&b:best)b={base,m.anchor,-1,0,0};}
 void row(){p.analyze();int t=p.t,N=res.size();for(int i=0;i<N;i++){int u=res[i];pos[u]=i;so[i+1]=so[i]+I.o[u];sp[i+1]=sp[i]+I.p[u];for(int d=0;d<=maxh;d++)bad[i+1][d]=bad[i][d]+(t+i+d<I.l[u]||t+i+d>I.r[u]);}for(int h=1;h<=min(maxh,N);h++)tau[h]=p.criticals(h);q.epoch++;}
 bool has(const Word&w,int y)const{for(int j=0;j<w.r;j++)if(w.v[j]==y)return true;return false;}
 bool available(const Word&w,int y)const{if(p.done[y]||has(w,y)||m.geom.e[y]>p.t+w.r||m.geom.d[y]<p.t+w.r||m.geom.d[y]>w.deadline||p.in[y]>w.r)return false;if(!p.in[y])return true;int z=0;for(int j=0;j<w.r;j++)z+=m.geom.arrow[w.v[j]].test(y);return z==p.in[y];}
 int where(const Word&w,int rank,int d)const{for(;0<=rank&&rank<(int)res.size();rank+=d)if(!has(w,res[rank]))return rank;return -1;}
 int keyArc(const vector<int>&arr,int u,int v)const{return u<0||v<0?0:arr[u*n+v];}
 int invoice(const vector<int>&a,int prev,int first,int left,int x,int right)const{return keyArc(a,left,right)-keyArc(a,left,x)-keyArc(a,x,right)+keyArc(a,prev,x)+keyArc(a,x,first)-keyArc(a,prev,first);}
 int sloped(Dlt d)const{return m.unit(d.g,m.X)-m.unit(d.r,500000)-m.unit(d.c,I.B);}
 int tailErrors(const Word&w)const{array<int,5>sorted;for(int j=0;j<w.r;j++)sorted[j]=pos[w.v[j]];sort(sorted.begin(),sorted.begin()+w.r);int prev=0,shift=w.r,lost=0;for(int j=0;j<w.r;j++){int s=sorted[j];lost+=bad[s][shift]-bad[prev][shift];prev=s+1;shift--;}return lost+bad[res.size()][0]-bad[prev][0];}
 int nextTight(const Word&w)const{auto&ta=tau[w.r];int next=n;for(int j=0;j<=w.r;j++)if(ta.next[j]<n){int f=0;for(int k=0;k<w.r;k++)f+=m.geom.d[w.v[k]]>ta.next[j];if(f==j)next=min(next,ta.next[j]);}return next;}
 vector<int>material(const Word&w)const{vector<int>o=prior;o.insert(o.end(),w.v.begin(),w.v.begin()+w.r);for(int x:res)if(!has(w,x))o.push_back(x);return o;}
 void record(const Word&w,int key){if(w.hardMiss)return;Val s=plus(base,w.d);if(s.c>I.B)return;if(!I.better(s,best[key].v))return;auto v=material(w);auto z=I.measure(v);if(!I.geom(v)||z.c!=s.c||z.g!=s.g||z.r!=s.r)throw runtime_error("physical macro source off-ramp explicitly failed");int diff=0;for(int i=0;i<(int)prior.size();i++)diff+=prior[i]!=m.anchor[i];best[key]={s,move(v),p.t,diff,w.r};}
 Word append(const Word&w,int x){int j=pos[x],t=w.r,first=where(w,0,1),left=where(w,j-1,-1),right=where(w,j+1,1),prev=t?w.v[t-1]:p.last;Word z=w;z.v[t]=x;z.r=t+1;ll bO=so[j],bP=sp[j],borrow=due[x];int rank=j;for(int k=0;k<t;k++){int y=w.v[k];borrow-=L.pen[x*n+y];if(pos[y]<j)bO-=I.o[y],bP-=I.p[y],rank--;}z.inv+=rank;z.costDebt+=borrow;z.earned+=m.arc(prev,x);
 if(j!=first){Dlt a;a.c=(ll)I.o[x]*bP-(ll)I.p[x]*bO;int f=res[first],l=left<0?-1:res[left],r=right<0?-1:res[right];a.g=invoice(I.S,prev,f,l,x,r);a.r=invoice(I.R,prev,f,l,x,r);z.d=z.d+a;}z.deadline=nextTight(z);z.hardMiss=tailErrors(z);z.A=-230*z.inv;q.generated++;q.tailGeom+=!z.hardMiss;q.tailPaid+=!z.hardMiss&&base.c+z.d.c<=I.B;q.lowerCut+=floor+z.costDebt>I.B;
 if(proof){vector<int>w0(z.v.begin(),z.v.begin()+z.r);int expected=-1;if(!p.word(w0,tau[z.r],expected)||expected!=z.deadline)throw runtime_error("prefix macro admission violated threshold theorem");auto v=material(z);Val v0=I.measure(v),check=plus(base,z.d);if(v0.c!=check.c||v0.g!=check.g||v0.r!=check.r||I.geom(v)!=!z.hardMiss||floor+z.costDebt>v0.c)throw runtime_error("macro invoices or original physical viability differ");q.verified++;}return z;}
 int future(Word&w)const{if(w.r==(int)res.size())return 0;int x=w.v[w.r-1],s=INT_MIN;for(int y:m.fwd[x])if(available(w,y))return m.arc(x,y);for(int y:res)if(available(w,y))s=max(s,m.arc(x,y));if(s==INT_MIN)throw runtime_error("admitted macro prefix has no genuinely possible next name");return s;}
 void take(const Word&w){record(w,0);for(int j=0;j<w.r;j++){int x=w.v[j];p.analyze();p.take(x);floor+=due[x];prior.push_back(x);auto z=find(res.begin(),res.end(),x);if(z==res.end())throw runtime_error("spent macro missing from residual root");res.erase(z);for(int y:res)due[y]-=L.pen[y*n+x];}base=plus(base,w.d);if(res.empty()&&floor!=base.c)throw runtime_error("terminal square-order floor must equal exact true original bill");}
};
}
namespace macrocell{
struct Short{array<int,7>id{},mark{};int n=0,worst=0;void add(int x,int m,int cap){if(n<cap){id[n]=x;mark[n++]=m;}else{if(m<mark[worst]||(m==mark[worst]&&x>=id[worst]))return;id[worst]=x;mark[worst]=m;}worst=0;for(int j=1;j<n;j++)if(mark[j]<mark[worst]||(mark[j]==mark[worst]&&id[j]>id[worst]))worst=j;}};
vector<int>shortlist(State&s,const Word&w,int broad){array<Short,5>set;int prev=w.r?w.v[w.r-1]:s.p.last;vector<int>v;for(int x:s.res){if(!s.available(w,x))continue;s.q.possible++;if(broad==2){v.push_back(x);continue;}int j=s.pos[x],next=j+1<(int)s.res.size()?s.res[j+1]:-1,old=j?s.res[j-1]:s.p.last;int now=s.m.arc(prev,x),carry=s.m.arc(x,next)-s.m.arc(old,x);ll bO=s.so[j],bP=s.sp[j];for(int k=0;k<w.r;k++)if(s.pos[w.v[k]]<j){bO-=s.I.o[w.v[k]];bP-=s.I.p[w.v[k]];}int fee=-s.m.unit((ll)s.I.o[x]*bP-(ll)s.I.p[x]*bO,s.I.B);
 set[0].add(x,-j,broad?4:2);set[1].add(x,now,broad?6:3);set[2].add(x,now+carry+fee,broad?5:3);set[3].add(x,fee-8*j,broad?2:1);set[4].add(x,now+s.m.globalOpen[x]/2+fee/4,broad?3:1);}
 if(broad!=2)for(auto&b:set)for(int j=0;j<b.n;j++)v.push_back(b.id[j]);sort(v.begin(),v.end());v.erase(unique(v.begin(),v.end()),v.end());return v;}
struct Kit{int h=3,beam=12,broad=0,feeGate=1,allPaths=0,exitOffers=1,forecast=1,capLeak=0;};
void charges(State&s,Word&w,bool terminal,const Kit&k,int firstEarn){int last=w.v[w.r-1];w.future=terminal&&k.forecast?s.future(w):s.m.globalOpen[last];int move=s.sloped(w.d),deposit=s.m.unit(w.costDebt,s.I.B),pi=s.m.unit(w.d.c,s.I.B);int miss=min(8,w.hardMiss);w.B=move+(w.earned-firstEarn)/4+w.future/3-140*miss-deposit/18-9*w.inv;w.C=w.earned+w.future*5/8-pi/3-deposit/9-16*w.inv-36*miss;}
vector<Word>menu(State&s,const Kit&k){
 s.row();int h=min<int>(k.h,s.res.size());Word a;a.deadline=s.p.zero;vector<Word>sky{a};int ref=0;for(int r=1;r<=h;r++){int p=r>1?s.res[r-2]:s.p.last;ref+=s.m.arc(p,s.res[r-1]);vector<Word>g;bool some=false;for(auto&w:sky){auto sy=shortlist(s,w,k.allPaths?2:k.broad);for(int x:sy){auto b=s.append(w,x);bool possible=s.floor+b.costDebt<=s.I.B;some|=possible;if(k.exitOffers){s.record(b,2);if(r==h)s.record(b,1);}charges(s,b,r==h,k,ref);g.push_back(b);}}
 if(g.empty())throw runtime_error("empty conditional word menu");if(some&&k.feeGate)g.erase(remove_if(g.begin(),g.end(),[&](auto&w){return s.floor+w.costDebt>s.I.B;}),g.end());if(r==h){s.q.terminal+=g.size();sort(g.begin(),g.end(),[](const Word&a,const Word&b){return a.v<b.v;});return g;}if(k.allPaths||int(g.size())<=k.beam){sky=move(g);continue;}vector<array<int,3>>best(5);vector<int>seen(g.size());sky.clear();auto use=[&](int x){if(!seen[x]){sky.push_back(g[x]);seen[x]=1;}};
 vector<int>ix(g.size());iota(ix.begin(),ix.end(),0);auto cmp=[&](int a,int b,int typ){auto&x=g[a];auto&y=g[b];ll X=typ==0?x.B:typ==1?x.C:typ==2?x.A:typ==3?(-x.costDebt):x.earned,yv=typ==0?y.B:typ==1?y.C:typ==2?y.A:typ==3?(-y.costDebt):y.earned;return X!=yv?X>yv:x.v<y.v;};
 for(int typ=0;typ<5;typ++){int n0=min<int>(g.size(),typ<2?max(2,k.beam/3):typ==2?2:1);partial_sort(ix.begin(),ix.begin()+n0,ix.end(),[&](int a,int b){return cmp(a,b,typ);});for(int j=0;j<n0&&(int)sky.size()<k.beam;j++)use(ix[j]);}sort(ix.begin(),ix.end(),[&](int a,int b){return cmp(a,b,0);});set<int>first;for(auto&w:sky)first.insert(w.v[0]);for(int i:ix)if((int)sky.size()<k.beam&&!first.count(g[i].v[0]))first.insert(g[i].v[0]),use(i);for(int i:ix)if((int)sky.size()<k.beam)use(i);
 }throw runtime_error("empty physical macro loop");
}
struct Flight{Schedule s;array<Record,3>off;Counts attempts;int forkEpoch=0;};
Flight flight(const Ledger&l,At a,int rho,const Kit&k,int audit){const auto&m=l.m;State w(l,k.h,audit);Flight f;auto&z=f.s;vector<int>chosen;while(!w.res.empty()){auto v=menu(w,k);int select=-1,a0=0,b0=0,sl=0;Z high=0;for(int j=0;j<(int)v.size();j++){auto&x=v[j];int A=4*x.A,B=(4-rho)*(x.B-x.A)+rho*(x.C-x.A);Z pv=(Z)A*a.x.q+(Z)B*a.x.p;int d=a.dir*B;if(select<0||pv>high||(pv==high&&(d>sl||(d==sl&&x.v<v[select].v))))select=j,high=pv,a0=A,b0=B,sl=d;}auto&p=v[select];for(int j=0;j<(int)v.size();j++)if(j!=select){auto&x=v[j];int A=4*x.A,B=(4-rho)*(x.B-x.A)+rho*(x.C-x.A);z.region.clip(a0-A,b0-B,p.v<x.v,w.p.t);}for(int j=0;j<p.r;j++)chosen.push_back(p.v[j]);w.take(p);}if(!m.I.geom(chosen)||!z.region.contains(a))throw runtime_error("contextual word policy full cell/geometry invalid");z.cal=chosen;z.v=m.I.measure(chosen);if(z.v.c!=w.base.c||z.v.g!=w.base.g||z.v.r!=w.base.r)throw runtime_error("all changed word invoices do not telescope");for(int j=0;j<m.n;j++){z.changed+=chosen[j]!=m.anchor[j];z.maxd=max(z.maxd,abs(j-m.rank[chosen[j]]));if(chosen[j]!=m.anchor[j]&&z.lateFirst<0)z.lateFirst=j;if(j&&m.rank[chosen[j]]==m.rank[chosen[j-1]]+1)z.oldarcs++;}f.off=move(w.best);f.attempts=w.q;return f;}
struct Tour{const Ledger&l;const Kit&k;int rho;vector<At>at;vector<Flight>result;int calls=0;bool all=false;Val best;vector<int>out;int bestOrigin=-1;Tour(const Ledger&o,const Kit&ke,int r):l(o),k(ke),rho(r),best(l.m.I.measure(l.m.anchor)),out(l.m.anchor){}
 int known(At s)const{for(int j=0;j<(int)result.size();j++)if(result[j].s.region.contains(s))return j;return -1;}
 int step(At s,int audit){auto f=flight(l,s,rho,k,audit);calls++;int old=known(s);if(old>=0){if(result[old].s.cal!=f.s.cal)throw runtime_error("word policy cell changed at same covered parameter");for(int j=0;j<3;j++)if(result[old].off[j].cal!=f.off[j].cal)throw runtime_error("off-ramp changed inside identical named calendar");return old;}for(auto&r:result)if(max(r.s.region.lo,f.s.region.lo)<min(r.s.region.hi,f.s.region.hi))throw runtime_error("two different word policy full outcomes overlap");int id=result.size();result.push_back(move(f));at.push_back(s);auto&v=result.back();if(l.m.I.better(v.s.v,best))best=v.s.v,out=v.s.cal,bestOrigin=4*id+3;for(int j=0;j<3;j++)if(l.m.I.better(v.off[j].v,best))best=v.off[j].v,out=v.off[j].cal,bestOrigin=4*id+j;return id;}
 void sample(int count,int arm,int audit){if(!arm){for(int j=0;j<count;j++)step({Q(j,max(1,count-1)),0},audit);return;}if(arm==2){step({0,0},audit);Q f=0;while(f<Q{1}){int i=known({f,1});if(i<0)i=step({f,1},audit);Q n=result[i].s.region.hi;if(!(f<n)||calls>count)throw runtime_error("bounded complete macro-policy ray");if(known({n,0})<0)step({n,0},audit);f=n;}all=true;return;}
 for(Q x:{Q{0},Q{1},Q{1,2},Q{3,4},Q{1,4}})if(calls<count&&known({x,0})<0)step({x,0},audit);while(calls<count){vector<pair<double,At>>opts;vector<pair<Q,Q>>cover;for(auto&r:result){auto&i=r.s.region;double s=l.m.I.score(r.off[2].v)+.25*l.m.I.score(r.s.v);for(At c:vector<At>{{i.lo,-1},{i.lo,0},{i.hi,0},{i.hi,1}})if(!(c.x==Q{0}&&c.dir<0)&&!(c.x==Q{1}&&c.dir>0)&&known(c)<0)opts.push_back({s,c});cover.emplace_back(i.lo,i.hi);}sort(cover.begin(),cover.end());Q at=0;double width=-1;At biggest;for(auto[lo,hi]:cover){if(at<lo&&lo.f()-at.f()>width)width=lo.f()-at.f(),biggest={mediant(at,lo),0};at=max(at,hi);}if(at<Q{1}&&1-at.f()>width)width=1-at.f(),biggest={mediant(at,Q{1}),0};if(opts.empty()&&width<0){all=true;break;}if(width>=0&&(calls%3==2||opts.empty()))step(biggest,audit);else{sort(opts.begin(),opts.end(),[](auto&a,auto&b){return a.first!=b.first?a.first>b.first:a.second<b.second;});step(opts[0].second,audit);}}}
};
}
namespace macrocell{
void arr(ostream&o,const vector<int>&x){o<<'[';for(int i=0;i<(int)x.size();i++){if(i)o<<',';o<<x[i];}o<<']';}
int macro(int argc,char**argv){ios::sync_with_stdio(false);cin.tie(nullptr);string root;int ray=2,cap=8,arm=1,audit=0,trace=0;Kit k;for(int i=1;i<argc;i++){string s=argv[i];if(s=="--root")root=argv[++i];else if(s=="--ray")ray=stoi(argv[++i]);else if(s=="--calls")cap=stoi(argv[++i]);else if(s=="--arm")arm=stoi(argv[++i]);else if(s=="--h")k.h=stoi(argv[++i]);else if(s=="--beam")k.beam=stoi(argv[++i]);else if(s=="--broad")k.broad=stoi(argv[++i]);else if(s=="--floor")k.feeGate=stoi(argv[++i]);else if(s=="--offers")k.exitOffers=stoi(argv[++i]);else if(s=="--follow")k.forecast=stoi(argv[++i]);else if(s=="--allpaths")k.allPaths=1;else if(s=="--audit")audit=1;else if(s=="--trace")trace=1;else throw runtime_error("macro policy arguments");}if(k.h<1||k.h>5||k.beam<3||k.beam>45||ray<0||ray>4||arm<0||arm>2||cap<1||cap>1700||k.broad<0||k.broad>1)throw runtime_error("ordinary native macro menu limits");Ins I(cin);if((k.allPaths||audit)&&(I.n>10||k.h>4))throw runtime_error("only tiny original allpaths/audit allowed");vector<int>w;int repaired=0;if(root.empty()){for(double x:{.07,.32,1.,2.4,9.,1e6}){auto a=I.seed(x);if(w.empty()||I.better(I.measure(a),I.measure(w)))w=move(a);}if(I.measure(w).c>I.B)w=wordswitch::feerepair(I,w,96,repaired);}else w=readord(root,I.n);Model m(I,w);Ledger l(m);Tour t(l,k,ray);t.sample(cap,arm,audit);if(t.result.empty()||!I.geom(t.out)||I.measure(t.out).c!=t.best.c)throw runtime_error("native macro contest entry failed");auto b=I.measure(w);if(b.c<=I.B&&t.result[0].s.cal!=m.anchor)throw runtime_error("zero-price hard-legal original root spine missing");if(argc>1){cerr<<setprecision(17)<<"{\"base\":"<<I.score(b)<<",\"base_C\":"<<b.c<<",\"Q\":"<<I.Q<<",\"G\":"<<b.g<<",\"n\":"<<I.n<<",\"B\":"<<I.B<<",\"initial_floor\":"<<l.start<<",\"ordered_pairs_geometrically_forced\":"<<l.imp<<",\"repairs\":"<<repaired<<",\"calls\":"<<t.calls<<",\"cells\":"<<t.result.size()<<",\"all\":"<<(t.all?"true":"false")<<",\"final\":"<<I.score(t.best)<<",\"C\":"<<t.best.c<<",\"bestTraceOrigin\":"<<t.bestOrigin<<",\"records\":[";for(int j=0;j<(int)t.result.size();j++){auto&f=t.result[j];auto&z=f.s;auto&r=z.region;auto&c=f.attempts;if(j)cerr<<',';cerr<<"{\"query\":";fq(cerr,t.at[j].x);cerr<<",\"side\":"<<t.at[j].dir<<",\"lo\":";fq(cerr,r.lo);cerr<<",\"hi\":";fq(cerr,r.hi);cerr<<",\"closed\":["<<r.incL<<','<<r.incH<<"],\"epoch\":"<<c.epoch<<",\"generated\":"<<c.generated<<",\"terminal\":"<<c.terminal<<",\"branch_names_passed\":"<<c.possible<<",\"tail_geom\":"<<c.tailGeom<<",\"tail_paid\":"<<c.tailPaid<<",\"lower_floor_impossible\":"<<c.lowerCut<<",\"literal_audits\":"<<c.verified<<",\"land\":["<<z.v.c<<','<<z.v.g<<','<<z.v.r<<','<<I.score(z.v)<<"],\"physical\":["<<z.changed<<','<<z.maxd<<','<<(I.n-1-z.oldarcs)<<"],\"exits\":[";for(int a=0;a<3;a++){auto&r=f.off[a];if(a)cerr<<',';cerr<<"{\"C\":"<<r.v.c<<",\"G\":"<<r.v.g<<",\"R\":"<<r.v.r<<",\"score\":"<<I.score(r.v)<<",\"prefix\":"<<r.t<<",\"prefix_diff\":"<<r.diff<<",\"trial_length\":"<<r.actual;if(trace){cerr<<",\"order0\":";arr(cerr,r.cal);}cerr<<'}';}cerr<<']';if(trace){cerr<<",\"endpoint0\":";arr(cerr,z.cal);}cerr<<'}';}cerr<<"]}\n";}for(int x:t.out)cout<<x+1<<' ';cout<<'\n';return 0;}
}
int main(int argc,char**argv){try{return macrocell::macro(argc,argv);}catch(const exception&e){cerr<<e.what()<<'\n';return 2;}}
