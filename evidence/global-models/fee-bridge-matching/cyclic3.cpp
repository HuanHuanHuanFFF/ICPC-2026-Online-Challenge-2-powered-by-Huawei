#include <bits/stdc++.h>
#include "../../geometry/fee-conditioned-blocks/native_problem.hpp"
using namespace std;using W=__int128_t;
struct Word{int l,r,L,R,Lsoft,Rsoft;I o,p;};
struct CW{I geometry=0,paid=0,geoT=0,posT=0,pos=0;long double gain=0;int a=-1,b=-1,c=-1,w=-1,sg=0;I dc=0,dg=0,dr=0;};
struct Cycles{
 const Graph&f;vector<int>pi,rk,G,R,first,last;vector<I>O,P;int n,cap;I X,B;Raw base;long double start;CW all;vector<CW>each;
 Cycles(const Graph&F,vector<int> y,int m):f(F),pi(y),n(f.n),cap(m),B(f.B){base=f.literal(pi);if(!base.ok||base.c>B)throw runtime_error("invalid root");start=f.score(base);X=f.Q+base.g;rk.resize(n);O.assign(n+1,0);P.assign(n+1,0);G.resize(n*n);R.resize(n*n);
  for(int a=0;a<n;a++){rk[pi[a]]=a;O[a+1]=O[a]+f.o[pi[a]];P[a+1]=P[a]+f.p[pi[a]];for(int b=0;b<n;b++){G[a*n+b]=f.G[pi[a]*n+pi[b]];R[a*n+b]=f.R[pi[a]*n+pi[b]];}}each.resize(2*cap);
 }
 vector<Word> build(int w){vector<Word>v(n-w+1);for(int s=0;s+w<=n;s++){
  Word q{0,n-w,0,n-w,0,n-w,O[s+w]-O[s],P[s+w]-P[s]};int last=-1,first=n+w;
  for(int k=0;k<w;k++){int u=pi[s+k];q.l=max(q.l,f.lo[u]-k);q.r=min(q.r,f.hi[u]-k);for(int t:f.in[u])if(rk[t]<s)last=max(last,rk[t]);for(int t:f.out[u])if(rk[t]>=s+w)first=min(first,rk[t]);}
  q.L=max(q.l,last+1);q.R=min(q.r,first-w);q.Lsoft=max(q.l,last-w+1);q.Rsoft=min(q.r,first);v[s]=q;
 }return v;}
 static I det(I x,I y,I xx,I yy){return x*yy-y*xx;}
 int mate(int k,int a,int b,int c,int w,int side)const{
  if(a<=k&&k<a+w)return k+(side?c:b)-a;if(b<=k&&k<b+w)return k+(side?a:c)-b;if(c<=k&&k<c+w)return k+(side?b:a)-c;return k;
 }
 void check(int a,int b,int c,int w,int s,const vector<Word>&V){CW&u=each[(w-1)*2+s];u.geometry++;all.geometry++;auto&A=V[a];auto&H=V[b];auto&C=V[c];
  I om=O[b]-O[a+w],pm=P[b]-P[a+w],on=O[c]-O[b+w],pn=P[c]-P[b+w];
  I dc=det(C.o,C.p,A.o,A.p);
  if(!s)dc+=det(H.o,H.p,A.o,A.p)+det(H.o-A.o,H.p-A.p,om,pm)+det(C.o-A.o,C.p-A.p,on,pn);
  else dc+=det(C.o,C.p,H.o,H.p)+det(C.o-A.o,C.p-A.p,om,pm)+det(C.o-H.o,C.p-H.p,on,pn);
  I dg=0,dr=0;int prev=-1;for(int k:{a,a+w,b,b+w,c,c+w}){if(k==prev||k==0||k==n){prev=k;continue;}prev=k;int x=mate(k-1,a,b,c,w,s),y=mate(k,a,b,c,w,s);dg+=G[x*n+y]-G[(k-1)*n+k];dr+=R[x*n+y]-R[(k-1)*n+k];}
  W T=W(B)*(500000*dg-max<I>(X,1)*dr)-W(max<I>(X,1))*500000*dc;if(X>0&&T>0){u.geoT++;all.geoT++;}
  if(base.c+dc>B)return;u.paid++;all.paid++;if(X>0&&T<=0)return;u.posT++;all.posT++;
  long double gain;if(X>0)gain=X+dg==0?-start:start*expm1l(log1pl((long double)dg/X)-(long double)dc/B-(long double)dr/500000);else gain=f.score({base.c+dc,base.g+dg,base.r+dr,true})-start;
  if(gain<=1e-12L)return;for(CW*t:{&u,&all}){t->pos++;if(gain>t->gain){t->gain=gain;t->a=a;t->b=b;t->c=c;t->w=w;t->sg=s;t->dc=dc;t->dg=dg;t->dr=dr;}}
 }
 void run(){for(int w=1;w<=min(cap,n/3);w++){auto V=build(w);for(int a=0;a+3*w<=n;a++)for(int b=a+w;b+2*w<=n;b++){
   bool left=a>=V[b].L,right=b<=V[a].Rsoft;int limL=left?min(n-w,V[a].R):b,limR=right?min(n-w,V[b].R):b;
   for(int c=b+w;c<=max(limL,limR);c++){
    if(c<=limL&&b>=V[c].Lsoft)check(a,b,c,w,0,V);
    if(c<=limR&&a>=V[c].L)check(a,b,c,w,1,V);
   }
  }}}
 string fmt(const CW&x){ostringstream o;o<<setprecision(17)<<"{\"geometry\":"<<x.geometry<<",\"paid\":"<<x.paid<<",\"geometry_positive_tangent\":"<<x.geoT<<",\"paid_positive_tangent\":"<<x.posT<<",\"positive\":"<<x.pos<<",\"gain\":"<<x.gain;
 if(x.a>=0){vector<int>q(n);for(int i=0;i<n;i++)q[i]=pi[mate(i,x.a,x.b,x.c,x.w,x.sg)];Raw z=f.literal(q);if(!z.ok||z.c>B||z.c!=base.c+x.dc||z.g!=base.g+x.dg||z.r!=base.r+x.dr||fabsl(f.score(z)-start-x.gain)>1e-10)throw runtime_error("winner incorrect");o<<",\"cycle\":["<<x.a<<','<<x.b<<','<<x.c<<','<<x.w<<','<<x.sg<<"],\"C_delta\":"<<x.dc<<",\"G_delta\":"<<x.dg<<",\"R_delta\":"<<x.dr;}o<<'}';return o.str();}
 void dump(){cout<<setprecision(17)<<"{\"n\":"<<n<<",\"root\":"<<start<<",\"C\":"<<base.c<<",\"B\":"<<B<<",\"X\":"<<X<<",\"all\":"<<fmt(all)<<",\"by_width_orientation\":[";for(int i=0;i<int(each.size());i++){if(i)cout<<',';cout<<fmt(each[i]);}cout<<"]}\n";}
};
int main(int argc,char**argv){try{if(argc<3)return 2;ifstream src(argv[1]),o(argv[2]);Graph f(src);vector<int>p(f.n);for(int&i:p){o>>i;--i;}if(!o)throw runtime_error("root read");int w=argc>3?stoi(argv[3]):4;if(w<1||w>16)throw runtime_error("bounded width expected");Cycles m(f,p,w);m.run();m.dump();return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 1;}}
