#include "../../geometry/fee-conditioned-blocks/native_problem.hpp"
#include <bitset>
#include <set>
#include <tuple>
#include <cassert>
#include <map>
using namespace std;using ll=long long;using BB=bitset<505>;const ll LOW=-(1LL<<62);
struct Point{int n=0;long long cpu=0,off=0,geo=0,aff=0;long double best=-1,prior=-1;Raw z;vector<int>word;};
struct Node{int l=0,last[2]={-1,-1};ll oR=0,pR=0,delta=0,affine=0;BB right{};long double key=0;};
struct Model{Graph g;int n;vector<int>old,ix,w,e;vector<ll>Om,Pm;ll X,ow,pw,c0,inner;
 vector<array<vector<ll>,2>> suffix;BB anc[505],fw,bw,mark;vector<int>needL,needR;Raw rt;
 Model(istream&f,istream&s):g(f),n(g.n),old(n),ix(n){for(int j=0;j<n;j++){s>>old[j];--old[j];ix[old[j]]=j;}rt=g.literal(old);assert(rt.ok&&rt.c<=g.B);X=g.Q+rt.g;for(int x:old)for(int y:g.in[x])anc[x]|=anc[y],anc[x].set(y);}
 ll arc(int i,int j)const{return i<0||j<0?0:500000LL*g.G[i*n+j]-X*g.R[i*n+j];}
 ll first(int s,int x)const{return s?arc(w.back(),x):0;}
 bool init(vector<int>W){w=W;e.clear();fw.reset();bw.reset();mark.reset();ow=pw=inner=0;
  for(int j=0;j<(int)w.size();j++){int x=w[j];for(int y=0;y<j;y++)if(anc[w[y]][x])return false;if(mark[x])return false;fw|=anc[x];mark.set(x);ow+=g.o[x];pw+=g.p[x];if(j)inner+=arc(w[j-1],x);}
  for(int x:old)if(!mark[x]){e.push_back(x);if((anc[x]&mark).any())bw.set(x);}fw&=~mark;if((fw&bw).any())return false;int m=e.size();Om.assign(m+1,0);Pm.assign(m+1,0);needL.assign(m+1,0);needR.assign(m+1,0);for(int t=0;t<m;t++){Om[t+1]=Om[t]+g.o[e[t]];Pm[t+1]=Pm[t]+g.p[e[t]];}
  for(int t=m-1;t>=0;t--){needL[t]=needL[t+1]+fw[e[t]];needR[t]=needR[t+1]+bw[e[t]];}auto a=w;a.insert(a.end(),e.begin(),e.end());c0=g.literal(a).c;return true;}
 void bellman(){int m=e.size();suffix.assign(m+1,{});for(int t=1;t<=m;t++)for(int s=0;s<2;s++)suffix[t][s].resize(t+1,LOW);
  if(!m)return;
  for(int t=m;t>0;t--)for(int s=0;s<2;s++)for(int jj=0;jj<t;jj++){int j=jj?e[jj-1]:-1,active=e[t-1];
   if(t==m){suffix[t][s][jj]=arc(s?j:active,w.front());continue;}int y=e[t];ll stay=arc(active,y)+suffix[t+1][s][jj],change=(j<0?first(!s,y):arc(j,y))+suffix[t+1][!s][t];suffix[t][s][jj]=max(stay,change);}
 }
 ll relax(){int m=e.size();if(!m)return inner;return inner+max(first(0,e[0])+suffix[1][0][0],first(1,e[0])+suffix[1][1][0]);}
 Point search(int h,int Bm,bool future,bool dedup){
  Point r;r.prior=g.score(rt);int m=e.size(),k=w.size();if(h<0||h>m)return r;for(int j=0;j<k;j++)if(h+j<g.lo[w[j]]||h+j>g.hi[w[j]])return r;
  vector<Node> curr(1),nxt;Node&start=curr[0];start.affine=inner;vector<int>occ(m+1);for(int t=0;t<m;t++){int x=e[t];nxt.clear();for(auto const&u:curr)for(int s=0;s<2;s++){
   int newl=u.l+(s==0),nl=h-newl,remaining=m-t-1;if(nl<needL[t+1]||nl>remaining-needR[t+1]||(s==0?(bw[x]||(anc[x]&u.right).any()):fw[x]))continue;
   int pos=s?h+k+t-u.l:u.l;if(pos<g.lo[x]||pos>g.hi[x])continue;
   Node v=u;v.l=newl;v.affine+=u.last[s]<0?first(s,x):arc(e[u.last[s]],x);v.last[s]=t;
   if(s){v.right.set(x);v.oR+=g.o[x];v.pR+=g.p[x];}else v.delta+=ll(g.o[x])*(pw+v.pR)-ll(g.p[x])*(ow+v.oR);
   ll extra=(Om[t+1+nl]-Om[t+1])*(pw+v.pR)-(Pm[t+1+nl]-Pm[t+1])*(ow+v.oR);
   ll as=future?suffix[t+1][s][1+v.last[!s]]:0;
   v.key=(v.affine+as)-(long double)(v.delta+extra)*(X*500000.L/g.B);nxt.push_back(v);r.cpu++;
  }
  if(nxt.empty())return r;
  if((int)nxt.size()>Bm){r.off+=(int)nxt.size()-Bm;stable_sort(nxt.begin(),nxt.end(),[](auto const&a,auto const&b){return a.key>b.key;});curr.clear();if(dedup){fill(occ.begin(),occ.end(),0);set<tuple<int,int,int>> seen;vector<int>take;
   for(int i=0;i<(int)nxt.size()&&int(curr.size())<Bm;i++){auto&v=nxt[i];if(occ[v.l]>=max(3,Bm/5)||!seen.emplace(v.l,v.last[0],v.last[1]).second)continue;curr.push_back(v);occ[v.l]++;take.push_back(i);}
   int i=0;for(auto&v:nxt){if(int(curr.size())>=Bm)break;if(!binary_search(take.begin(),take.end(),i++))curr.push_back(v);}
  }else curr.assign(nxt.begin(),nxt.begin()+Bm);
  }else curr.swap(nxt);}
  for(auto&v:curr){if(v.l!=h)continue;vector<int>a;for(int x:e)if(!v.right[x])a.push_back(x);a.insert(a.end(),w.begin(),w.end());for(int x:e)if(v.right[x])a.push_back(x);
   auto z=g.literal(a);assert(z.ok&&z.c==c0+v.delta);assert(v.affine+arc(v.last[0]<0?-1:e[v.last[0]],w.front())==500000LL*z.g-X*z.r);r.geo++;if(z.c>g.B)continue;r.aff++;long double score=g.score(z);if(score>r.best){r.best=score;r.z=z;r.word=a;}}
  return r;
 }
 vector<pair<int,int>> targets(bool absent,int K){vector<pair<int,int>>z;if(!absent){for(int j=0;j<K;j++){int i=(j+1)*(n-1)/(K+1);z.emplace_back(old[i],old[i+1]);}return z;}
  vector<tuple<ll,int,int>>rank;for(int i=0;i<n;i++)for(int j=0;j<n;j++){if(i==j||ix[j]==ix[i]+1||anc[i][j]||max(g.lo[i],g.lo[j]-1)>min(g.hi[i],g.hi[j]-1))continue;
   ll cost=2*arc(i,j)-arc(i,ix[i]+1<n?old[ix[i]+1]:-1)-arc(ix[j]?old[ix[j]-1]:-1,j);rank.emplace_back(-cost,i,j);}
  sort(rank.begin(),rank.end());for(auto [c,i,j]:rank){if(init({i,j})){z.emplace_back(i,j);if((int)z.size()>=K)break;}}return z;}
};
int main(int c,char**v){if(c<4)return 2;ifstream f(v[1]),p(v[2]);Model M(f,p);string op=v[3];if(op=="--query"){int k,h;while(cin>>k>>h){vector<int>W(k);for(int&x:W){cin>>x;--x;}if(!M.init(W)){cout<<"0\n";continue;}M.bellman();auto r=M.search(h,1<<19,true,false);cout<<"1 "<<M.relax()<<" "<<r.geo<<" "<<r.aff<<" "<<r.z.c<<" "<<r.z.g<<" "<<r.z.r<<" "<<setprecision(17)<<r.best<<"\n";}return 0;}
 ofstream tab(op+".tsv"),words(op+".words");tab<<"absent\tu\tv\th\tsuffix\tcnt\tnodes\tdropped\tgeo\taff\troot\tscore\tC\tG\tR\n"<<setprecision(18);int Bm=c>4?atoi(v[4]):40,K=c>5?atoi(v[5]):12;
 for(bool ab:{false,true})for(auto [u,x]:M.targets(ab,K)){if(!M.init({u,x}))continue;M.bellman();set<int>hs;for(int a:{M.ix[u],M.ix[x]-1,(M.ix[u]+M.ix[x]-1)/2})hs.insert(clamp(a,0,M.n-2));for(int h:hs)for(bool suffix:{false,true}){auto r=M.search(h,Bm,suffix,true);tab<<ab<<'\t'<<u+1<<'\t'<<x+1<<'\t'<<h<<'\t'<<suffix<<'\t'<<Bm<<'\t'<<r.cpu<<'\t'<<r.off<<'\t'<<r.geo<<'\t'<<r.aff<<'\t'<<r.prior<<'\t'<<r.best<<'\t'<<r.z.c<<'\t'<<r.z.g<<'\t'<<r.z.r<<'\n';if(r.best>=0){words<<ab<<' '<<u+1<<' '<<x+1<<' '<<h<<' '<<suffix;for(int i:r.word)words<<' '<<i+1;words<<'\n';}}}
}
