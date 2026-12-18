// Exact finite source-neutral-rank collars b<=4 for a *prescribed* short logistics motif, original physical metrics.
#include "NearestWord.hpp"
#include <cassert>
#include <fstream>
#include <iomanip>
using namespace std;using namespace cfgeometry;
struct Bnd{int l=-4096,r=4096;bool ok(int a)const{return l<=a&&a<=r;}void add(int a,int b){l=max(l,a);r=min(r,b);}void kill(){r=-9999;}};
struct Path{int first=-1,last=-1;GR e{};};
struct Win{long long ng=0,nh=0;int sg=0,sh=0,phase=-1,lo=-1,mask=-1;T vv{};std::bitset<N+1>sites;double score=-1;};
struct Collar{
 const Frame&f;const Data&d;const NearestWord&nw;int n,k,m,bb,full; vector<int>nu,qu,nb,ab,db;vector<vector<int>>pp;vector<Bnd>A,D,pref,suff;vector<Path>aa,dd,ea,la,ez,lz;vector<ll>dc,pc;Path wp;ll zero;
 Collar(const Frame&F,const NearestWord&v,int b,int c):f(F),d(f.d),nw(v),n(d.n),k(v.Q.size()),m(v.m),bb(b),full(c),nu(m),nb(n,-1),ab(m),db(m),pp(m),A(m+1),D(m+1),pref(m+1),suff(m+2),aa(m+1),dd(m+1),ea(m+1),la(m+1),ez(m+2),lz(m+2),dc(m),pc(m+1){
  for(int x:v.Q){int u=f.x[x];qu.push_back(u);wp=cat(wp,one(u));}
  int a=0,c0=0,r=0;for(int i=0;i<n;i++){int u=f.x[i],h=v.role[i];const auto &z=d.v[u];if(h==1){A[r].add(z.l-a,z.r-a);aa[r]=cat(aa[r],one(u));a++;}else if(h==2){int bs=v.nl+k+c0+r;D[r].add(z.l-bs,z.r-bs);dd[r]=cat(dd[r],one(u));c0++;}else if(h==0){nu[r]=u;nb[u]=r;ab[r]=a;db[r]=c0;r++;}}
  assert(r==m);for(int r=0;r<m;r++){int u=nu[r],i=f.pos[u];for(int y:d.pre[u])if(nb[y]>=0){assert(nb[y]<r);pp[r].push_back(nb[y]);}const auto&z=d.v[u];dc[r]=z.o*(v.spL[n]-v.spL[i+1]+v.pWord+v.spR[i])-z.p*(v.soL[n]-v.soL[i+1]+v.oWord+v.soR[i]);pc[r+1]=pc[r]+dc[r];}
  // At prefix rank r<lo, S_r=r, at suffix r>=hi, S_r=j. These are exact original bounds on j.
  for(int r=0;r<m;r++){pref[r+1]=pref[r];pref[r+1].add(D[r].l+r,D[r].r+r);const auto&z=d.v[nu[r]];if(!A[r].ok(r)||ab[r]+r<z.l||ab[r]+r>z.r)pref[r+1].kill();ea[r+1]=cat(cat(ea[r],aa[r]),one(nu[r]));la[r+1]=cat(la[r],dd[r]);}
  for(int r=m;r>=0;r--){suff[r]=suff[r+1];suff[r].add(A[r].l,A[r].r);if(!D[r].ok(0))suff[r].kill();ez[r]=cat(aa[r],ez[r+1]);Path late=dd[r];if(r<m){const auto&z=d.v[nu[r]];int a0=nw.nl+k+db[r]+r;if(a0<z.l||a0>z.r)suff[r].kill();late=cat(late,one(nu[r]));}lz[r]=cat(late,lz[r+1]);}
  zero=d.physical(nw.word(0)).c;
 }
 Path one(int x)const{return {x,x,{0,0}};}
 Path cat(const Path&a,const Path&b)const{if(a.first<0)return b;if(b.first<0)return a;return{a.first,b.last,a.e+d.gr[a.last][b.first]+b.e};}
 vector<int>physical(int j,int lo,int mask)const{vector<int>p,q,all;p.reserve(n);q.reserve(n);int hi=min(m,j+bb);for(int i=0;i<n;i++){int u=f.x[i],h=nw.role[i];if(h==3)continue;int r=nb[u];bool early=h==1||h==0&&(r<lo||r<hi&&r>=lo&&(mask>>(r-lo)&1));(early?p:q).push_back(u);}assert(int(p.size())==nw.nl+j);p.insert(p.end(),qu.begin(),qu.end());p.insert(p.end(),q.begin(),q.end());return p;}
 vector<Win> scan(int id){vector<Win>V(bb+1);vector<T>canon(m+1);vector<char>geo0(m+1,false);nw.scan([&](int j,T t){canon[j]=t;geo0[j]=1;});int JL=0,JU=m;for(int j=0;j<k;j++){const auto&x=d.v[qu[j]];JL=max(JL,x.l-nw.nl-j);JU=min(JU,x.r-nw.nl-j);}
  for(int j=0;j<=m;j++){int lo=max(0,j-bb),hi=min(m,j+bb),sz=hi-lo,need=j-lo;bool staticOK=(j>=JL&&j<=JU&&pref[lo].ok(j)&&suff[hi].ok(j));if(!staticOK&&!full){assert(!geo0[j]);continue;}int PM[8]={};for(int a=0;a<sz;a++)for(int h:pp[lo+a])if(h>=lo)PM[a]|=1<<(h-lo);unsigned wg=0,wh=0;bool got0=false;
   for(int mask=0;mask<(1<<sz);mask++){if(__builtin_popcount((unsigned)mask)!=need)continue;bool ok=staticOK;int selected=lo,firstNo=hi,lastYes=lo-1;for(int a=0;a<sz;a++){int r=lo+a;bool yes=(mask>>a)&1;const auto&z=d.v[nu[r]];if(!A[r].ok(selected)||!D[r].ok(j-selected))ok=false;if(yes){int time=ab[r]+selected;if(PM[a]&~mask||time<z.l||time>z.r)ok=false;lastYes=r;selected++;}else{int time=nw.nl+k+db[r]+r+j-selected;if(time<z.l||time>z.r)ok=false;firstNo=min(firstNo,r);}}
    if(full){auto p=physical(j,lo,mask);assert(d.structural(p)==ok);}if(!ok)continue;
    int rad=max({0,lastYes+1-j,j-firstNo});assert(rad<=bb);Path ep=ea[lo],lp=la[lo];ll c=zero+pc[lo],o=0,p=0;for(int a=0;a<sz;a++){int r=lo+a,u=nu[r];const auto&z=d.v[u];ep=cat(ep,aa[r]);lp=cat(lp,dd[r]);if(mask>>a&1){ep=cat(ep,one(u));c+=dc[r]+z.o*p-z.p*o;}else{lp=cat(lp,one(u));o+=z.o;p+=z.p;}}
    Path whole=cat(cat(cat(ep,ez[hi]),wp),cat(lp,lz[hi]));T v{c,d.Q+whole.e.g,whole.e.r};if(full){auto q=physical(j,lo,mask);auto vv=d.physical(q);assert(vv.c==v.c&&vv.g==v.g&&vv.r==v.r);cout<<"C "<<id<<" "<<j<<" "<<lo<<" "<<mask<<" "<<rad<<" "<<v.c<<" "<<v.g<<" "<<v.r<<"\n";}
    if(!rad){assert(geo0[j]&&canon[j].c==v.c&&canon[j].g==v.g&&canon[j].r==v.r);got0=true;}
    bool valid=v.c<=d.B;double sc=valid?d.score(v):-1.;for(int r=rad;r<=bb;r++){auto &s=V[r];s.ng++;wg|=1u<<r;if(valid){s.nh++;wh|=1u<<r;if(sc>s.score){s.vv=v;s.score=sc;s.phase=j;s.lo=lo;s.mask=mask;}}}
   }
   assert(got0==bool(geo0[j]));for(int r=0;r<=bb;r++){V[r].sg+=wg>>r&1;V[r].sh+=wh>>r&1;if(wh>>r&1)V[r].sites.set(j);}
  }return V;
 }
};
int main(int argc,char**av){if(argc!=2)return 2;ios::sync_with_stdio(false);cin.tie(nullptr);Data d;d.read(cin);ifstream fs(av[1]);int NQ,b,full,emit;fs>>NQ>>b>>full>>emit;assert(0<=b&&b<=4);vector<int>P(d.n);for(int&u:P)fs>>u;assert(d.structural(P)&&d.physical(P).c<=d.B);Frame f(d,P);NearestWord nw(f);
 for(int j=0;j<NQ;j++){int k;fs>>k;vector<int>z(k);for(int&u:z){fs>>u;u=f.pos[u];}if(!nw.prepare(z)){cout<<"N "<<j<<"\n";continue;}Collar c(f,nw,b,full);auto vs=c.scan(j);for(int q=0;q<=b;q++){auto&s=vs[q];cout<<"S "<<j<<" "<<q<<" "<<s.ng<<" "<<s.nh<<" "<<s.sg<<" "<<s.sh<<" "<<s.phase<<" "<<s.lo<<" "<<s.mask<<" "<<s.vv.c<<" "<<s.vv.g<<" "<<s.vv.r<<" ";int h=0;const char*dig="0123456789abcdef";for(int w=0;w<=nw.m;w+=4){h=0;for(int a=0;a<4&&a+w<=nw.m;a++)h|=int(s.sites[a+w])<<a;cout<<dig[h];}cout<<"\n";if(s.phase>=0){auto p=c.physical(s.phase,s.lo,s.mask);auto v=d.physical(p);assert(d.structural(p)&&v.c<=d.B&&v.c==s.vv.c&&v.g==s.vv.g&&v.r==s.vv.r);if(emit){cout<<"P "<<j<<" "<<q;for(int u:p)cout<<" "<<u;cout<<"\n";}}}}
}
