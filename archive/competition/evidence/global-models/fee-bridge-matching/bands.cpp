#include <bits/stdc++.h>
#include "../../geometry/fee-conditioned-blocks/native_problem.hpp"
using namespace std;using W=__int128_t;
struct Cut{short k=0,nw=0;char s=0;}; // s=0 uses left seat of boundary k; s=1 uses right
struct Edit{short a,b,w,bl=-1,bh=-1; signed char dir=0,nc=0;Cut cuts[4];int O,P;I c=0,g=0,r=0;W t=0;};
struct Open{int j;W val;};
struct Boundary{bool set=false;I h=0,dc=1;int i=-1,j=-1;};
struct Gate{
 const Graph&f;vector<int> pi,rk,G,R,E;vector<I>O,P,H,row,col;const int n;const I B;Raw base;I X;long double sc;
 vector<Edit>m;int mo=0,mp=0,cap,ln,ld;Boundary lower,upper;I ignoreFeePosT=0,ignoreFeeSingT=0,overFeePosT=0;I widthOk=0,wrongInternal=0,twoDir=0,farBlock=0;
 vector<int>by;vector<vector<Open>>s1;vector<vector<int>>s2;
 I diagGenerated=0,geometry=0,affordable=0,tpos=0,positive=0,singles=0,singT=0,sgpos=0,dres=0,bres=0;
 I proposedCuts[3]={},paidCuts[3]={};int pbest=-1,qbest=-1,sbest=-1;long double best=0,bests=0;
 Gate(const Graph&f_,vector<int>p,int w,int num=1,int den=1):f(f_),pi(p),n(f.n),B(f.B),cap(w),ln(num),ld(den){
  if(ln<0||ln>64||ld<=0||ld>64)throw runtime_error("fee multiplier range");
  if(w<1||w>32)throw runtime_error("width 1..32");base=f.literal(pi);if(!base.ok||base.c>B)throw runtime_error("bad root");X=f.Q+base.g;sc=f.score(base);rk.resize(n);O.assign(n+1,0);P.assign(n+1,0);G.resize(n*n);R.resize(n*n);H.resize(n*n);row.assign(n,LLONG_MIN);col=row;
  for(int i=0;i<n;i++){int x=pi[i];rk[x]=i;O[i+1]=O[i]+f.o[x];P[i+1]=P[i]+f.p[x];for(int j=0;j<n;j++){int y=pi[j];G[i*n+j]=f.G[x*n+y];R[i*n+j]=f.R[x*n+y];I h=I(ld)*(500000LL*G[i*n+j]-max<I>(X,1)*R[i*n+j]);H[i*n+j]=h;row[i]=max(row[i],h);col[j]=max(col[j],h);}}
  E.assign((n+1)*(n+1),0);for(int i=0;i<n;i++)for(int j:f.out[pi[i]])E[(i+1)*(n+1)+rk[j]+1]=1;
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)E[(i+1)*(n+1)+j+1]+=E[(i+1)*(n+1)+j]+E[i*(n+1)+j+1]-E[i*(n+1)+j];
  for(int len=1;len<=cap;len++)for(int a=0;a+len<=n;a++)for(int b=a+len;b+len<=n;b++){
   bool ok=true;for(int j=0;j<len;j++)if(b+j>f.hi[pi[a+j]]||a+j<f.lo[pi[b+j]]){ok=false;break;}if(!ok)continue;widthOk++;
   int e=a+len;if(rect(a,e,b,b+len)){wrongInternal++;continue;}
   bool out=rect(a,e,e,b),in=rect(e,b,b,b+len);if(out&&in){twoDir++;continue;}
   Edit z{};z.bl=z.bh=-1;z.a=a;z.b=b;z.w=len;
   if(out||in){z.dir=out?1:-1;auto test=[&](int l,int h){return out?rect(a,e,l,h):rect(l,h,b,b+len);};
    int L=e,U=b-1;while(L<U){int t=(L+U)/2;if(test(e,t+1))U=t;else L=t+1;}z.bl=L;
    if(test(min(b,L+cap),b)){farBlock++;continue;}
    L=z.bl;U=min(b-1,L+cap-1);while(L<U){int t=(L+U+1)/2;if(test(t,b))L=t;else U=t-1;}z.bh=L;
   }
   I oa=O[e]-O[a],ob=O[b+len]-O[b],pa=P[e]-P[a],pb=P[b+len]-P[b];z.O=ob-oa;z.P=pb-pa;
   z.c=ob*pa-oa*pb+z.O*(P[b]-P[e])-z.P*(O[b]-O[e]);mo=max(mo,abs(z.O));mp=max(mp,abs(z.P));
   int bd[]={a,e,b,b+len};int prev=-1;for(int k:bd){if(k==prev||k==0||k==n){prev=k;continue;}prev=k;
    int u=mate(z,k-1),v=mate(z,k);z.g+=G[u*n+v]-G[(k-1)*n+k];z.r+=R[u*n+v]-R[(k-1)*n+k];
    if((u!=k-1)^(v!=k)){int s=u!=k-1?0:1;z.cuts[int(z.nc++)]={(short)k,(short)(s?v:u),(char)s};}
   }
   z.t=tangent(z.c,z.g,z.r);if(!z.dir&&X>0&&z.t>0){ignoreFeeSingT++;if(base.c+z.c<=B)facet(z.c,z.g,z.r,m.size(),-1);}
   if(!z.dir&&base.c+z.c<=B){singles++;singT+=z.t>0;auto y=gain(z.c,z.g,z.r);if(y>1e-12L){sgpos++;if(y>bests){bests=y;sbest=m.size();}}}
   m.push_back(z);
  }
  s1.resize(2*(n+1));s2.resize(4*(n+1)*(n+1));
  for(int i=0;i<(int)m.size();i++){const auto&z=m[i];for(int j=0;j<z.nc;j++){Cut a=z.cuts[j];s1[oneKey(a)].push_back({i,z.t-W(B)*singleEdge(a)});
    for(int k=j+1;k<z.nc;k++){Cut b=z.cuts[k];s2[twoKey(a,b,false)].push_back(i);}
   }}
  for(auto&b:s1)sort(b.begin(),b.end(),[](const Open&a,const Open&b){return a.val!=b.val?a.val>b.val:a.j<b.j;});
  by.resize(m.size());iota(by.begin(),by.end(),0);sort(by.begin(),by.end(),[&](int a,int b){return m[a].t!=m[b].t?m[a].t>m[b].t:a<b;});
 }
 int oneKey(Cut a)const{return 2*a.k+a.s;}
 int twoKey(Cut a,Cut b,bool flip)const{return ((a.k*(n+1)+b.k)*2+(a.s^flip))*2+(b.s^flip);}
 I singleEdge(Cut a)const{int k=a.k;return (a.s?H[(k-1)*n+a.nw]:H[a.nw*n+k])-H[(k-1)*n+k];}
 W tangent(I c,I g,I r)const{return W(ld)*B*(500000*g-max<I>(1,X)*r)-W(ln)*max<I>(1,X)*500000*c;}
 int rect(int a,int b,int c,int d)const{return E[b*(n+1)+d]-E[b*(n+1)+c]-E[a*(n+1)+d]+E[a*(n+1)+c];}
 static int mate(const Edit&z,int p){if(z.a<=p&&p<z.a+z.w)return p+z.b-z.a;if(z.b<=p&&p<z.b+z.w)return p-z.b+z.a;return p;}
 static bool overlap(int a,int w,int b,int v){return a<b+v&&b<a+w;}
 static bool clash(const Edit&x,const Edit&y){return overlap(x.a,x.w,y.a,y.w)||overlap(x.a,x.w,y.b,y.w)||overlap(x.b,x.w,y.a,y.w)||overlap(x.b,x.w,y.b,y.w);}
 bool geo(const Edit&x,const Edit&y)const{
  if(clash(x,y))return false;auto*u=&x,*v=&y;if(u->a>v->a)swap(u,v);
  if(u->b<v->a||v->b<u->b)return !u->dir&&!v->dir;
  return (!u->dir||(u->dir==1&&u->bl>=v->a&&u->bh<v->a+v->w))&&(!v->dir||(v->dir==-1&&v->bl>=u->b&&v->bh<u->b+u->w))&&!rect(u->a,u->a+u->w,v->b,v->b+v->w);
 }
 void joint(const Edit&x,const Edit&y,I&c,I&g,I&r,int&ct,I&det)const{
  det=0;if(x.a<y.a&&y.a<x.b&&x.b<y.b)det=I(x.O)*y.P-I(x.P)*y.O;else if(y.a<x.a&&x.a<y.b&&y.b<x.b)det=I(y.O)*x.P-I(y.P)*x.O;
  c=x.c+y.c+det;g=x.g+y.g;r=x.r+y.r;ct=0;
  for(int i=0,j=0;i<x.nc&&j<y.nc;){Cut a=x.cuts[i],b=y.cuts[j];if(a.k<b.k){i++;continue;}if(a.k>b.k){j++;continue;}i++;j++;if(a.s==b.s)continue;
   int k=a.k,ol=k-1,orr=k,nl=a.s?b.nw:a.nw,nr=a.s?a.nw:b.nw;
   g+=G[nl*n+nr]-G[nl*n+orr]-G[ol*n+nr]+G[ol*n+orr];r+=R[nl*n+nr]-R[nl*n+orr]-R[ol*n+nr]+R[ol*n+orr];ct++;
  }
 }
 long double gain(I c,I g,I r)const{if(!X)return f.score({base.c+c,base.g+g,base.r+r,true})-sc;if(X+g==0)return -sc;return sc*expm1l(log1pl((long double)g/X)-(long double)c/B-(long double)r/500000);}
 void facet(I c,I g,I r,int i,int j){
  if(!c)return;I h=500000*g-X*r;bool islower=c>0;if(c<0){h=-h;c=-c;}auto&v=islower?lower:upper;
  if(!v.set||(islower?W(h)*v.dc>W(v.h)*c:W(h)*v.dc<W(v.h)*c)){v={true,h,c,i,j};}
 }
 string boundsJson(const Boundary&z)const{
  if(!z.set)return "null";ostringstream o;o<<"{\"h\":"<<z.h<<",\"abs_dC\":"<<z.dc<<",\"moves\":["<<fmt(m[z.i]);if(z.j>=0)o<<','<<fmt(m[z.j]);o<<"]}";return o.str();
 }
 void evaluate(int i,int j){const auto&x=m[i];const auto&y=m[j];if(clash(x,y))return;diagGenerated++;if(!geo(x,y))return;geometry++;I c,g,r,k;int ct;joint(x,y,c,g,r,ct,k);proposedCuts[min(ct,2)]++;W t=tangent(c,g,r);if(X>0&&t>0){ignoreFeePosT++;if(base.c+c>B)overFeePosT++;}
  if(base.c+c>B)return;if(X>0&&t>0)facet(c,g,r,i,j);affordable++;paidCuts[min(ct,2)]++;
  if(X>0&&tangent(c,g,r)<=0)return;tpos++;auto v=gain(c,g,r);if(v>1e-12L){positive++;dres+=bool(x.dir||y.dir);bres+=base.c+x.c>B||base.c+y.c>B;if(v>best){best=v;pbest=i;qbest=j;}}
 }
 void scan(){
  vector<int>vis(m.size(),-1);for(int i=0;i<(int)m.size();i++){const Edit&x=m[i];W Hdet=W(ln)*max<I>(1,X)*500000*(I(abs(x.O))*mp+I(abs(x.P))*mo);
   auto emit=[&](int j){if(j<=i||vis[j]==i)return;vis[j]=i;evaluate(i,j);};
   // >=2 shared seams: signatures are complete; no one-seam optimistic cutoff allowed here.
   for(int k=0;k<x.nc;k++)for(int l=k+1;l<x.nc;l++)for(int j:s2[twoKey(x.cuts[k],x.cuts[l],true)])emit(j);
   // Exactly one shared seam: withhold that edge on both unary quotes, put any best possible original new contact back.
   for(int k=0;k<x.nc;k++){Cut s=x.cuts[k];W bound=x.t-W(B)*singleEdge(s)+Hdet+W(B)*((s.s?col[s.nw]:row[s.nw])-H[(s.k-1)*n+s.k]);
    for(const auto&v:s1[oneKey(s)^1]){if(X>0&&bound+v.val<=0)break;emit(v.j);}
   }
   // No shared seam: only interleaved native fee cross term survives.
   for(int j:by){if(X>0&&x.t+m[j].t+Hdet<=0)break;emit(j);}
  }
 }
 vector<int> material(const Edit&x,const Edit*y)const{auto z=pi;for(int a=0;a<x.w;a++)swap(z[x.a+a],z[x.b+a]);if(y)for(int a=0;a<y->w;a++)swap(z[y->a+a],z[y->b+a]);return z;}
 string fmt(const Edit&s)const{return "["+to_string(s.a)+","+to_string(s.b)+","+to_string(s.w)+"]";}
 void dump(){cout<<setprecision(17)<<"{\"fee_multiplier\":["<<ln<<','<<ld<<"],\"lower_violated_ratio\":"<<boundsJson(lower)<<",\"upper_violated_ratio\":"<<boundsJson(upper)<<",\"geometry_positive_tangent_ignoring_B\":"<<ignoreFeePosT<<",\"overbudget_positive_tangent\":"<<overFeePosT<<",\"geometry_single_positive_tangent_ignoring_B\":"<<ignoreFeeSingT<<",\"n\":"<<n<<",\"max_width\":"<<cap<<",\"base\":"<<sc<<",\"X\":"<<X<<",\"C\":"<<base.c<<",\"B\":"<<B<<",\"window_pass\":"<<widthOk<<",\"irreversible_arrow\":"<<wrongInternal<<",\"opposite_D\":"<<twoDir<<",\"too_far_D\":"<<farBlock<<",\"pool\":"<<m.size()<<",\"single_paid\":"<<singles<<",\"single_positive_tangent\":"<<singT<<",\"single_positive\":"<<sgpos<<",\"single_gain\":"<<bests;
  if(sbest>=0)cout<<",\"single_move\":"<<fmt(m[sbest]);
  cout<<",\"disjoint_evaluated\":"<<diagGenerated<<",\"geometry_after_bounds\":"<<geometry<<",\"paid_after_bounds\":"<<affordable<<",\"paid_0_1_2plus_contacts\":["<<paidCuts[0]<<','<<paidCuts[1]<<','<<paidCuts[2]<<"],\"positive_tangent\":"<<tpos<<",\"positive\":"<<positive<<",\"dag_rescue_positive\":"<<dres<<",\"budget_rescue_positive\":"<<bres<<",\"gain\":"<<best;
  if(pbest>=0){const auto&x=m[pbest];const auto&y=m[qbest];Raw z=f.literal(material(x,&y));I c,g,r,t;int ct;joint(x,y,c,g,r,ct,t);if(!z.ok||z.c>B||z.c!=base.c+c||z.g!=base.g+g||z.r!=base.r+r||fabsl(f.score(z)-sc-best)>1e-10L)throw runtime_error("winner wrong");
   cout<<",\"moves\":["<<fmt(x)<<','<<fmt(y)<<"],\"delta_C\":"<<c<<",\"delta_G\":"<<g<<",\"delta_R\":"<<r<<",\"fee_interaction\":"<<t<<",\"contacts\":"<<ct<<",\"unary_original_gain_ignoring_constraints\":["<<gain(x.c,x.g,x.r)<<','<<gain(y.c,y.g,y.r)<<']';}
  cout<<"}\n";
 }
};
int main(int argc,char**argv){try{if(argc<4)return 2;ifstream in(argv[1]),rr(argv[2]);Graph f(in);vector<int>ord(f.n);for(int&i:ord){rr>>i;--i;}if(!rr)throw runtime_error("root read");Gate g(f,ord,stoi(argv[3]),argc>4?stoi(argv[4]):1,argc>5?stoi(argv[5]):1);g.scan();g.dump();return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 1;}}
