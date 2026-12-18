#pragma once
#include <bits/stdc++.h>
namespace ownedprobe{
using std::vector;using ll=long long;
struct Input{
 int n=0;ll L=0,B=0,Cbase=0;int Q=0;vector<int> O,P,lo,hi,S,R;vector<std::pair<int,int>> arcs;
 static int milli(const std::string& s){size_t dot=s.find('.');std::string a=s.substr(0,dot),b=dot==s.npos?"":s.substr(dot+1);if(b.size()>3)throw std::runtime_error("precision");while(b.size()<3)b+='0';return std::stoi(a)*1000+std::stoi(b);}
 void load(std::istream& f){if(!(f>>n>>L>>B)||n<1||n>500||B<1)throw std::runtime_error("header");int m;O.assign(n+1,0);P=lo=hi=O;S.assign((n+1)*(n+1),0);R=S;
 for(int i=1;i<=n;++i){std::string q;int v;f>>q>>O[i]>>P[i]>>v;Q+=milli(q);Cbase+=L*P[i]+1LL*v*O[i];}
 for(auto p:{&S,&R})for(int i=1;i<=n;++i)for(int j=1;j<=n;++j){std::string w;f>>w;(*p)[i*(n+1)+j]=milli(w);}
 f>>m;while(m--){int x,y;f>>x>>y;arcs.push_back({x,y});}for(int i=1;i<=n;++i)f>>lo[i]>>hi[i];if(!f)throw std::runtime_error("input");}
 int at(const vector<int>& table,int x,int y)const{return table[x*(n+1)+y];}
};
struct Value{int reason=0,g=0,e=0;ll c=0;double val(const Input&d)const{if(reason)return 0.;double den=d.Q+100000.*(d.n-1);return (den?100.*g/den:100.)*std::exp(-double(c)/d.B-.000002*e);}};
inline Value full(const Input&d,const vector<int>&a){Value v{};v.g=d.Q;v.c=d.Cbase;ll o=0;int prev=0;vector<int>pos(d.n+1);
 for(int j=0;j<d.n;++j){int x=a[j];if(x<1||x>d.n||pos[x]){v.reason=1;return v;}pos[x]=j+1;
 v.c+=o*d.P[x];o+=d.O[x];v.g+=d.at(d.S,prev,x);v.e+=d.at(d.R,prev,x);if(pos[x]<d.lo[x]||pos[x]>d.hi[x])v.reason=2;prev=x;}
 for(auto [x,y]:d.arcs)if(pos[x]>=pos[y])v.reason=3;if(v.c>d.B)v.reason=4;return v;}
struct Packed{
 const Input&d;const vector<int>&a;int k=0,interg=0,intere=0;ll interc=0;vector<int> head,row,tail,h,L,U,O,P,origin;vector<uint64_t> need;
 Packed(const Input&d,const vector<int>&a,const vector<int>& cut):d(d),a(a){
  int n=d.n;std::vector<bool> open(n+1);open[0]=open[a.back()]=true;for(int x:cut)open[x]=true;
  head.assign(n+1,-1);origin.assign(n+1,-1);int ch=-1,prev=0;interg=d.Q;interc=d.Cbase;
  for(int j=0;j<n;++j){int x=a[j];if(open[prev]){++ch;head[x]=ch;row.push_back(x);tail.push_back(x);h.push_back(0);L.push_back(1);U.push_back(n);O.push_back(0);P.push_back(0);need.push_back(0);}
   else{interg+=d.at(d.S,prev,x);intere+=d.at(d.R,prev,x);}
   origin[x]=ch;int off=h[ch]++;L[ch]=std::max(L[ch],d.lo[x]-off);U[ch]=std::min(U[ch],d.hi[x]-off);
   interc+=1LL*O[ch]*d.P[x];O[ch]+=d.O[x];P[ch]+=d.P[x];tail[ch]=x;prev=x;
  }k=ch+1;if(k>63)throw std::runtime_error("large pack not accepted");for(auto [x,y]:d.arcs){int u=origin[x],v=origin[y];if(u!=v)need[v]|=uint64_t(1)<<u;}
 }
 template<typename Next>Value check(Next next,int* order=nullptr)const{
  Value v{};v.g=interg;v.e=intere;v.c=interc;int x=0,place=1,how=0;ll o=0;uint64_t seen=0;
  for(;;){int y=next(x);if(!y)break;int u=head[y];if(u<0||((seen>>u)&1)){v.reason=1;return v;}
   if(order)order[how]=u;++how;
   if(place<L[u]||place>U[u]){v.reason=2;return v;}if(need[u]&~seen){v.reason=3;return v;}
   v.g+=d.at(d.S,x,y);v.e+=d.at(d.R,x,y);v.c+=o*P[u];o+=O[u];place+=h[u];seen|=uint64_t(1)<<u;x=tail[u];
  }if(how!=k){v.reason=1;return v;}if(v.c>d.B)v.reason=4;return v;
 }
};
}
