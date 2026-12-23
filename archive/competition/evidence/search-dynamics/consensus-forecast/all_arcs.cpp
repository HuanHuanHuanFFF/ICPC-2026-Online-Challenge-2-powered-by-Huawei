// Exhaustive offline survey of one CF-specific two/three-name reinsertion family.
#define main original_anchor_entry
#include "anchor.cpp"
#undef main
#include <deque>
#include <chrono>
struct Survey:AN{
 using AN::AN;BB fw[NN],back[NN];struct Win{II rel=LOW;long long c=0;int p=-1,q=-1,side=0;};struct Ans{Win unc,aff;bool full=false;vector<int> spine,t1,t2;};struct Tok{vector<int> x;int l=0,h=0;long long O=0,P=0,inside=0;II ea=0;};
 void makebits(){for(int x=0;x<n;x++)for(int y=0;y<n;y++){if(pred[x][y])back[x].set(n-1-ix[y]);if(suc[x][y])fw[x].set(ix[y]);}}
 vector<int> smallcovers(int u,int v){
  BB A=fw[u]|fw[v],B=back[u]|back[v];A.reset(ix[u]);A.reset(ix[v]);B.reset(n-1-ix[u]);B.reset(n-1-ix[v]);
  int amin=A._Find_first(),bmax=n-1-int(B._Find_first());if(amin>bmax)return {-1};vector<int>c;
  if((int)A._Find_next(amin)>bmax)c.push_back(a[amin]);if(n-1-int(B._Find_next(n-1-bmax))<amin)c.push_back(a[bmax]);return c;
 }
 Tok info(vector<int>x,int put,const vector<int>&spine){
  Tok z;z.x=x;z.h=spine.size();for(int j=0;j<(int)x.size();j++){int u=x[j];z.l=max(z.l,g.lo[u]-put-j);z.h=min(z.h,g.hi[u]-put-j);z.inside+=z.O*g.p[u];z.O+=g.o[u];z.P+=g.p[u];if(j)z.ea+=arc(x[j-1],u);
   for(int i=0;i<(int)spine.size();i++){int b=spine[i];if(pred[u][b])z.l=max(z.l,i+1);if(suc[u][b])z.h=min(z.h,i);}
   for(int t=0;t<j;t++)if(pred[x[t]][u])z.l=NN;
  }return z;
 }
 static bool better(Win a,Win b){return a.rel>b.rel||(a.rel==b.rel&&tie(a.p,a.q,a.side)<tie(b.p,b.q,b.side));}
 void use(Win&w,Win x){if(better(x,w))w=x;}
 Ans calc(int u,int v,int z,bool hard=false){
  Ans res;vector<int>spine;for(int x:a)if(x!=u&&x!=v&&x!=z)spine.push_back(x);int m=spine.size();res.spine=spine;
  long long prefO[NN]{},prefP[NN]{},csp=root.c-rootFee;II esp=0,wf=II(500000)*X,rt=rootEdges-wf*root.c;
  for(int j=0;j<m;j++){int x=spine[j];csp+=prefO[j]*g.p[x];prefO[j+1]=prefO[j]+g.o[x];prefP[j+1]=prefP[j]+g.p[x];if(j)esp+=arc(spine[j-1],x);}
  for(int side=0;side<1+(z>=0);side++){
   vector<int>x1=side?vector<int>{z}:vector<int>{u,v};vector<int>x2=z<0?vector<int>{}:(side?vector<int>{u,v}:vector<int>{z});
   bool bad=false;for(int x:x1)for(int y:x2)if(pred[x][y])bad=true;if(bad)continue;
   Tok A=info(x1,0,spine),B=info(x2,x1.size(),spine);if(A.l>A.h||B.l>B.h)continue;int n1=x1.size(),n2=x2.size();
   int first=m,last=-1;for(int i=0;i<m;i++){int x=spine[i];if(i<g.lo[x]||i>g.hi[x])first=min(first,i);if(i+n1+n2<g.lo[x]||i+n1+n2>g.hi[x])last=max(last,i);}
   const long long c0=csp+A.inside+B.inside+A.O*B.P;const II k0=esp-wf*c0-rt;
   long long c1[NN],c2[NN];II t1[NN],t2[NN];
   auto phy=[&](int x,int y)->II{return x<0||y<0?0:e[x*n+y];};
   for(int p=0;p<=m;p++){int l=p?spine[p-1]:-1,r=p==m?-1:spine[p];auto eval=[&](Tok&Z,long long&c,II&t){if(Z.x.empty()){c=0;t=0;return;}c=prefO[p]*Z.P+Z.O*(prefP[m]-prefP[p]);t=phy(l,Z.x.front())+Z.ea+phy(Z.x.back(),r)-phy(l,r)-wf*c;};eval(A,c1[p],t1[p]);eval(B,c2[p],t2[p]);}
   auto put=[&](Win x){use(res.unc,x);if(x.c<=g.B)use(res.aff,x);};
   if(x2.empty()){
    for(int p=max({A.l,last+1,0});p<=min({A.h,first,m});++p)put({k0+t1[p],c0+c1[p],p,p,side});continue;
   }
   struct Range{int q,lo,hi;long long limit;};vector<Range> ranges;deque<int>dq;int lastbad=-1;
   for(int q=0;q<=m;q++){
    if(q){int j=q-1;int x=spine[j];if(j+n1<g.lo[x]||j+n1>g.hi[x])lastbad=j;
     if(j>=A.l&&j<=A.h&&j<=first){while(!dq.empty()&&t1[dq.back()]<t1[j])dq.pop_back();dq.push_back(j);}}
    while(!dq.empty()&&dq.front()<=lastbad)dq.pop_front();
    if(q<B.l||q>B.h||q<=last)continue;
    if(q>=A.l&&q<=A.h&&q<=first){int l=q?spine[q-1]:-1,r=q==m?-1:spine[q];II united=phy(l,x1.front())+A.ea+phy(x1.back(),x2.front())+B.ea+phy(x2.back(),r)-phy(l,r);put({k0+united-wf*(c1[q]+c2[q]),c0+c1[q]+c2[q],q,q,side});}
    if(dq.empty())continue;int p=dq.front();put({k0+t1[p]+t2[q],c0+c1[p]+c2[q],p,q,side});ranges.push_back({q,max(A.l,lastbad+1),min({A.h,first,q-1}),g.B-c0-c2[q]});
   }
   // Need exact affine affordable maximum only when it could affect a strict improvement, unless audit asks for it unconditionally.
   if(!hard&&(res.unc.rel<=0||res.unc.c<=g.B))continue;
   if(ranges.empty())continue;res.full=true;
   sort(ranges.begin(),ranges.end(),[](auto&x,auto&y){return x.limit<y.limit;});vector<int>pos;
   for(int p=max(0,A.l);p<=min({m,first,A.h});p++)pos.push_back(p);sort(pos.begin(),pos.end(),[&](int x,int y){return tie(c1[x],x)<tie(c1[y],y);});
   int size=1;while(size<=m)size*=2;vector<int>tree(2*size,-1);auto take=[&](int a,int b){if(a<0)return b;if(b<0)return a;return t1[a]>t1[b]||(t1[a]==t1[b]&&a<b)?a:b;};int i=0;
   for(auto r:ranges){while(i<(int)pos.size()&&c1[pos[i]]<=r.limit){int v=pos[i++],j=v+size;tree[j]=v;while(j>1){j/=2;tree[j]=take(tree[2*j],tree[2*j+1]);}}
    int x=r.lo+size,y=r.hi+1+size,best=-1;while(x<y){if(x&1)best=take(best,tree[x++]);if(y&1)best=take(best,tree[--y]);x/=2;y/=2;}if(best>=0)use(res.aff,{k0+t1[best]+t2[r.q],c0+c1[best]+c2[r.q],best,r.q,side});}
  }
  return res;
 }
 vector<int> material(const Ans&r,const Win&w,int u,int v,int z){vector<int>res;vector<int>one=w.side?vector<int>{z}:vector<int>{u,v},two=z<0?vector<int>{}:(w.side?vector<int>{u,v}:vector<int>{z});for(int j=0;j<=(int)r.spine.size();j++){if(j==w.p)for(auto x:one)res.push_back(x);if(j==w.q)for(auto x:two)res.push_back(x);if(j<(int)r.spine.size())res.push_back(r.spine[j]);}return res;}
 Raw check(const Ans&s,const Win&w,int u,int v,int z){
  auto q=material(s,w,u,v,z);auto a0=g.literal(q);assert(a0.ok&&a0.c==w.c);II t=II(g.B)*(500000*(a0.g-root.g)-X*(a0.r-root.r))-II(a0.c-root.c)*500000*X;assert(w.rel==t);return a0;
 }
 void runall(string dest,int maxheads,int radius){
  makebits();ofstream log(dest+".tsv"),sucout(dest+".wins"),wit(dest+".words");log<<"u\tr0\tr1\tsets\tgeom\tuncpos\taffpos\ttruewins\tfeequeries\tmaxaffsign\ttoptruegain\tbest_u_rel\n";
  for(int u=0;u<min(n,maxheads);u++){int c0=0,c1=0,sets=0,geom=0,up=0,ap=0,win=0,ft=0,fas=-2;long double bestgain=-1000;
   II ub=LOW;for(int v=0;v<n;v++){if(u==v||ix[v]==ix[u]+1||pred[u][v]||(suc[u]&pred[v]).any()||max(g.lo[u],g.lo[v]-1)>min(g.hi[u],g.hi[v]-1))continue;auto group=smallcovers(u,v);if(group.empty())continue;if(group[0]<0)c0++;else c1++;if(group[0]>=0&&radius==0)continue;
    for(int z:group){auto s=calc(u,v,z);sets++;if(s.unc.rel==LOW)continue;geom++;ub=max(ub,s.unc.rel);up+=s.unc.rel>0;ft+=s.full;
     if(s.unc.rel<=0){fas=max(fas,int((s.unc.rel>0)-(s.unc.rel<0)));continue;}if(s.aff.rel==LOW)continue;fas=max(fas,int((s.aff.rel>0)-(s.aff.rel<0)));if(s.aff.rel<=0)continue;ap++;auto zz=check(s,s.aff,u,v,z);long double d=g.score(zz)-g.score(root);bestgain=max(bestgain,d);
     sucout<<setprecision(18)<<u+1<<' '<<v+1<<' '<<z+1<<' '<<s.aff.p<<' '<<s.aff.q<<' '<<s.aff.side<<' '<<dec(s.aff.rel)<<' '<<zz.c<<' '<<zz.g<<' '<<zz.r<<' '<<d<<'\n';
     if(d>1e-13L){win++;wit<<u+1<<' '<<v+1<<' '<<z+1<<' '<<setprecision(18)<<d;for(int x:material(s,s.aff,u,v,z))wit<<' '<<x+1;wit<<'\n';}
    }}log<<u+1<<'\t'<<c0<<'\t'<<c1<<'\t'<<sets<<'\t'<<geom<<'\t'<<up<<'\t'<<ap<<'\t'<<win<<'\t'<<ft<<'\t'<<fas<<'\t'<<setprecision(18)<<bestgain<<'\t'<<(ub==LOW?"NA":dec(ub))<<'\n';
  }
 }
};
int main(int argc,char**argv){if(argc<4)return 2;ifstream f(argv[1]),p(argv[2]);Survey s(f,p);s.makebits();string op=argv[3];if(op=="--query"){int u,v,z;while(cin>>u>>v>>z){--u;--v;--z;auto t=s.calc(u,v,z,true);for(auto w:{t.unc,t.aff}){if(w.rel==LOW)cout<<" NA";else{s.check(t,w,u,v,z);cout<<' '<<dec(w.rel);}}cout<<'\n';}}else s.runall(op,argc>=5?atoi(argv[4]):s.n,argc>=6?atoi(argv[5]):1);return 0;}
