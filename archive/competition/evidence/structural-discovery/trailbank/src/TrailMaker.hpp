#pragma once
#include "TrailPrice.hpp"
#include "TrailFiber.hpp"
namespace tb {
struct SeedArc {int u=0,v=0;double pledge=neg;bool known=false;int row=0;};
template<int K>vector<SeedArc> seedPool(const PriceTable&t,const trailhist::Collector<K>&b,int count){
 vector<SeedArc> pool[2];const int n=t.n;auto cmp=[](const SeedArc&a,const SeedArc&b){if(a.pledge!=b.pledge)return a.pledge>b.pledge;return a.u!=b.u?a.u<b.u:a.v<b.v;};
 for(int x=1;x<=n;x++){SeedArc row[2];row[0].pledge=row[1].pledge=neg;
  for(int y=1;y<=n;y++)if(t.ok[t.id(x,y)]){
   auto h=b.get(x,y);bool seen=h!=nullptr;double p=t.price[t.id(x,y)]/t.sd+.43*std::log1p(h?h->ep:0)+.09*std::log1p(h?h->tot:0)
    -.03*t.hints[t.id(x,y)].clash;
   SeedArc s{x,y,p,seen,x};if(!row[seen].u||cmp(s,row[seen]))row[seen]=s;}
  for(int i=0;i<2;i++)if(row[i].u)pool[i].push_back(row[i]);}
 for(auto&g:pool)std::sort(g.begin(),g.end(),cmp);vector<SeedArc>res;int p[2]={};
 for(int k=0;k<count;k++){int a=(k%3!=2);if(p[a]==(int)pool[a].size())a^=1;if(p[a]==(int)pool[a].size())break;res.push_back(pool[a][p[a]++]);}return res;
}
inline int viol(int i,const Job&u){return std::max({u.l-i,i-u.r,0});}
struct Draft{
 SeedArc seed;vector<vector<int>> atoms;vector<int> proto;int g=0,dag=0,wc=0,wd=0,iniDag=0,iniWc=0;double merit=neg;bool possible=false,expired=false;
};
template<int K>struct Maker{
 const PriceTable&t;const trailhist::Collector<K>&bank;const Graph&d;const Root&r;int n;
 Maker(const PriceTable&T,const trailhist::Collector<K>&B):t(T),bank(B),d(t.d),r(t.r),n(t.n){}
 double EV(int x,int y)const{const auto&e=d.arc(x,y);return e.s-.000002*t.alpha*e.r;}
 std::vector<int> wordFor(SeedArc seed,bool context)const{
  int u=seed.u,v=seed.v,p=r.pos[u],q=r.pos[v];int L=1,R=1;auto h=bank.get(u,v);
  if(context&&h){if(h->left<=p&&trailhist::seqHash(r.w.data()+p-h->left+1,h->left)==h->lsig)L=h->left;
   else if(p>1&&r.w[p-1]==h->preleft)L=2;
   if(q+h->right-1<=n&&trailhist::seqHash(r.w.data()+q,h->right)==h->rsig)R=h->right;
   else if(q<n&&r.w[q+1]==h->postright)R=2;}
  // Restrict overlap between the source / destination root runs; retain both witness endpoints.
  if(q<=p){L=std::min(L,p-q);R=std::min(R,p-L+1-q);if(R<1)R=1;}
  vector<int>a;for(int j=p-L+1;j<=p;j++)a.push_back(r.w[j]);for(int j=q;j<q+R;j++)a.push_back(r.w[j]);return a;
 }
 Draft place(SeedArc seed,bool context)const{
  Draft z;z.seed=seed;vector<int>atom=wordFor(seed,context);int len=atom.size();vector<int>inside(n+1,-1),rem(1);
  int lo=1,hi=n-len+1;double ae=0; i64 oi=0,pi=0,ci=0;int prev=0;
  for(int k=0;k<len;k++){int x=atom[k];if(inside[x]>=0)return z;inside[x]=k;lo=std::max(lo,d.j[x].l-k);hi=std::min(hi,d.j[x].r-k);
   ae+=EV(prev,x);ci+=oi*d.j[x].p;oi+=d.j[x].o;pi+=d.j[x].p;prev=x;}
  if(lo>hi)return z;
  auto h=bank.get(seed.u,seed.v);int loc=h?h->loc:r.pos[seed.u];
  for(int x:atom)for(int y:d.j[x].pre)if(inside[y]>=inside[x])return z;
  for(int j=1;j<=n;j++)if(inside[r.w[j]]<0)rem.push_back(r.w[j]);const int m=rem.size()-1;
  vector<int>pc(m+1),sc(m+1),ld(m+1),rd(m+2),lc(m+1),rc(m+2);vector<i64>O(m+1),P(m+1);i64 c0=d.C0+ci;double base=ae;prev=0;
  for(int j=1;j<=m;j++){int x=rem[j];int left=0,right=0;for(int y:d.j[x].suc)left+=inside[y]>=0;for(int y:d.j[x].pre)right+=inside[y]>=0;
   pc[j]=pc[j-1]+left;sc[j]=sc[j-1]+right;ld[j]=ld[j-1]+viol(j,d.j[x]);lc[j]=lc[j-1]+(viol(j,d.j[x])!=0);
   c0+=O[j-1]*d.j[x].p;O[j]=O[j-1]+d.j[x].o;P[j]=P[j-1]+d.j[x].p;
   base+=EV(prev,x);prev=x;}
  for(int j=m;j>=1;j--){int h=viol(j+len,d.j[rem[j]]);rd[j]=rd[j+1]+h;rc[j]=rc[j+1]+(h!=0);}
  for(int g=lo-1;g<=hi-1;g++){int u=rem[g],v=g==m?0:rem[g+1];i64 c=c0+O[g]*pi+oi*(P[m]-P[g]);
   double score=base-EV(u,v)+EV(u,atom.front())+EV(atom.back(),v)-t.alpha/d.B*c;
   int dag=pc[m]-pc[g]+sc[g],wd=ld[g]+rd[g+1],wc=lc[g]+rc[g+1];
   double merit=score-t.sd*(3.*dag+1.25*wc+.22*wd+.007*std::abs(g+1+inside[seed.u]-loc))-2.*t.alpha/d.B*std::max<i64>(c-d.B,0);
   if(merit>z.merit){z.g=g;z.dag=dag;z.wc=wc;z.wd=wd;z.merit=merit;}}
  if(z.merit<neg/2)return z;z.iniDag=z.dag;z.iniWc=z.wc;z.possible=true;z.atoms={atom};z.proto={0};
  z.proto.insert(z.proto.end(),rem.begin()+1,rem.begin()+z.g+1);z.proto.insert(z.proto.end(),atom.begin(),atom.end());z.proto.insert(z.proto.end(),rem.begin()+z.g+1,rem.end());return z;
 }
 // mode 0=conflict/price, 1=same restrictions but history-covered addition first, 2=deterministic random variable set.
 void grow(Draft&z,int wanted,int mode,uint64_t seed,double deadline) const{
  if(!z.possible)return;vector<char>used(n+1);for(auto&a:z.atoms)for(int x:a)used[x]=1;
  auto salt=[&](){seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;return seed;};
  while(int(z.atoms.size())<wanted){
   if(cpu()>deadline){z.expired=true;return;}Root p(d,z.proto);const auto &w=z.proto;const int al=p.pos[z.atoms[0].front()],ar=p.pos[z.atoms[0].back()];
   vector<int>up(n+1),dn(n+1),cu(n+1),cd(n+1);
   for(int i=1;i<=n;i++){auto&j=d.j[w[i]];int h=viol(i,j),hu=viol(i+1,j),hd=viol(i-1,j);
    up[i]=up[i-1]+hu-h;dn[i]=dn[i-1]+hd-h;cu[i]=cu[i-1]+(hu!=0)-(h!=0);cd[i]=cd[i-1]+(hd!=0)-(h!=0);}
   std::vector<int> src;for(int a=1;a<=n;a++)if(!used[w[a]])src.push_back(a);
   if(src.empty())break;
   if(mode==2){int j=salt()%src.size();src={src[j]};}
   double best=neg;int from=0,to=0,bd=0,bw=0,bc=0;bool anyH=false;
   auto id=[&](int x,int y){return(size_t)x*(n+1)+y;};
   for(int a:src){if((a&31)==0&&cpu()>deadline){z.expired=true;return;}int x=w[a];const Job&j=d.j[x];int pr=w[a-1],nx=a<n?w[a+1]:0;
    int ox=viol(a,j);double remove=EV(pr,nx)-EV(pr,x)-EV(x,nx);
    for(int dir:{-1,1}){
     int dg=0;for(int b=a+dir;b>=1&&b<=n;b+=dir){
      int y=w[b];int rel=int(t.adj[id(x,y)])-int(t.adj[id(y,x)]);dg+=dir*rel;int gap=(dir>0?b:b-1);
      if(gap>=al&&gap<ar)continue;
      int l=w[gap],rr=gap<n?w[gap+1]:0;
      int dw=(dir>0?dn[b]-dn[a]:up[a-1]-up[b-1])+viol(b,j)-ox;
      int wc=(dir>0?cd[b]-cd[a]:cu[a-1]-cu[b-1])+(viol(b,j)!=0)-(ox!=0);
      i64 dc=dir>0?(p.O[b]-p.O[a])*j.p-i64(j.o)*(p.P[b]-p.P[a]):i64(j.o)*(p.P[a-1]-p.P[b-1])-(p.O[a-1]-p.O[b-1])*j.p;
      double de=remove+EV(l,x)+EV(x,rr)-EV(l,rr);
      bool has=false;if(mode==1)has=bank.get(l,x)||bank.get(x,rr);
      if(mode==1&&anyH&&!has)continue;
      double merit=de-t.alpha/d.B*dc-t.sd*(3.*dg+1.25*wc+.22*dw);
      if((mode==1&&has&&!anyH)||merit>best){best=merit;from=a;to=b;bd=dg;bw=dw;bc=wc;anyH=has;}
     }}}
   if(!from)break;int x=w[from];used[x]=1;z.atoms.push_back({x});
   z.proto.erase(z.proto.begin()+from);z.proto.insert(z.proto.begin()+to,x);z.dag+=bd;z.wd+=bw;z.wc+=bc;
  }}
};
}
