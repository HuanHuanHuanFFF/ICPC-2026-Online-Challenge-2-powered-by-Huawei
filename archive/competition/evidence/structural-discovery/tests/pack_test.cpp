#include "../src/ProbeInstance.hpp"
using namespace ownedprobe;
int main(){std::mt19937 r(2211717);ll words=0,leg=0;for(int z=0;z<2000;z++){
 Input d;d.n=3+r()%17;auto n=d.n;d.B=15470+r()%78000;d.Cbase=r()%300;
 d.Q=200+r()%90;d.O.resize(n+1);d.P.resize(n+1);d.lo.resize(n+1);d.hi.resize(n+1);d.S.resize((n+1)*(n+1));d.R=d.S;
 vector<int> a(n);std::iota(a.begin(),a.end(),1);std::shuffle(a.begin(),a.end(),r);
 for(int i=0;i<n;++i){int x=a[i];d.O[x]=r()%272;d.P[x]=1+r()%24;d.lo[x]=1+r()%(i+1);d.hi[x]=i+1+r()%(n-i);
 for(int j=0;j<n;++j){int y=a[j];d.S[x*(n+1)+y]=r()%100001;d.R[x*(n+1)+y]=r()%1001;if(i<j&&r()%12==0)d.arcs.push_back({x,y});}}
 vector<int> cut(1,a.back());for(int i=0;i<n-1;i++)if(r()%2)cut.push_back(a[i]);std::sort(cut.begin(),cut.end());vector<int> rows=cut;rows.push_back(0);Packed p(d,a,cut);
 vector<int> c(n+1),v(n+1),q(n);c[0]=a[0];for(int i=0;i<n;++i)c[a[i]]=i+1==n?0:a[i+1];
 for(int rep=0;rep<80;++rep){v=c;if(rep){vector<int> y=rows;std::shuffle(y.begin(),y.end(),r);for(int i=0;i<(int)y.size();++i)v[rows[i]]=c[y[i]];}
  auto z=p.check([&](int x){return v[x];});int h=0,x=v[0];while(x){q[h++]=x;x=v[x];}auto u=h==n?full(d,q):Value{1};
  if(!z.reason!=!u.reason||!z.reason&&(z.c!=u.c||z.g!=u.g||z.e!=u.e))abort();++words;leg+=!z.reason;}
 }std::cout<<words<<" partial/full words; "<<leg<<" exact legal tuples, zero acceptance or C/G/R deviations.\n";}
