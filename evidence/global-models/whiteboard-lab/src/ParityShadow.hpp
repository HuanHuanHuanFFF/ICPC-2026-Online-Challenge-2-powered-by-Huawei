#pragma once
#include "Word.hpp"
namespace cfgeometry{
struct ParityShadow{
 using Wide=__int128_t;using V=std::vector<int>;using W2=std::array<Wide,2>;
 struct Body{int u,v,slot;ll dc;bool two()const{return u!=v;}int N()const{return 1+two();}int f(int s)const{return s?v:u;}int l(int s)const{return s?u:v;}};
 const Data&d;V P;std::vector<Body>b;std::vector<std::array<std::array<GR,2>,2>>z;T source;ll cmax=0,cmin=0;int m=0;
 static std::string fmt(Wide v){if(v==0)return"0";bool neg=v<0;if(neg)v=-v;std::string s;while(v){s.push_back('0'+int(v%10));v/=10;}if(neg)s.push_back('-');std::reverse(s.begin(),s.end());return s;}
 struct Max{V word,used;T sig;Wide gap=0;int ties=0;};
 ParityShadow(const Data&data,const V&root,int p):d(data),P(root){if(!d.structural(P))throw std::logic_error("root invalid");source=d.physical(P);if(source.c>d.B)throw std::logic_error("root over budget");cmin=cmax=source.c;
 for(int i=0;i<d.n;){int u=P[i];if((i&1)==p&&i+1<d.n){int v=P[i+1];auto x=d.v[u],y=d.v[v];if(x.l<=i+1&&i+1<=x.r&&y.l<=i&&i<=y.r&&std::find(d.suc[u].begin(),d.suc[u].end(),v)==d.suc[u].end()){ll f=y.o*x.p-x.o*y.p;b.push_back({u,v,i,f});cmin+=std::min<ll>(0,f);cmax+=std::max<ll>(0,f);m++;i+=2;continue;}}b.push_back({u,u,i,0});i++;}
 z.resize(b.size());for(int i=0;i<int(b.size());i++)for(int a=0;a<(i?b[i-1].N():1);a++)for(int s=0;s<b[i].N();s++){int u=b[i].f(s),v=b[i].l(s);GR h{d.v[u].quality,0};if(u!=v){h.g+=d.v[v].quality;h=h+d.gr[u][v];}if(i)h=h+d.gr[b[i-1].l(a)][u];z[i][a][s]=h;}}
 Wide linear(T a,int g)const{return Wide(500000)*d.B*a.g-Wide(500000)*g*a.c-Wide(d.B)*g*a.r;}
 Max check(T ref)const{if(ref.g<=0||ref.c>d.B)throw std::logic_error("invalid tangent reference");constexpr Wide BAD=-(Wide(1)<<119);W2 prev{0,BAD};std::array<int,2>num{1,0};int prevN=1;
 std::vector<std::array<int,2>>parent(b.size());for(int i=0;i<int(b.size());i++){W2 nxt{BAD,BAD};std::array<int,2>cnt{0,0};for(int s=0;s<b[i].N();s++)for(int a=0;a<prevN;a++){auto h=z[i][a][s];Wide t=prev[a]+linear({b[i].dc*s,h.g,h.r},ref.g);if(t>nxt[s]){nxt[s]=t;cnt[s]=num[a];parent[i][s]=a;}else if(t==nxt[s])cnt[s]=std::min(2,cnt[s]+num[a]);}num=cnt;prev=nxt;prevN=b[i].N();}
 int s=prev[1]>prev[0];Max out;out.ties=num[s];if(prev[0]==prev[1])out.ties=std::min(2,num[0]+num[1]);out.gap=prev[s]-Wide(500000)*ref.g*source.c-linear(ref,ref.g);out.word=P;for(int i=int(b.size())-1;i>=0;i--){if(s){auto j=b[i].slot;std::swap(out.word[j],out.word[j+1]);out.used.push_back(j);}s=parent[i][s];}
 std::reverse(out.used.begin(),out.used.end());out.sig=d.physical(out.word);if(!d.structural(out.word)||out.gap!=linear(out.sig,ref.g)-linear(ref,ref.g)||out.gap<0)throw std::logic_error("physical tangent witness mismatch");return out;}
 long double bound(T ref,Wide gap)const{long double s=d.score(ref),lg=(long double)gap/(500000.L*d.B*ref.g);return std::min<long double>(100-s,s*expm1l(lg));}
};}
