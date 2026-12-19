// Uses previously audited original-input loader/dominance relation; no third root needed for the core.
#define main star_source_main
#include "star_gate.cpp"
#undef main
#include <numeric>
struct MResult{int val=0,edges=0,height=0;bitset<N> keep;vector<vector<int>> chains;};
MResult mcalc(const vector<int>&ext,const int lo[],const int hi[]){
 vector<vector<int>> adj(n);MResult z;int left[N],right[N];fill(left,left+n,-1);fill(right,right+n,-1);
 int ht[N]{};for(int x:ext){ht[x]=max(1,ht[x]);for(int y:ext)if(lo[x]>hi[y]&&p(x,y)){adj[x].push_back(y);z.edges++;ht[y]=max(ht[y],1+ht[x]);}z.height=max(z.height,ht[x]);}
 for(int s:ext){bitset<N>seen;auto dfs=[&](auto&fn,int x)->bool{for(int y:adj[x])if(!seen[y]){seen.set(y);if(right[y]<0||fn(fn,right[y])){left[x]=y;right[y]=x;return true;}}return false;};z.val+=int(dfs(dfs,s));}
 bitset<N> zl,zr;vector<int>q;for(int x:ext)if(left[x]<0)q.push_back(x),zl.set(x);for(size_t t=0;t<q.size();++t){int x=q[t];for(int y:adj[x])if(left[x]!=y&&!zr[y]){zr.set(y);if(right[y]>=0&&!zl[right[y]]){zl.set(right[y]);q.push_back(right[y]);}}}
 z.keep=zl&~zr;assert((int)z.keep.count()==(int)ext.size()-z.val);
 for(int x:ext)if(right[x]<0){vector<int>chain;for(int y=x;y>=0;y=left[y])chain.push_back(y);z.chains.push_back(chain);}
 return z;
}
int main(int argc,char**argv){if(argc<4)return 2;ifstream f(argv[1]),old1(argv[2]),old2(argv[3]);if(!f||!old1||!old2)return 2;setup(f,old1,old2);bool witness=argc>=5;int k;
 while(cin>>k){if(k<1||k>n)return 3;vector<vector<int>>W(k);vector<int> marks,ext;bitset<N> mark;for(auto &ww:W){int z;cin>>z;if(z<1)return 3;for(int j=0;j<z;j++){int x;cin>>x;--x;if(x<0||x>=n||mark[x])return 3;ww.push_back(x);marks.push_back(x);mark.set(x);}}
 for(int j=0;j<n;j++)if(!mark[a[j]])ext.push_back(a[j]);
 bool imp=false;for(int i=0;i<(int)marks.size();i++)for(int j=0;j<i;j++)if(dag[marks[i]][marks[j]])imp=true;
 int lo[N]{},hi[N],gap[N]{};fill(hi,hi+n,k);int sum=0,mx=0;
 for(int j=0;j<k;j++){int li[N]{},ri[N];fill(ri,ri+n,1);for(int y:ext){for(int x:W[j]){if(dag[x][y]){li[y]=1;lo[y]=max(lo[y],j+1);}if(dag[y][x]){ri[y]=0;hi[y]=min(hi[y],j);}}if(lo[y]>hi[y])imp=true;}auto w=mcalc(ext,li,ri);mx=max(mx,w.val);sum+=w.val;}
 if(imp){cout<<"-1\n";continue;}
 auto z=mcalc(ext,lo,hi);if(mx>z.val)return 4;
 vector<int>order;for(int y:ext){gap[y]=lo[y];for(int x:ext){if(pa[x]>=pa[y])break;if(dag[x][y]||(z.keep[x]&&z.keep[y]&&p(x,y)))gap[y]=max(gap[y],gap[x]);}assert(gap[y]<=hi[y]);}
 for(int j=0;j<=k;j++){for(int x:ext)if(gap[x]==j)order.push_back(x);if(j<k)for(int x:W[j])order.push_back(x);}
 int rr[N];for(int pos=0;pos<n;pos++)rr[order[pos]]=pos;int dateok=1;for(int x=0;x<n;x++){dateok&=(l[x]<=rr[x]&&rr[x]<=h[x]);for(int y=0;y<n;y++)if(dag[x][y]||(z.keep[x]&&z.keep[y]&&p(x,y)))assert(rr[x]<rr[y]);}
 cout<<z.val<<' '<<z.edges<<' '<<z.height<<' '<<mx<<' '<<sum<<' '<<dateok;if(witness){cout<<" T";for(int x:ext)if(z.keep[x])cout<<' '<<x+1;cout<<" W";for(int x:order)cout<<' '<<x+1;cout<<" H";for(auto&ch:z.chains)if(ch.size()>1){cout<<" ;";for(auto x:ch)cout<<' '<<x+1;}}cout<<'\n';}
 return 0;}
