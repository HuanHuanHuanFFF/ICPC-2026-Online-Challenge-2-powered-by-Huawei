// Finite two-endpoint chart. Reads the original instance, then source. All indices here are zero-based.
#include <bits/stdc++.h>

using namespace std; using I=__int128; using ll=long long;struct ct{
 static constexpr unsigned BASE=1000000000u; unsigned a[30]{}; int n=0;
 ct(unsigned x=0){if(x)a[0]=x,n=1;}
 ct&operator+=(ct const&b){unsigned carry=0;int lim=max(n,b.n);for(int i=0;i<lim;i++){uint64_t d=uint64_t(a[i])+b.a[i]+carry;carry=d>=BASE;a[i]=unsigned(d-(carry?BASE:0));}n=lim;if(carry){assert(n<30);a[n++]=carry;}return *this;}
 friend ct operator*(ct const&x,ct const&y){ct z;if(!x.n||!y.n)return z;assert(x.n+y.n<=30);for(int i=0;i<x.n;i++){uint64_t c=0;for(int j=0;j<y.n;j++){uint64_t v=z.a[i+j]+uint64_t(x.a[i])*y.a[j]+c;z.a[i+j]=unsigned(v%BASE);c=v/BASE;}int j=i+y.n;while(c){assert(j<30);uint64_t v=z.a[j]+c;z.a[j++]=unsigned(v%BASE);c=v/BASE;}}z.n=x.n+y.n;while(z.n&&z.a[z.n-1]==0)--z.n;return z;}
 friend ostream&operator<<(ostream&o,ct const&x){if(!x.n)return o<<0;o<<x.a[x.n-1];for(int j=x.n-2;j>=0;j--)o<<setfill('0')<<setw(9)<<x.a[j];return o;}
};using W=vector<int>;
const I NEG=-(I(1)<<120);
string fmt(I v){if(v<0)return "-"+fmt(-v);if(v<10)return string(1,'0'+int(v));return fmt(v/10)+char('0'+v%10);}
I parseI(string const&s){I v=0;for(char c:s)if(c!='-'){assert(c>='0'&&c<='9');v=10*v+(c-'0');}return s.front()=='-'?-v:v;}
int parseMilli(string s){int v=0,k=0;bool dot=false;for(char c:s)if(c=='.')dot=true;else{v=10*v+c-'0';if(dot)++k;}while(k++<3)v*=10;return v;}
struct T{ll c=0;int g=0,r=0;};
struct Price{I c,g,r;I operator()(T t)const{return c*t.c+g*t.g+r*t.r;}};
struct Instance{
 int n;ll L,B;ll Q=0;W O,P,S,R,lo,hi;ll fixed=0;vector<pair<int,int>> dag;
 void read(){cin>>n>>L>>B;assert(n>=2&&n<=500);O.resize(n);P.resize(n);lo.resize(n);hi.resize(n);string s;
  for(int i=0;i<n;i++){ll z;cin>>s>>O[i]>>P[i]>>z;Q+=parseMilli(s);fixed+=L*P[i]+ll(O[i])*z;}
  for(W* A:{&S,&R}){A->resize(n*n);for(int &x:*A){cin>>s;x=parseMilli(s);}}
  int m;cin>>m;for(int i=0;i<m;i++){int x,y;cin>>x>>y;dag.emplace_back(x-1,y-1);}
  for(int i=0;i<n;i++){cin>>lo[i]>>hi[i];--lo[i];--hi[i];}}
 W pos(W const&w)const{assert((int)w.size()==n);W v(n,-1);for(int i=0;i<n;i++){int x=w[i];assert(x>=0&&x<n&&v[x]<0);v[x]=i;}return v;}
 pair<T,int> check(W const&w)const{
  W v=pos(w); T a{fixed,int(Q),0};int ret=1;ll so=0;
  for(int s=0;s<n;s++){int x=w[s];if(lo[x]>s||hi[x]<s)ret=0;a.c+=P[x]*so;so+=O[x];if(s){int k=w[s-1]*n+x;a.g+=S[k];a.r+=R[k];}}
  for(auto [x,y]:dag)if(v[x]>=v[y])ret=0;return {a,ret?(a.c<=B?1:2):0};}
};
struct Chart{
 const Instance&d;W U,Q,R,F,pu,pq,pr,evt;int K,l,h,a,b;vector<W> pars;vector<pair<int,int>> sw;vector<pair<int,int>> jobs;
 array<W,2> frame,framepos;
 Chart(Instance const&d):d(d){int n=d.n;
  for(W*t:{&U,&Q,&R}){t->resize(n);for(int&x:*t)cin>>x;}
  cin>>l>>h>>K;assert(0<=l&&l<h&&h<n&&K>=0&&K<=n*(n-1)/2);F=R;a=R[l];b=R[h];swap(F[l],F[h]);pu=d.pos(U);pq=d.pos(Q);pr=d.pos(R);
  assert(pu[a]<pu[b]&&pq[b]<pq[a]);for(W const*t:{&U,&Q,&R,&F})assert(d.check(*t).second==1);
  evt.assign(n*n,-1);W active=U;
  auto put=[&](int x,int y,int e){assert(pu[x]<pu[y]&&evt[x*n+y]<0);evt[x*n+y]=evt[y*n+x]=e;};
  for(int e=0;e<K;e++){int x,y,np;cin>>x>>y>>np;assert(0<=x&&x<y&&y<n);sw.emplace_back(x,y);jobs.emplace_back(active[x],active[y]);for(int t=0;t<np;t++){int p;cin>>p;assert(0<=p&&p<e);}put(active[x],active[y],e);for(int j=x+1;j<y;j++){put(active[x],active[j],e);put(active[j],active[y],e);}bool pivot=evt[a*n+b]==e;if(pivot)frame[0]=active;swap(active[x],active[y]);if(pivot)frame[1]=active;}assert(active==Q);for(int h=0;h<2;h++)framepos[h]=d.pos(frame[h]);}
 bool pins(int x,int c,int f,int y,W* build=nullptr)const{
  int t=(c==a?0:1);int pre=-1;for(int v:{x,c,f,y})if(v>=0){int p=framepos[t][v];if(p<=pre)return false;pre=p;}if(build)*build=frame[t];return true;}
};
struct Step{int j,adj;ll fee;int g[2],r[2];};
struct Endpoint{I value=NEG;int g=-1;ct count=0;};
struct Out{vector<Endpoint>v;vector<array<pair<int,int>,2>>back;};
struct Arm{
 Instance const& d;Chart const& S;W B,slots;bool mirror;int l,c;
 vector<vector<Step>> edges;vector<array<T,2>> term;vector<char> ok;
 Arm(Instance const&d,Chart const&S,W root,int st,W const&E,bool m):d(d),S(S),B(root),mirror(m){int n=d.n;l=m?n-1-st:st;if(m)reverse(B.begin(),B.end());c=B[l];const W p=d.pos(B);slots={l};for(int x:E)slots.push_back(p[x]);sort(slots.begin()+1,slots.end());assert(slots.size()==1||slots[1]>l);
  vector<ll> po(n+1),pp(n+1);W pred(n,-1),lo(n),hi(n);const W &O=m?d.P:d.O,&P=m?d.O:d.P;
  for(int i=0;i<n;i++){po[i+1]=po[i]+O[B[i]];pp[i+1]=pp[i]+P[B[i]];lo[i]=m?n-1-d.hi[i]:d.lo[i];hi[i]=m?n-1-d.lo[i]:d.hi[i];}
  int first=n;for(auto [u,v]:d.dag){if(m)swap(u,v);assert(p[u]<p[v]);pred[v]=max(pred[v],p[u]);if(c==u)first=min(first,p[v]);}
  auto ed=[&](W const&A,int u,int v){if(u<0||v<0)return 0;if(m)swap(u,v);return A[u*n+v];};
  auto nul=[&](int k){return k<0||k>=n?-1:B[k];};
  int k=slots.size();edges.resize(k);term.resize(k);ok.resize(k);
  for(int i=0;i<k;i++){int s=slots[i],old=B[s],pr=nul(s-1),ne=nul(s+1);ok[i]=lo[c]<=s&&s<=hi[c]&&s<first;
   for(int g=0;g<2;g++){auto diff=[&](W const&A){return ed(A,g?old:pr,c)-ed(A,pr,old)+ed(A,c,ne)-ed(A,old,ne);};term[i][g]={0,diff(d.S),diff(d.R)};}
   for(int j=i+1;j<k;j++){int t=slots[j],x=B[t];if(i&&(!m?(S.pu[old]>=S.pu[x]||S.pq[old]>=S.pq[x]):(S.pu[old]<=S.pu[x]||S.pq[old]<=S.pq[x])))continue;
    if(lo[x]>s||hi[x]<s||pred[x]>s||t>=first)continue;
    Step z;z.j=j;z.adj=t==s+1;z.fee=ll(O[x]-O[c])*(pp[t]-pp[s+1])+ll(P[c]-P[x])*(po[t]-po[s+1])+ll(O[x])*P[c]-ll(O[c])*P[x];
    for(int g=0;g<2;g++){auto diff=[&](W const&A){return ed(A,g?old:pr,x)-ed(A,pr,old)+(z.adj?0:ed(A,x,ne)-ed(A,old,ne));};z.g[g]=diff(d.S);z.r[g]=diff(d.R);}edges[i].push_back(z);}}
 }
 Out solve(Price w)const{
  int k=slots.size();Out o;o.v.resize(k);o.back.resize(k);
  vector<array<I,2>>v(k,{NEG,NEG});vector<array<ct,2>>cnt(k);v[0][0]=0;cnt[0][0]=1;
  for(int i=0;i<k;i++){
   for(auto const &e:edges[i])for(int g=0;g<2;g++)if(v[i][g]!=NEG){auto &dest=v[e.j][e.adj];I z=v[i][g]+w({e.fee,e.g[g],e.r[g]});cnt[e.j][e.adj]+=cnt[i][g];if(z>dest){dest=z;o.back[e.j][e.adj]={i,g};}}
   if(ok[i])for(int g=0;g<2;g++)if(v[i][g]!=NEG){I val=v[i][g]+w(term[i][g]);o.v[i].count+=cnt[i][g];if(val>=o.v[i].value)o.v[i].value=val,o.v[i].g=g;}
  }return o;}
 W chain(int i,Out const&out)const{int g=out.v[i].g;W z;while(i){z.push_back(B[slots[i]]);auto q=out.back[i][g];i=q.first;g=q.second;}reverse(z.begin(),z.end());return z;}
};
struct Join{int i,j,x,y,g,r;};
struct Layout{
 Chart const&s;Instance const&d;W B;int c,f;Arm L,R;vector<Join>joins;T base;
 Layout(Chart const&s,bool rev,W const&E):s(s),d(s.d),B(rev?s.F:s.R),c(B[s.l]),f(B[s.h]),L(d,s,B,s.l,E,false),R(d,s,B,s.h,E,true){base=d.check(B).first;int n=d.n;
  for(int i=0;i<(int)L.slots.size();i++)for(int j=0;j<(int)R.slots.size();j++){int v=L.slots[i],t=n-1-R.slots[j],x=i?B[v]:-1,y=j?B[t]:-1;
   if(i&&j&&(v>=t||s.pu[x]>=s.pu[y]||s.pq[x]>=s.pq[y]))continue;if(!s.pins(x,c,f,y))continue;int g=0,r=0;
   if(i&&j&&v+1==t){auto diff=[&](W const&A){return A[c*n+f]-A[c*n+y]-A[x*n+f]+A[x*n+y];};g=diff(d.S);r=diff(d.R);}joins.push_back({i,j,x,y,g,r});}}
};
struct Best{I value=NEG;int orient=-1;W w,donor;};
int main(){auto begin=clock();ios::sync_with_stdio(false);cin.tie(nullptr);Instance d;d.read();Chart s(d);W e;for(int i=s.l+1;i<s.h;i++){int x=s.R[i];if(s.pu[s.a]<s.pu[x]&&s.pu[x]<s.pu[s.b]&&s.pq[s.b]<s.pq[x]&&s.pq[x]<s.pq[s.a])e.push_back(x);}vector<Layout> layouts;layouts.reserve(2);layouts.emplace_back(s,false,e);layouts.emplace_back(s,true,e);
 cout<<"READY "<<e.size()<<' '<<layouts[0].joins.size()+layouts[1].joins.size()<<' '<<ll(1e6*(clock()-begin)/CLOCKS_PER_SEC)<<'\n'<<flush;
 string cc,gg,rr;while(cin>>cc>>gg>>rr){Price price{parseI(cc),parseI(gg),parseI(rr)};auto beginq=clock();array<ct,3> pop{};array<Best,3>best;
  for(int o=0;o<2;o++){auto const&z=layouts[o];auto l=z.L.solve(price),r=z.R.solve(price);I base=price(z.base);array<int,3>arg{-1,-1,-1};
   for(int k=0;k<(int)z.joins.size();k++){auto const&v=z.joins[k];auto const&a=l.v[v.i],&b=r.v[v.j];if(a.value==NEG||b.value==NEG)continue;ct pc=a.count*b.count;pop[0]+=pc;I val=base+a.value+b.value+price({0,v.g,v.r});int second=v.i&&v.j?2:1;pop[second]+=pc;for(int t:{0,second})if(val>best[t].value){best[t].value=val;arg[t]=k;}}
   for(int t=0;t<3;t++)if(arg[t]>=0){auto const&v=z.joins[arg[t]];W L=z.L.chain(v.i,l),R=z.R.chain(v.j,r),W0;assert(s.pins(v.x,z.c,z.f,v.y,&W0));vector<char> sel(d.n);for(int k:L)sel[k]=1;for(int k:R)sel[k]=1;sel[z.c]=sel[z.f]=1;
    auto emit=[&](W const&src){W wr=s.R,q;for(int x:src)if(sel[x])q.push_back(x);int h=0;for(int&x:wr)if(sel[x])x=q[h++];assert(h==(int)q.size());return wr;};
    assert(emit(s.U)==s.R&&emit(s.Q)==s.F);W w=emit(W0);auto word=d.check(w);assert(word.second&&price(word.first)==best[t].value);best[t].orient=o;best[t].w=move(w);best[t].donor=move(W0);}
  }
  cout<<"POP "<<pop[0]<<' '<<pop[1]<<' '<<pop[2]<<' '<<ll(1e6*(clock()-beginq)/CLOCKS_PER_SEC)<<'\n';
  for(int t=0;t<3;t++){Best const&b=best[t];if(b.orient<0){cout<<"NONE\n";continue;}auto v=d.check(b.w);auto u=d.check(b.donor);cout<<fmt(b.value)<<' '<<v.second<<' '<<v.first.c<<' '<<v.first.g<<' '<<v.first.r<<' '<<b.orient<<' '<<u.second;for(int x:b.w)cout<<' '<<1+x;cout<<'\n';}cout<<flush;
 }return 0;}
