// Input arcs are exactly the positive-capacity arcs of one optimum residual network.
// counted[v] must be 0 or 1 (including zero for source, sink and auxiliaries).
namespace MinCutFace104 {
enum class Status { found, impossible, cap, inconsistent };
struct Result {
 Status status=Status::inconsistent;
 std::vector<char> sourceSide;
 int minCount=0,maxCount=0,heavy=0;
 uint64_t branches=0;
};
inline Result find(const std::vector<std::vector<int>>& adj,
                   const std::vector<char>& counted,int s,int t,int goal,int capHeavy=22){
 Result res;
 const int n=adj.size();if(n<2||int(counted.size())!=n||s==t||s<0||t<0||s>=n||t>=n)return res;
 std::vector<std::vector<int>> back(n);
 for(int a=0;a<n;++a){if(counted[a]!=0&&counted[a]!=1)return res;for(int b:adj[a]){if(b<0||b>=n)return res;back[b].push_back(a);}}
 std::vector<char> seen(n); std::vector<int> order;
 for(int a=0;a<n;++a)if(!seen[a]){
  std::vector<std::pair<int,size_t>> st{{a,0}};seen[a]=1;
  while(!st.empty()){
   auto&[x,i]=st.back();if(i==adj[x].size()){order.push_back(x);st.pop_back();continue;}
   int y=adj[x][i++];if(!seen[y])seen[y]=1,st.emplace_back(y,0);
  }
 }
 std::vector<int> comp(n,-1);int k=0;
 for(auto i=order.rbegin();i!=order.rend();++i)if(comp[*i]<0){
  std::vector<int> q{*i};comp[*i]=k;
  for(size_t j=0;j<q.size();++j)for(int y:back[q[j]])if(comp[y]<0)comp[y]=k,q.push_back(y);
  ++k;
 }
 std::vector<std::vector<int>> go(k),rev(k);
 std::vector<int> mass(k),deg(k);std::vector<int8_t> state(k,-1);
 for(int a=0;a<n;++a){
  mass[comp[a]]+=counted[a];
  for(int b:adj[a])if(comp[a]!=comp[b]){go[comp[a]].push_back(comp[b]);rev[comp[b]].push_back(comp[a]);++deg[comp[b]];}
 }
 auto pin=[&](int a,int8_t v,std::vector<int>& changed)->bool{
  if(state[a]>=0)return state[a]==v;
  size_t start=changed.size();state[a]=v;changed.push_back(a);
  for(size_t i=start;i<changed.size();++i){
   int x=changed[i];
   for(int y:(v?go[x]:rev[x])){
    if(state[y]>=0&&state[y]!=v)return false;
    if(state[y]<0)state[y]=v,changed.push_back(y);
   }
  }
  return true;
 };
 std::vector<int> forced;
 if(!pin(comp[s],1,forced)||!pin(comp[t],0,forced))return res;
 std::vector<int> topo,heavy;
 for(int i=0;i<k;++i){
  if(!deg[i])topo.push_back(i);
  if(state[i]==1)res.minCount+=mass[i];
  if(state[i]!=0)res.maxCount+=mass[i];
  if(state[i]<0&&mass[i]>=2)heavy.push_back(i);
 }
 for(size_t j=0;j<topo.size();++j)for(int y:go[topo[j]])if(!--deg[y])topo.push_back(y);
 if(int(topo.size())!=k)return res;
 res.heavy=heavy.size();
 if(goal<res.minCount||goal>res.maxCount){res.status=Status::impossible;return res;}
 if(res.heavy>capHeavy){res.status=Status::cap;return res;}
 auto dfs=[&](auto self,int pos)->bool{
  ++res.branches;
  int lo=0,hi=0;
  for(int i=0;i<k;++i){if(state[i]==1)lo+=mass[i];if(state[i]!=0)hi+=mass[i];}
  if(goal<lo||goal>hi)return false;
  while(pos<int(heavy.size())&&state[heavy[pos]]>=0)++pos;
  if(pos==int(heavy.size())){
   std::vector<int8_t> use=state;
   for(auto j=topo.rbegin();j!=topo.rend()&&lo<goal;++j)if(use[*j]<0){
    use[*j]=1;lo+=mass[*j];
   }
   if(lo!=goal)return false;
   res.sourceSide.resize(n);
   for(int i=0;i<n;++i)res.sourceSide[i]=use[comp[i]]==1;
   return true;
  }
  for(int v=0;v<2;++v){
   std::vector<int> changed;bool ok=pin(heavy[pos],v,changed);
   if(ok&&self(self,pos+1))return true;
   for(int i:changed)state[i]=-1;
  }
  return false;
 };
 res.status=dfs(dfs,0)?Status::found:Status::impossible;
 return res;
}
}
