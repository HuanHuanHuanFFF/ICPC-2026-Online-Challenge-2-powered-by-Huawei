// Topology-only exact short (<=4) named CF motif, old positions are 0-based. Only the old cyclic adjacency count is optimized.
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <vector>
using namespace std;
struct Shape {int type, head, tail, lo, hi, turns;};
struct Run {int l,r; vector<Shape> opts;};
struct G {
 int n,m,k,b,internal=0;vector<int>w,where,chosen,code,best;vector<Run> runs;
 G(int n_,vector<int>w_):n(n_),m(n_-int(w_.size())),k(int(w_.size())),w(w_),where(n,-1),code(m+1,-1),best(m+1,n+9){
  assert(k>=1&&k<=4&&m>=0);vector<int>is(n,0);for(int u:w){assert(0<=u&&u<n&&!is[u]);is[u]=1;}for(int j=1;j<k;j++)internal+=w[j]==w[j-1]+1;
  for(int j=0;j<n;){if(is[j]){++j;continue;}int z=j;while(j<n&&!is[j])where[j++]=int(runs.size());int a=j-z; Run R{z,j-1,{{0,0,0,0,0,0},{1,1,1,a,a,0}}};
   if(a>=2){R.opts.push_back({2,1,0,1,a-1,1});R.opts.push_back({3,0,1,1,a-1,1});}
   if(a>=3){R.opts.push_back({4,1,1,2,a-1,2});R.opts.push_back({5,0,0,1,a-2,2});}runs.push_back(R);
  }b=int(runs.size());chosen.resize(b);assert(b<=k+1);
 }
 int at(int p) const {if(p<0||p>=n||where[p]<0)return -1;auto &R=runs[where[p]];const auto &s=R.opts[chosen[where[p]]];if(p==R.l)return s.head;assert(p==R.r);return s.tail;}
 void visit(int j,int lo,int hi,int keep,int pat){
  if(j<b){auto &R=runs[j];for(int a=0;a<(int)R.opts.size();a++){const auto&s=R.opts[a];chosen[j]=a;visit(j+1,lo+s.lo,hi+s.hi,keep+(R.r-R.l)-s.turns,pat*6+a);}return;}
  int f=w.front(),l=w.back();int lterms=(at(0)==1)+(at(f-1)==1),rterms=(at(l+1)==0)+(at(n-1)==0);
  bool clogL=f>0&&where[0]>=0&&runs[where[0]].r==f-1&&runs[where[0]].opts[chosen[where[0]]].type==1;
  bool clogR=l+1<n&&where[n-1]>=0&&runs[where[n-1]].l==l+1&&runs[where[n-1]].opts[chosen[where[n-1]]].type==0;
  for(int t=lo;t<=hi;t++){int z=internal+keep+(t?lterms:int(f==0))+(t<m?rterms:int(l==n-1))-(clogL&&t>f)-(clogR&&m-t>n-1-l);int d=n+1-z; if(d<best[t]){best[t]=d;code[t]=pat;}}
 }
 int unrestricted(){
  // Sentinel index n, its successor is 0, its predecessor is n-1. Break exactly conflicts inside requested word.
  vector<int> succ(n+1);for(int j=0;j<=n;j++)succ[j]=(j+1)%(n+1);vector<int> bad(n+1);
  for(int j=1;j<k;j++){int a=w[j-1],b=w[j];if(succ[a]!=b){bad[a]=1;bad[(b+n)%(n+1)]=1;}}
  int c=accumulate(bad.begin(),bad.end(),0);for(int j=0;j<=n;j++)if(bad[j])succ[j]=-1;for(int j=1;j<k;j++)succ[w[j-1]]=w[j];
  vector<int> used(n+1);int v=w[0],h=0;while(v!=-1&&!used[v]){used[v]=1;h++;v=succ[v];}
  assert(v==-1||v==w[0]);return c+(v!=-1&&h<n+1);
 }
 int cuts(const vector<int>&q)const{int c=0,prev=n;for(int v:q){c+=(prev+1)%(n+1)!=v;prev=v;}c+=(prev+1)%(n+1)!=n;return c;}
 vector<int> witness(int t){
  assert(t>=0&&t<=m&&code[t]>=0);int z=code[t];vector<int> q(b),cnt(b);for(int j=b-1;j>=0;j--){q[j]=z%6;z/=6;}int spare=t;
  for(int j=0;j<b;j++){assert(q[j]<(int)runs[j].opts.size());cnt[j]=runs[j].opts[q[j]].lo;spare-=cnt[j];}assert(spare>=0);
  for(int j=0;j<b;j++){int g=min(spare,runs[j].opts[q[j]].hi-cnt[j]);cnt[j]+=g;spare-=g;}assert(!spare);
  vector<vector<int>> seg[2];
  for(int j=0;j<b;j++){
   auto &R=runs[j];int type=R.opts[q[j]].type,a=R.r-R.l+1,h=cnt[j];vector<int> col;
   auto push=[&](int c,int count){for(int s=0;s<count;s++)col.push_back(c);};
   switch(type){case 0:push(0,a);break;case 1:push(1,a);break;case 2:push(1,h);push(0,a-h);break;case 3:push(0,a-h);push(1,h);break;case 4:push(1,1);push(0,a-h);push(1,h-1);break;case 5:push(0,1);push(1,h);push(0,a-h-1);break;}
   assert((int)col.size()==a&&accumulate(col.begin(),col.end(),0)==h);
   for(int i=0;i<a;i++){int c=col[i];if(i==0||col[i-1]!=c)seg[c].push_back({});seg[c].back().push_back(R.l+i);}
  }
  auto arrange=[&](int c,int begin,int end){auto &A=seg[c];vector<int> v;int i0=-1,i1=-1;
   for(int i=0;i<(int)A.size();i++){if(A[i].front()==begin)i0=i;if(A[i].back()==end)i1=i;}
   auto add=[&](int i){if(i>=0)v.insert(v.end(),A[i].begin(),A[i].end());};
   add(i0);for(int i=0;i<(int)A.size();i++)if(i!=i0&&i!=i1)add(i);if(i1!=i0)add(i1);return v;
  };
  vector<int> out=arrange(1,0,w[0]-1);assert((int)out.size()==t);out.insert(out.end(),w.begin(),w.end());auto tail=arrange(0,w.back()+1,n-1);out.insert(out.end(),tail.begin(),tail.end());
  assert((int)out.size()==n&&cuts(out)==best[t]);return out;
 }
};
int main(){
 int n,h;if(scanf("%d%d",&n,&h)!=2)return 2;for(int id=0;id<h;id++){int k,t;assert(scanf("%d%d",&k,&t)==2);vector<int>w(k);for(int&i:w)assert(scanf("%d",&i)==1);G g(n,w);g.visit(0,0,0,0,0);int u=g.unrestricted();assert(*min_element(g.best.begin(),g.best.end())==u);assert(*max_element(g.best.begin(),g.best.end())<=u+3);printf("T %d %d",id,u);for(int x:g.best)printf(" %d",x);puts("");
  if(t==-2){for(int s=0;s<=n-k;s++)g.witness(s);}else if(t>=0){auto q=g.witness(t);printf("W %d %d",id,t);for(int x:q)printf(" %d",x);puts("");}
 }
}
