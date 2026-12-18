#pragma once
#include <bits/stdc++.h>
namespace tb {
using std::vector;using i64=long long; constexpr int MAXN=504;constexpr double neg=-1e100,eps=1e-12;
struct Arc { int s=0,r=0; };
struct Job {int o=0,p=0,l=1,r=1;vector<int>pre,suc;};
struct Meter {bool legal=false; i64 c=0,g=0,r=0;double val=neg,score=0;};
struct Graph {
 int n=0,m=0,Q=0; i64 C0=0,B=1; vector<Job> j;vector<Arc> e;vector<std::bitset<MAXN>> anc,desc;vector<int>top;
 const Arc& arc(int x,int y) const {return e[(size_t)x*(n+1)+y];}
 bool possible(int x,int y) const {
  if(x==y||!x||!y||anc[x][y]||std::max(j[x].l,j[y].l-1)>std::min(j[x].r,j[y].r-1))return false;
  return !desc[x][y] || (desc[x]&anc[y]).none();
 }
 void close() {
  int k=n;anc.assign(k+1,{});desc.assign(k+1,{});top.clear(); vector<int>d(k+1);
  for(int x=1;x<=k;x++)if((d[x]=j[x].pre.size())==0)top.push_back(x);
  for(int a=0;a<(int)top.size();a++){int x=top[a];j[x].l=std::max(j[x].l,1+(int)anc[x].count());
   for(int y:j[x].suc){anc[y]|=anc[x];anc[y][x]=1;j[y].l=std::max(j[y].l,j[x].l+1);if(!--d[y])top.push_back(y);}}
  if((int)top.size()!=k)throw std::runtime_error("DAG cycle");
  for(int a=k-1;a>=0;a--){int x=top[a];j[x].r=std::min(j[x].r,k-(int)desc[x].count());
   for(int y:j[x].pre){desc[y]|=desc[x];desc[y][x]=1;j[y].r=std::min(j[y].r,j[x].r-1);}}
 }
 Meter assess(const vector<int>&p)const{
  Meter z;if((int)p.size()!=n+1)return z;vector<int>pos(n+1);i64 o=0;z.c=C0;z.g=Q;
  for(int i=1;i<=n;i++){int x=p[i];if(x<1||x>n||pos[x]||j[x].l>i||j[x].r<i)return z;
   for(int y:j[x].pre)if(!pos[y])return z;
   pos[x]=i;z.c+=o*j[x].p;o+=j[x].o;z.g+=arc(p[i-1],x).s;z.r+=arc(p[i-1],x).r;}
  if(z.c>B)return z;z.legal=true;z.val=(z.g?std::log(double(z.g)):-1e10)-double(z.c)/B-z.r*.000002;
  const double den=double(Q)+100000.*(n-1);
  z.score=100.*(den?z.g/den:1.)*std::exp(-(double)z.c/B-.000002*z.r);return z;
 }
 static int milli(const std::string&s){size_t k=s.find('.');int x=0;
  for(char c:s.substr(0,k)){if(c<'0'||c>'9')throw std::invalid_argument("number");x=10*x+c-'0';}
  int f=0,b=100;if(k!=s.npos)for(size_t i=k+1;i<s.size();i++){if((s[i]<'0'||s[i]>'9')||!b)throw std::invalid_argument("fraction");f+=(s[i]-'0')*b;b/=10;}
  return 1000*x+f;}
 static Graph read(std::istream&in){
  Graph z;int L;in>>z.n>>L>>z.B;int n=z.n;if(n<1||n>=MAXN||z.B<=0)throw std::invalid_argument("header");
  z.j.resize(n+1);z.e.resize((n+1)*(n+1));std::string q;
  for(int x=1;x<=n;x++){int v;in>>q>>z.j[x].o>>z.j[x].p>>v;z.Q+=milli(q);z.C0+=i64(L)*z.j[x].p+i64(v)*z.j[x].o;}
  for(int kind=0;kind<2;kind++)for(int x=1;x<=n;x++)for(int y=1;y<=n;y++){in>>q;int v=milli(q);auto &w=z.e[x*(n+1)+y];(kind?w.r:w.s)=v;}
  in>>z.m;for(int i=0;i<z.m;i++){int a,b;in>>a>>b;if(a<1||b<1||a>n||b>n)throw std::invalid_argument("edge");z.j[a].suc.push_back(b);z.j[b].pre.push_back(a);}
  for(int x=1;x<=n;x++)in>>z.j[x].l>>z.j[x].r;if(!in)throw std::invalid_argument("truncated");
  z.close();return z;
 }
};
struct Root{
 vector<int>w,pos,suc,pred;vector<i64>O,P;
 Root(){} Root(const Graph&d,const vector<int>&r):w(r),pos(d.n+1),suc(d.n+1),pred(d.n+1),O(d.n+1),P(d.n+1){
  if((int)r.size()!=d.n+1||r[0])throw std::invalid_argument("0 sentinel root");
  for(int q=1;q<=d.n;q++){int x=r[q];if(x<=0||x>d.n||pos[x])throw std::invalid_argument("word");pos[x]=q;suc[r[q-1]]=x;pred[x]=r[q-1];O[q]=O[q-1]+d.j[x].o;P[q]=P[q-1]+d.j[x].p;}
  pred[0]=r.back();}
};
}
