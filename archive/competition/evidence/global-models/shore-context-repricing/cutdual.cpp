#define main physical_shore_cli
#include "shores.cpp"
#undef main
using ZZ=__int128;const ZZ NINF=-(ZZ(1)<<123);
string dec(ZZ a){bool neg=a<0;if(neg)a=-a;string r;do{r+=char('0'+a%10);a/=10;}while(a);if(neg)r+='-';reverse(r.begin(),r.end());return r;}
struct Price{ll c=0;vector<array<ll,2>>u;int d=0;Price(int n=0):u(n){}void add(Price const&b){d+=b.d;c+=b.c;for(int i=0;i<(int)u.size();i++)for(int s=0;s<2;s++)u[i][s]+=b.u[i][s];}};
struct Ret{ZZ ub=NINF;BB mask;int l=-1;};
struct Dual:Model{
 using Model::Model;vector<int> tag;int h;
 bool filters(int hh){int m=e.size(),k=w.size();h=hh;if(h<0||h>m)return false;for(int j=0;j<k;j++)if(h+j<g.lo[w[j]]||h+j>g.hi[w[j]])return false;tag.assign(m,-1);
  for(int t=0;t<m;t++){int x=e[t];bool L=!bw[x]&&max(g.lo[x],max(0,t-(m-h)))<=min(g.hi[x],min(t,h-1));bool R=!fw[x]&&max(g.lo[x],h+k+max(0,t-h))<=min(g.hi[x],h+k+min(t,m-h-1));if(!L&&!R)return false;if(!L)tag[t]=1;if(!R)tag[t]=0;}
  BB nL,nR;for(int t=0;t<m;t++)if(tag[t]==0){nL|=anc[e[t]];nL.set(e[t]);}for(int t=0;t<m;t++)if(tag[t]==1)nR.set(e[t]);else if((anc[e[t]]&nR).any())nR.set(e[t]);
  if((nL&nR).any())return false;for(int t=0;t<m;t++)if(nL[e[t]])tag[t]=0;else if(nR[e[t]])tag[t]=1;return count(tag.begin(),tag.end(),0)<=h&&count(tag.begin(),tag.end(),1)<=m-h;
 }
 Price price(BB r){int m=e.size();Price p(m);p.d=2;p.c=p.d*c0;
  for(int t=0;t<m;t++){int y=e[t];p.u[t][0]+=2*(ll(g.o[y])*pw-ll(g.p[y])*ow);
   for(int i=0;i<t;i++){int x=e[i];if(anc[y][x])continue;ll z=ll(g.o[y])*g.p[x]-ll(g.o[x])*g.p[y];
    if(tag[i]>=0){if(tag[i])p.u[t][0]+=2*z;continue;}if(tag[t]>=0){if(!tag[t])p.u[i][1]+=2*z;continue;}
    if(z>=0){int a=r[i]==r[t]?1:(r[i]?2:0);p.u[i][1]+=a*z;p.u[t][1]-=a*z;}
    else{int a=r[i]==!r[t]?1:r[i]?0:2;p.u[i][1]+=a*z;p.u[t][0]+=(2-a)*z;}
   }}return p;
 }
 ll originalcost(BB r){vector<int>a;for(int i=0;i<(int)e.size();i++)if(!r[i])a.push_back(e[i]);a.insert(a.end(),w.begin(),w.end());for(int i=0;i<(int)e.size();i++)if(r[i])a.push_back(e[i]);return g.literal(a).c;}
 Ret optimize(Price const&p,ZZ toll){
  int m=e.size();ll A=500000LL*X;ZZ AB=ZZ(p.d)*g.B;ZZ fixed=AB*(inner-(500000LL*rt.g-X*rt.r))-ZZ(A)*(p.c-p.d*rt.c)-toll*h;Ret q;
  if(!m){q.ub=fixed;q.l=0;return q;}vector<vector<array<unsigned char,2>>>opt(m+1);vector<array<ZZ,2>>next(m+1),cur(m+1);
  for(int t=m;t>=1;t--){opt[t].resize(t);int active=e[t-1];for(int jj=0;jj<t;jj++){int j=jj?e[jj-1]:-1;
    for(int s=0;s<2;s++){if(t==m){cur[jj][s]=AB*arc(s?j:active,w.front());continue;}int y=e[t];ZZ stay=NINF,change=NINF;
     if(tag[t]<0||tag[t]==s)stay=AB*arc(active,y)-ZZ(A)*p.u[t][s]+(s?0:toll)+next[jj][s];
     if(tag[t]<0||tag[t]!=s)change=AB*(j<0?first(!s,y):arc(j,y))-ZZ(A)*p.u[t][!s]+(s?toll:0)+next[t][!s];
     opt[t][jj][s]=change>stay;cur[jj][s]=max(stay,change);
    }}swap(cur,next);}
  ZZ ss[2]={NINF,NINF};for(int s=0;s<2;s++)if(tag[0]<0||tag[0]==s)ss[s]=AB*first(s,e[0])-ZZ(A)*p.u[0][s]+(s?0:toll)+next[0][s];
  int s=ss[1]>ss[0];q.ub=ss[s]+fixed;int jj=0;q.mask[0]=s;for(int t=1;t<m;t++){if(opt[t][jj][s]){s=!s;jj=t;}q.mask[t]=s;}q.l=m-q.mask.count();return q;
 }
 pair<Ret,ZZ> optimize_phase(Price const&p,int steps){Ret q=optimize(p,0),best=q;ZZ bt=0;if(q.l==h||steps<1)return {best,bt};
  int sign=q.l<h?1:-1;ZZ lo=0,hi=ZZ(p.d)*g.B*(X+1000000LL)*100; // units are scaled arc-tag tariffs
  for(int it=1;it<=steps;it++){ZZ md=it==1?hi:(lo+hi)/2;auto a=optimize(p,md*sign);if(a.ub<best.ub){best=a;bt=md*sign;}if(a.l==h)break;if((a.l<h)==(sign==1))lo=md;else hi=md;}
  return {best,bt};
 }
 void run(int miter,int steps,ofstream* log=nullptr){int m=e.size();BB anchor;for(int i=0;i<m;i++)anchor[i]=tag[i]>=0?tag[i]:i>=h;Price mix(m);ZZ best=NINF;int den=0;
  for(int k=0;k<miter;k++){mix.add(price(anchor));auto [ret,toll]=optimize_phase(mix,steps);if(den==0||ret.ub*den<best*mix.d){best=ret.ub;den=mix.d;}
   if(log){vector<int>a;for(int i=0;i<m;i++)if(!ret.mask[i])a.push_back(e[i]);a.insert(a.end(),w.begin(),w.end());for(int i=0;i<m;i++)if(ret.mask[i])a.push_back(e[i]);Raw z=g.literal(a);
    (*log)<<w.front()+1<<'\t'<<w.back()+1<<'\t'<<h<<'\t'<<k<<'\t'<<count(tag.begin(),tag.end(),-1)<<'\t'<<mix.d<<'\t'<<dec(ret.ub)<<'\t'<<dec(toll)<<'\t'<<ret.l<<'\t'<<z.ok<<'\t'<<(z.c<=g.B)<<'\t'<<setprecision(16)<<(double)g.score(z)<<'\t'<<(double)g.score(rt)<<'\t';for(int i=0;i<m;i++)(*log)<<anchor[i];(*log)<<'\n';}
   if(ret.ub<=0||ret.mask==anchor)break;anchor=ret.mask;
  }if(!log)cout<<dec(best)<<" "<<den<<"\n";
 }
};
int main(int c,char**v){if(c<4)return 2;ifstream f(v[1]),p(v[2]);Dual M(f,p);string op=v[3];if(op=="--query"){int k,h;while(cin>>k>>h){vector<int>w(k);for(int&x:w){cin>>x;x--;}if(!M.init(w)||!M.filters(h)){cout<<"none\n";continue;}M.run(3,4);}return 0;}
 ofstream t(op);t<<"u\tv\th\titeration\tfree\tden\tupper\ttoll\tactual_h\tcandidate_geo\tcandidate_budget\tcandidate_score\troot\tanchor_right_mask\n";for(bool absent:{false,true})for(auto [u,x]:M.targets(absent,4)){M.init({u,x});for(int h:set<int>{M.ix[u],M.ix[x]-1,(M.ix[u]+M.ix[x]-1)/2})if(M.filters(h))M.run(5,5,&t);}return 0;}
