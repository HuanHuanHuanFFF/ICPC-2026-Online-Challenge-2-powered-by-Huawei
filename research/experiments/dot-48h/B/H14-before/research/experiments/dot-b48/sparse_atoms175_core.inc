namespace sparseAtomsB{
using I=__int128;
constexpr i64 Scale=1LL<<29,INF=1LL<<61;
constexpr int Total=25000, Per=9000, Links=200000;
struct Ideal{
 bitset<M> have;u64 key;
 int O,P,deg,offset,count;
 i64 rest;
};
struct Transition{unsigned short job,next;};
struct Group{vector<int> a;vector<Ideal> states;vector<Transition> arc;int O,P;};
vector<Group> parts;int rows=0,links=0,mode=0,used=0,depth=0,floorHit=0,beamStates=0,endCaps=0;
int owner[M],loc[M];bitset<M> need[M],opt[M],due[M],overdue[M],zero;
i64 cross0,initialMin;double seconds=0.;
u64 key(int x){u64 v=u64(x)+0x9e3779b97f4a7c15ULL;v=(v^(v>>30))*0xbf58476d1ce4e5b9ULL;v=(v^(v>>27))*0x94d049bb133111ebULL;return v^(v>>31);}
bool make(vector<int> a,double stop){
 Group g;g.a=move(a);g.O=g.P=0;
 for(int x:g.a){g.O+=o[x];g.P+=p[x];}
 bitset<M> gp[M];
 for(int x:g.a)for(int y:g.a)if(reach[y][x])gp[x].set(y);
 unordered_multimap<u64,int> found;
 g.states.push_back({{},0,0,0,0,0,0,INF});found.emplace(0,0);rows++;
 for(int i=0;i<int(g.states.size());i++){
  if((i&15)==0&&elapsed()>=stop)return false;
  Ideal base=g.states[i];g.states[i].offset=g.arc.size();
  for(int x:g.a)if(!base.have[x]&&(gp[x]&~base.have).none()){
   u64 v=base.key^key(x);auto m=base.have;m.set(x);int j=-1;
   auto range=found.equal_range(v);
   for(auto it=range.first;it!=range.second;it++)if(g.states[it->second].have==m){j=it->second;break;}
   if(j<0){
    if(g.states.size()>=Per||rows>=Total)return false;
    j=g.states.size();found.emplace(v,j);rows++;
    g.states.push_back({m,v,base.O+o[x],base.P+p[x],base.deg+1,0,0,INF});
   }
   if(++links>Links)return false;
   g.arc.push_back({(unsigned short)x,(unsigned short)j});g.states[i].count++;
  }
 }
 if(g.states.back().deg!=int(g.a.size()))return false;
 g.states.back().rest=0;
 for(int i=int(g.states.size())-2;i>=0;i--){
  auto &p=g.states[i];
  for(int t=p.offset;t<p.offset+p.count;t++){
   auto e=g.arc[t];p.rest=min(p.rest,i64(p.O)*::p[e.job]+g.states[e.next].rest);
  }
 }
 if(g.states.front().rest>=INF)return false;
 parts.push_back(move(g));return true;
}
