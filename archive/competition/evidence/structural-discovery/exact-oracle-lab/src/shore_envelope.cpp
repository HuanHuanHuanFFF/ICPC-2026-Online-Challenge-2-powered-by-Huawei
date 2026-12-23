// Two one-sided scans; exact no-budget calendars on a fixed parent's stable shores for one requested word.
#include "NearestWord.hpp"
#include <cassert>
#include <fstream>
using namespace std;using namespace cfgeometry;
struct Outcome{int geo=0,hard=0,minj=-1,maxj=-1,bj=-1;T t{};double s=-1;bitset<N+1>hb;};
void dumphex(const bitset<N+1>&v,int m){const char*B="0123456789abcdef";for(int r=0;r<=m;r+=4){int h=0;for(int t=0;t<4&&r+t<=m;t++)h|=int(v[r+t])<<t;cout<<B[h];}}
int main(int narg,char**av){if(narg!=2)return 2;ios::sync_with_stdio(false);cin.tie(nullptr);Data d;d.read(cin);int n=d.n;ifstream fs(av[1]);int K,report;fs>>K>>report;vector<int>P(n);for(int&u:P)fs>>u;assert(d.structural(P)&&d.physical(P).c<=d.B);Frame f(d,P);NearestWord nw(f);
 for(int id=0;id<K;id++){int k;fs>>k;vector<int>w(k);for(int&i:w){fs>>i;i=f.pos[i];}if(!nw.prepare(w)){cout<<"N "<<id<<"\n";continue;}
  vector<char>E(n),L(n);vector<int>t(n,3),opt,rank(n,-1);int m=nw.m,ne=0,nl=0,e=0,l=0;bool ok=true;for(int i=0;i<n;i++){if(nw.role[i]==3||nw.role[i]==2)continue;int u=P[i];bool y=e>=d.v[u].l;if(nw.role[i]==1){ok&=y;e++;continue;}for(int x:d.pre[u])if(!nw.role[f.pos[x]]&&!E[f.pos[x]])y=false;E[i]=y;ne+=y;e+=y;}
  for(int i=n-1;i>=0;i--){if(nw.role[i]==3||nw.role[i]==1)continue;int u=P[i];bool y=l>=n-1-d.v[u].r;if(nw.role[i]==2){ok&=y;l++;continue;}for(int x:d.suc[u])if(!nw.role[f.pos[x]]&&!L[f.pos[x]])y=false;L[i]=y;nl+=y;l+=y;}
  if(report>1){cout<<"I "<<id<<" ";for(int r=0;r<m;r++){int i=nw.neut[r];cout<<int(E[i])+2*int(L[i]);}cout<<";\n";}
  int nF=0,nC=0,lastF=-1,firstC=m,r=0;for(int i=0;i<n;i++){int z=nw.role[i];if(z){t[i]=z;continue;}rank[i]=r;if(!E[i]&&!L[i])ok=false;if(!L[i]){t[i]=1;nF++;lastF=r;}else if(!E[i]){t[i]=2;nC++;firstC=min(firstC,r);}else{t[i]=0;opt.push_back(i);}r++;}int M=opt.size(),a0=nw.nl+nF,xmin=0,xmax=M,c0=0,o0=0;
  for(int i=0;i<n;i++){if(t[i]==1){int req=d.v[P[i]].l-c0;if(req>o0)ok=false;xmin=max(xmin,req);c0++;}else if(t[i]==0)o0++;}c0=0;o0=0;for(int i=n-1;i>=0;i--){if(t[i]==2){int req=n-1-d.v[P[i]].r-c0;if(req>o0)ok=false;xmax=min(xmax,M-req);c0++;}else if(t[i]==0)o0++;}for(int j=0;j<k;j++){auto&v=d.v[P[w[j]]];xmin=max(xmin,v.l-a0-j);xmax=min(xmax,v.r-a0-j);}ok&=xmin<=xmax;
  cout<<"X "<<id<<" "<<nw.nl<<" "<<m<<" "<<ne<<" "<<nl<<" "<<nF<<" "<<nC<<" "<<M<<" "<<(ok?xmin:-1)<<" "<<(ok?xmax:-1)<<"\n";
  vector<Outcome>V(6);if(ok){vector<int>pe(n),pl(n),fe(n),fl(n);vector<ll>EO(n+1),EP(n+1),LO(n+1),LP(n+1);int ep=-1,lp=-1;for(int i=0;i<n;i++){pe[i]=ep;pl[i]=lp;EO[i+1]=EO[i];EP[i+1]=EP[i];LO[i+1]=LO[i];LP[i+1]=LP[i];if(t[i]==1){ep=i;EO[i+1]+=d.v[P[i]].o;EP[i+1]+=d.v[P[i]].p;}else if(t[i]==2){lp=i;LO[i+1]+=d.v[P[i]].o;LP[i+1]+=d.v[P[i]].p;}}ep=lp=-1;for(int i=n-1;i>=0;i--){fe[i]=ep;fl[i]=lp;if(t[i]==1)ep=i;else if(t[i]==2)lp=i;}
   auto make=[&](int h){vector<int>Q,Z;int orank=0;for(int i=0;i<n;i++){if(t[i]==3)continue;bool y=t[i]==1||(!t[i]&&orank<h);(y?Q:Z).push_back(P[i]);orank+=!t[i];}for(int i:w)Q.push_back(P[i]);Q.insert(Q.end(),Z.begin(),Z.end());return Q;};T sig=d.physical(make(0));auto link=[&](int a,int b){return a<0||b<0?GR{}:d.gr[P[a]][P[b]];};for(int h=0;h<=xmax;h++){int j=nF+h;
    if(h>=xmin){int rr=max(lastF,h?rank[opt[h-1]]:-1),ss=min(firstC,h<M?rank[opt[h]]:m),width=max({0,rr+1-j,j-ss});if(report>1){auto Q=make(h);auto zz=d.physical(Q);assert(d.structural(Q)&&zz.c==sig.c&&zz.g==sig.g&&zz.r==sig.r);cout<<"G "<<id<<" "<<j<<" "<<width<<" "<<sig.c<<" "<<sig.g<<" "<<sig.r<<"\n";}
     for(int b=0;b<=5;b++)if(b==5||width<=b){auto&s=V[b];s.geo++;if(s.minj<0)s.minj=j;s.maxj=j;if(sig.c<=d.B){s.hard++;s.hb.set(j);double sc=d.score(sig);if(sc>s.s){s.s=sc;s.bj=j;s.t=sig;}}}}
    if(h==xmax)break;int u=opt[h],prev=h?opt[h-1]:-1,next=h+1<M?opt[h+1]:-1,left=max(prev,pe[u]),right=fe[u]<0?w.front():fe[u],was=pl[u]<0?w.back():pl[u],after=fl[u];if(after<0||next>=0&&next<after)after=next;auto&x=d.v[P[u]];sig.c+=x.o*(EP[n]-EP[u+1]+nw.pWord+LP[u])-x.p*(EO[n]-EO[u+1]+nw.oWord+LO[u]);sig.edge(link(was,after)-link(was,u)-link(u,after)+link(left,u)+link(u,right)-link(left,right));}
   for(int b=0;b<=5;b++)if(V[b].bj>=0){auto Q=make(V[b].bj-nF);auto v=d.physical(Q);auto s=V[b].t;assert(v.c==s.c&&v.g==s.g&&v.r==s.r&&d.structural(Q)&&s.c<=d.B);if(report){cout<<"P "<<id<<" "<<b;for(int a:Q)cout<<" "<<a;cout<<"\n";}}}
  for(int b=0;b<=5;b++){auto&s=V[b];assert(!s.geo||s.geo==1+s.maxj-s.minj);cout<<"S "<<id<<" "<<b<<" "<<s.geo<<" "<<s.hard<<" "<<s.minj<<" "<<s.maxj<<" "<<s.bj<<" "<<s.t.c<<" "<<s.t.g<<" "<<s.t.r<<" ";dumphex(s.hb,m);cout<<"\n";}}
}
