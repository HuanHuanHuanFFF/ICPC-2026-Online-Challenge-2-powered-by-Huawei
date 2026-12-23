// Different topological admission order of neutral items, same physical source order on both sides. Finite named-word received.
#include "NearestWord.hpp"
#include <queue>
#include <fstream>
#include <functional>
#include <cassert>
#include <map>
#include <set>
#include <iomanip>
using namespace std;using namespace cfgeometry;
using U64=unsigned long long;
U64 mix64(U64 x){x+=0x9e3779b97f4a7c15ull;x=(x^(x>>30))*0xbf58476d1ce4e5b9ull;x=(x^(x>>27))*0x94d049bb133111ebull;return x^(x>>31);}
struct Fen{
 int n=0,v[N+2]{};ll o[N+2]{},p[N+2]{};
 void add(int i,int count,ll O=0,ll P=0){for(++i;i<=n;i+=i&-i){v[i]+=count;o[i]+=O;p[i]+=P;}}
 int kth(int k)const{assert(k>=1);int at=0;for(int d=512;d;d/=2){int nx=at+d;if(nx<=n&&v[nx]<k){at=nx;k-=v[nx];}}assert(at<n);return at;}
 tuple<int,ll,ll> sum(int x)const{int c=0;ll a=0,b=0;for(;x>0;x-=x&-x){c+=v[x];a+=o[x];b+=p[x];}return {c,a,b};}
};
struct Stat{int geometric=0,hard=0,comps=0,gt=-1,bt=-1;ll minc=-1;T best;double s=-1;U64 dig=1;vector<int>word;};
struct Gen{
 const Frame&f;const Data&d;NearestWord&v;int n,k,qid;vector<int>w;array<int,N>nr{},idx{},ranks{},precN{},Pbefore{};vector<vector<int>>ns;U64 seed=0x843931c;vector<T>canon;vector<bool>cal;int full;
 Gen(const Frame&F,NearestWord&V,vector<int> W,int ID,int Full):f(F),d(f.d),v(V),n(d.n),k((int)W.size()),qid(ID),w(W),ns(n),full(Full){for(int p:w)seed=mix64(seed^U64(f.x[p]+1));}
 void setup(){int j=0;for(int i=0;i<n;i++){Pbefore[i]=j;if(!v.role[i])nr[i]=j++;else nr[i]=-1;}assert(j==v.m);
  for(int i=0;i<n;i++)if(!v.role[i])for(int u:d.pre[f.x[i]])if(!v.role[f.pos[u]]){precN[i]++;ns[f.pos[u]].push_back(i);}
  cal.assign(v.m+1,false);canon.resize(v.m+1);v.scan([&](int j,T s){cal[j]=true;canon[j]=s;});
 }
 vector<int> ordering(int mode){
  if(!mode)return vector<int>(v.neut.begin(),v.neut.begin()+v.m);
  vector<int>deg(precN.begin(),precN.begin()+n),U;vector<U64>hash(n);for(int a=0;a<n;a++)hash[a]=mix64(seed^U64(f.x[a]+44781));
  auto prior=[&](int a,int b){
   if(mode==5)return (nr[a]^1)>(nr[b]^1);
   if(mode==3||mode==4){int aa=nr[a]/8,bb=nr[b]/8;if(aa!=bb)return aa>bb;}
   const auto&A=d.v[f.x[a]],&B=d.v[f.x[b]];
   if(mode==1){if(A.r!=B.r)return A.r>B.r;if(A.l!=B.l)return A.l>B.l;}
   else if(mode==4){if(hash[a]!=hash[b])return hash[a]>hash[b];}
   else{ll z=A.o*B.p-B.o*A.p;if(z)return z>0;}
   return a>b;
  };priority_queue<int,vector<int>,decltype(prior)> Q(prior);for(int i=0;i<n;i++)if(!v.role[i]&&!deg[i])Q.push(i);
  while(!Q.empty()){int u=Q.top();Q.pop();U.push_back(u);for(int a:ns[u])if(!--deg[a])Q.push(a);}
  assert((int)U.size()==v.m);return U;
 }
 vector<char> masks(const vector<int>&U){
  int m=v.m,A=0,D=0,Ns=0;for(int j=0;j<m;j++)ranks[U[j]]=j+1;vector<int>diff(m+2),latebase(n);
  auto allow=[&](const Fen& h,int ct,int lo,int hi,int base,int xmin,int xmax){
   if(xmin>xmax)return;int a=lo-base,b=hi-base;if(a>ct||b<0)return;
   int a0=a<=0?0:h.kth(a)+1,b0=b>=ct?m:h.kth(b+1);
   int x=max(a0,xmin),y=min(b0,xmax);if(x<=y){diff[x]++;diff[y+1]--;}
  };
  Fen early;early.n=m;for(int i=0;i<n;i++){int type=v.role[i];const auto&j=d.v[f.x[i]];latebase[i]=v.nl+k+D+Ns;
   if(type==1||type==0)allow(early,Ns,j.l,j.r,A,type==1?0:ranks[i],m);
   if(type==1)A++;else if(type==2)D++;else if(type==0){early.add(ranks[i]-1,1);Ns++;}}
  Fen late;late.n=m;int after=0;for(int i=n-1;i>=0;i--){int type=v.role[i];const auto&j=d.v[f.x[i]];
   if(type==2||type==0)allow(late,after,j.l,j.r,latebase[i],0,type==2?m:ranks[i]-1);
   if(!type){late.add(ranks[i]-1,1);after++;}}
  int lo=0,hi=m;for(int j=0;j<k;j++){auto &a=d.v[f.x[w[j]]];lo=max(lo,a.l-v.nl-j);hi=min(hi,a.r-v.nl-j);}
  vector<char>good(m+1);int active=0;for(int j=0;j<=m;j++){active+=diff[j];good[j]=(active==n-k&&lo<=j&&j<=hi);}return good;
 }
 vector<int> physical(const vector<int>&U,int j){
  array<bool,N>S{};for(int i=0;i<j;i++)S[U[i]]=true;vector<int>x;x.reserve(n);for(int i=0;i<n;i++)if(v.role[i]==1||S[i])x.push_back(f.x[i]);for(int i:w)x.push_back(f.x[i]);for(int i=0;i<n;i++)if(v.role[i]==2||(!v.role[i]&&!S[i]))x.push_back(f.x[i]);assert(int(x.size())==n);return x;
 }
 Stat run(const vector<int>&U,bool c0,bool emit){
  auto good=masks(U);Stat res;for(int j=0;j<=v.m;j++)if(good[j]){res.geometric++;if(!j||!good[j-1])res.comps++;}
  if(c0)for(int j=0;j<=v.m;j++)assert((bool)good[j]==cal[j]);
  if(!res.geometric&&!full)return res;
  int first=w.front(),last=w.back();Fen early;early.n=n;set<int>E,L;vector<ll>allO(n+1),allP(n+1);ll wholeO=0,wholeP=0;
  for(int i=0;i<n;i++){int role=v.role[i];auto &s=d.v[f.x[i]];allO[i+1]=allO[i];allP[i+1]=allP[i];if(role==3)continue;
   allO[i+1]+=s.o;allP[i+1]+=s.p;if(role==1){E.insert(i);early.add(i,1,s.o,s.p);wholeO+=s.o;wholeP+=s.p;}else L.insert(i);}
  auto el=[&](int a,int b){return a<0||b<0?GR{}:d.gr[f.x[a]][f.x[b]];};
  T z=d.physical(physical(U,0));int end=v.m;if(!full)while(end>=0&&!good[end])--end;
  for(int j=0;j<=end;j++){
   if(full){auto qq=physical(U,j);auto a=d.physical(qq);assert(a.c==z.c&&a.g==z.g&&a.r==z.r&&d.structural(qq)==bool(good[j]));}
   if(c0&&good[j])assert(z.c==canon[j].c&&z.g==canon[j].g&&z.r==canon[j].r);
   if(good[j]){
    res.dig=mix64(res.dig^U64(j));if(res.minc<0||z.c<res.minc){res.minc=z.c;res.gt=j;}
    if(z.c<=d.B){res.hard++;double sc=d.score(z);if(sc>res.s){res.bt=j;res.s=sc;res.best=z;}}}
   if(j==end)break;int u=U[j];auto a=E.lower_bound(u),b=L.find(u);assert(b!=L.end());
   int left=a==E.begin()?-1:*prev(a),right=a==E.end()?first:*a,was=b==L.begin()?last:*prev(b),nxt=next(b)==L.end()?-1:*next(b);auto [cnt,belowO,belowP]=early.sum(u);auto &o=d.v[f.x[u]];
   ll co=wholeO-belowO+v.oWord+allO[u]-belowO,cp=wholeP-belowP+v.pWord+allP[u]-belowP;
   z.c+=o.o*cp-o.p*co;z.edge(el(was,nxt)-el(was,u)-el(u,nxt)+el(left,u)+el(u,right)-el(left,right));
   early.add(u,1,o.o,o.p);wholeO+=o.o;wholeP+=o.p;L.erase(b);E.insert(u);
  }
  if(res.bt>=0){auto q=physical(U,res.bt);auto z0=d.physical(q);assert(d.structural(q)&&z0.c==res.best.c&&z0.g==res.best.g&&z0.r==res.best.r&&z0.c<=d.B);if(emit)res.word=q;}
  return res;
 }
};
int main(int argc,char**argv){
 if(argc!=2)return 2;ios::sync_with_stdio(false);cin.tie(nullptr);Data d;d.read(cin);ifstream ff(argv[1]);int K,check,emit;ff>>K>>check>>emit;vector<int>P(d.n);for(int&u:P)ff>>u;assert(d.structural(P)&&d.physical(P).c<=d.B);Frame f(d,P);NearestWord v(f);
 for(int id=0;id<K;id++){int k;ff>>k;vector<int>w(k);for(int&u:w){ff>>u;u=f.pos[u];}if(!v.prepare(w)){cout<<"N "<<id<<"\n";continue;}
  Gen g(f,v,w,id,check);g.setup();map<vector<int>,Stat>memo;
  for(int mode=0;mode<=(check==2?5:4);mode++){auto U=g.ordering(mode);auto it=memo.find(U);if(it==memo.end())it=memo.emplace(U,g.run(U,mode==0,emit)).first;auto&s=it->second;
   cout<<"S "<<id<<" "<<mode<<" "<<v.nl<<" "<<v.m<<" "<<s.geometric<<" "<<s.hard<<" "<<s.comps<<" "<<s.minc<<" "<<s.bt<<" "<<s.best.c<<" "<<s.best.g<<" "<<s.best.r<<" "<<s.dig<<"\n";
   if(emit&&s.bt>=0){cout<<"P "<<id<<" "<<mode;for(int u:s.word)cout<<" "<<u;cout<<"\n";}
   if(check>1){auto z=g.masks(U);cout<<"G "<<id<<" "<<mode<<" ";for(char h:z)cout<<(int)h;cout<<"\n";}
  }}
}
