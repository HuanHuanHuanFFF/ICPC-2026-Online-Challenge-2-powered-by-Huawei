// Build in this directory. Usage: cover_clock input parentA parentB. stdin: start k (word IDs).
#define main star_source_main
#include "star_gate.cpp"
#undef main
void get_extent(const vector<int>&w, vector<int>&after, vector<int>&before){
 for(int x=0;x<n;++x)if(!inw[x]){bool aa=false,bb=false;for(auto y:w){aa|=dag[y][x];bb|=dag[x][y];} if(aa)after.push_back(x);if(bb)before.push_back(x);}
}
int main(int argc,char**argv){if(argc<4)return 2;ifstream f(argv[1]),g(argv[2]),e(argv[3]);if(!f||!g||!e)return 2;setup(f,g,e);
 int s,k;while(cin>>s>>k){if(k<1||k>5)return 3;vector<int>w(k);for(int &x:w){cin>>x;--x;if(x<0||x>=n||inw[x])return 3;inw[x]=true;}
  vector<int>A,B;get_extent(w,A,B);bool impossible=false;for(int x:A)if(find(B.begin(),B.end(),x)!=B.end())impossible=true;
  for(int i=0;i<k;i++)for(int j=0;j<i;j++)if(dag[w[i]][w[j]])impossible=true;
  vector<vector<int>> adj(n);int links=0;for(int x:A)for(int y:B)if(p(x,y))adj[x].push_back(y),links++;
  int owner[N],mate[N];fill(owner,owner+n,-1);fill(mate,mate+n,-1);int nu=0;for(int a:A){bitset<N>seen;
   auto dfs=[&](auto &self,int x)->bool{for(int y:adj[x])if(!seen[y]){seen[y]=true;if(owner[y]<0||self(self,owner[y])){mate[x]=y;owner[y]=x;return true;}}return false;};
   nu+=dfs(dfs,a);}
  bitset<N>za,zb;vector<int>q;for(int a:A)if(mate[a]<0){za[a]=true;q.push_back(a);}
  for(size_t t=0;t<q.size();++t){int x=q[t];for(int y:adj[x])if(mate[x]!=y&&!zb[y]){zb[y]=true;if(owner[y]>=0&&!za[owner[y]]){za[owner[y]]=true;q.push_back(owner[y]);}}}
  vector<int>cover;for(int x:A)if(!za[x])cover.push_back(x);for(int x:B)if(zb[x])cover.push_back(x);assert((int)cover.size()==nu);
  int lo=0,hi=n-k;for(int j=0;j<k;j++){lo=max(lo,l[w[j]]-j);hi=min(hi,h[w[j]]-j);}int nearest=-1,calls=0,full=(1<<k)-1;
  if(!impossible&&!nu){for(int dist=0;dist<=n&&nearest<0;dist++){for(int test:{s-dist,s+dist}){if(test<lo||test>hi)continue;++calls;if(feasible(test,w,full)){nearest=test;break;}if(dist==0)break;}}}
  cout<<impossible<<' '<<links<<' '<<nu<<' '<<nearest<<' '<<calls;for(int x:cover)cout<<' '<<x+1;cout<<'\n';for(int x:w)inw[x]=false;
 }
 return 0;
}
