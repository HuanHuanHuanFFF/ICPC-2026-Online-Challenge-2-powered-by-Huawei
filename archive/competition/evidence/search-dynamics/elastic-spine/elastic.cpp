#include "../../geometry/fee-conditioned-blocks/native_problem.hpp"
#include <array>
#include <bit>
#include <cassert>
#include <set>
#include <tuple>
#include <map>
using namespace std;using Z=__int128;constexpr Z LOW=-(Z(1)<<125);
string dec(Z x){bool m=x<0;if(m)x=-x;string r;do{r.push_back('0'+x%10);x/=10;}while(x);if(m)r.push_back('-');reverse(r.begin(),r.end());return r;}
struct Opt{Z maxval=LOW,root=0;Raw z;long long nodes=0,tr=0;vector<int>order;};
struct Sp{Graph g;vector<int>a;int n;Raw base;I X;
 Sp(istream&f,istream&p):g(f),a(g.n),n(g.n){for(int&x:a){p>>x;--x;}base=g.literal(a);assert(base.ok&&base.c<=g.B);X=g.Q+base.g;}
 I val(int x,int y){return x<0||y<0?0:500000LL*g.G[x*n+y]-X*g.R[x*n+y];}
 Opt solve(vector<int>F,int w,int lp=1,int lq=1){
  int m=F.size(),ww=2*w,lasts=ww+m+2,sentinel=lasts-1,fs=1<<m,full=fs-1;vector<int>fidx(n,-1),idx(n,-1),spine;for(int i=0;i<m;i++)fidx[F[i]]=i;
  for(int x:a)if(fidx[x]<0){idx[x]=spine.size();spine.push_back(x);}int s=spine.size();vector<I>po(s+1),fx(fs);for(int i=0;i<s;i++)po[i+1]=po[i]+g.o[spine[i]];for(int j=1;j<fs;j++)fx[j]=fx[j&(j-1)]+g.o[F[countr_zero((unsigned)j)]];
  vector<int>ma,id(1<<ww,-1);for(int k=0;k<(1<<ww);k++)if(popcount((unsigned)k)==w){id[k]=ma.size();ma.push_back(k);}int sz=ma.size(),nodes=fs*sz*lasts,st= id[(1<<w)-1]*lasts+sentinel;
  vector<vector<int>> after(sz,vector<int>(ww+1,-1));for(int i=0;i<sz;i++)for(int j=0;j<=ww;j++)if(!(ma[i]>>j&1)&&((ma[i]|(1<<j))&1))after[i][j]=id[(ma[i]|(1<<j))>>1];
  vector<int> needf(n);vector<vector<int>>pred(n);for(int x=0;x<n;x++)for(int v:g.in[x]){if(fidx[v]>=0)needf[x]|=1<<fidx[v];else pred[x].push_back(idx[v]);}
  vector<int>back(size_t(s+1)*nodes,-1);vector<Z>cur(nodes,LOW),nex(nodes,LOW);cur[st]=0;vector<I>cst(nodes),nst(nodes);vector<int> req(n);Opt O;int end=-1;Z tag=Z(500000)*X*lp,arcprice=Z(g.B)*lq;
  O.root=arcprice*(500000LL*base.g-X*base.r)-tag*base.c;
  for(int t=0;t<=s;t++){int L=t-w;for(int x=0;x<n;x++){req[x]=0;for(int i:pred[x])if(i>=L){if(i>=L+ww){req[x]=-1;break;}req[x]|=1<<(i-L);}}
   for(int h=0;h<fs;h++){int pos=t+popcount((unsigned)h);
    for(int si=0;si<sz;si++){int mask=ma[si],beg=(h*sz+si)*lasts;bool live=false;for(int l=0;l<lasts;l++)if(cur[beg+l]!=LOW){live=true;break;}if(!live)continue;
     I consumed=g.l0+fx[h]+po[max(0,L)];for(int q=mask;q;q&=q-1){int r=L+countr_zero((unsigned)q);if(r>=0&&r<s)consumed+=g.o[spine[r]];}
     struct Go{int x,nh,si,li,dt;I fee;};array<Go,16>go;int ct=0;
     auto add=[&](int x,int nh,int ui,int li,int dt){if(req[x]<0||(req[x]&~mask)||(needf[x]&~h)||pos<g.lo[x]||pos>g.hi[x])return;go[ct++]={x,nh,ui,li,dt,consumed*g.p[x]+I(g.o[x])*g.q[x]};};
     for(int j=0;j<=ww&&t<s;j++){int ix=L+j;if(after[si][j]>=0&&ix>=0&&ix<s)add(spine[ix],h,after[si][j],j,1);}for(int j=0;j<m;j++)if(!(h>>j&1))add(F[j],h|(1<<j),si,ww+1+j,0);
     for(int l=0;l<lasts;l++){int key=beg+l;if(cur[key]==LOW)continue;O.nodes++;int u=-1;if(l<=ww){int r=L+l-1;assert(r>=0&&r<s);u=spine[r];}else if(l<sentinel)u=F[l-ww-1];
      if(t==s&&h==full){if(cur[key]>O.maxval||(cur[key]==O.maxval&&cst[key]<O.z.c)){O.maxval=cur[key];O.z.c=cst[key];end=key;}continue;}
      for(int z=0;z<ct;z++){auto e=go[z];int k=(e.nh*sz+e.si)*lasts+e.li;Z&old=e.dt?nex[k]:cur[k];I &oldc=e.dt?nst[k]:cst[k];Z v=cur[key]+arcprice*val(u,e.x)-tag*e.fee;I nv=cst[key]+e.fee;O.tr++;
       if(v>old||(v==old&&nv<oldc)){old=v;oldc=nv;back[size_t(t+e.dt)*nodes+k]=key;}}
     }
    }
   }if(t<s){swap(cur,nex);swap(cst,nst);fill(nex.begin(),nex.end(),LOW);}
  }
  assert(end>=0);int t=s;while(t||end!=st){int l=end%lasts;int u=l<=ww?spine[t-w+l-1]:F[l-ww-1];O.order.push_back(u);end=back[size_t(t)*nodes+end];if(l<=ww)t--;assert(end>=0);}reverse(O.order.begin(),O.order.end());auto z=g.literal(O.order);assert(z.ok&&z.c==O.z.c&&arcprice*(500000LL*z.g-X*z.r)-tag*z.c==O.maxval);O.z=z;return O;}
 vector<I> margin;vector<int> picks(){margin.assign(n,0);vector<pair<I,int>>s;for(int t=0;t<n;t++){int x=a[t];I inlet=-(1LL<<61),outlet=-(1LL<<61);for(int y=0;y<n;y++)if(x!=y){if(t+1==n||y!=a[t+1])outlet=max(outlet,val(x,y));if(t==0||y!=a[t-1])inlet=max(inlet,val(y,x));}margin[x]=inlet+outlet-val(t?a[t-1]:-1,x)-val(x,t+1<n?a[t+1]:-1);s.emplace_back(-margin[x],x);}sort(s.begin(),s.end());vector<int>z;for(int i=0;i<min(6,n);i++)z.push_back(s[i].second);
  for(int t:{n/3,2*n/3})if(find(z.begin(),z.end(),a[t])==z.end())z.push_back(a[t]);return z;}
};
int main(int c,char**v){if(c<4)return 2;ifstream f(v[1]),p(v[2]);Sp S(f,p);string op=v[3];if(op=="--query"){int w,m,lp,lq;while(cin>>w>>m>>lp>>lq){vector<int>F(m);for(int&x:F){cin>>x;x--;}auto z=S.solve(F,w,lp,lq);cout<<dec(z.maxval-z.root)<<' '<<z.z.c<<' '<<z.z.g<<' '<<z.z.r<<'\n';}return 0;}
 auto picks=S.picks();vector<pair<vector<int>,int>>qs;for(int w:{2,3,4})qs.push_back({{},w});for(int x:picks)for(int w:{0,2,3})qs.push_back({{x},w});vector<tuple<I,int,int>> ps;for(int i=0;i<(int)picks.size();i++)for(int j=i+1;j<(int)picks.size();j++)ps.emplace_back(-(S.margin[picks[i]]+S.margin[picks[j]]),picks[i],picks[j]);sort(ps.begin(),ps.end());if(ps.size()>6)ps.resize(6);for(auto [v,x,y]:ps)for(int w:{0,2})qs.push_back({{x,y},w});
 ofstream o(op+".tsv"),out(op+".words");o<<"qid\tm\tw\tx\ty\tprice_num\tprice_den\topt_minus_root\ttrue_upper\tnodes\ttrans\tC\tG\tR\tB\troot\tscore\n"<<setprecision(18);int id=0;for(auto [F,w]:qs){for(auto [lp,lq]:vector<pair<int,int>>{{1,1},{105,100},{160,100}}){auto r=S.solve(F,w,lp,lq);Z ub=r.maxval-r.root+Z(500000)*S.X*(lp-lq)*(S.g.B-S.base.c);o<<id<<'\t'<<F.size()<<'\t'<<w<<'\t'<<(F.size()?F[0]+1:0)<<'\t'<<(F.size()>1?F[1]+1:0)<<'\t'<<lp<<'\t'<<lq<<'\t'<<dec(r.maxval-r.root)<<'\t'<<dec(ub)<<'\t'<<r.nodes<<'\t'<<r.tr<<'\t'<<r.z.c<<'\t'<<r.z.g<<'\t'<<r.z.r<<'\t'<<S.g.B<<'\t'<<S.g.score(S.base)<<'\t'<<S.g.score(r.z)<<'\n';out<<id<<' '<<lp;for(int x:r.order)out<<' '<<x+1;out<<'\n';if(r.z.c<=S.g.B)break;}id++;}return 0;}
