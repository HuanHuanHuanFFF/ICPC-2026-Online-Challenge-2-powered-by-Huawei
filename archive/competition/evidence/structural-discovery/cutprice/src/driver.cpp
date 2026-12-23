#include "ConflictSeeds.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <ctime>
using namespace cutprice;
using namespace std;
static long long milli(string s){return llround(stod(s)*1000.0);}
static Graph readg(istream& in){
 int n;L length,B;in>>n>>length>>B;if(!in||n<1||n>500||B<1)throw runtime_error("bad header");Graph d(n);d.B=B;
 for(int i=1;i<=n;i++){string q;int extra;in>>q>>d.O[i]>>d.P[i]>>extra;d.Q+=milli(q);d.C0+=length*d.P[i]+L(extra)*d.O[i];}
 for(auto *v:{&d.S,&d.R})for(int x=1;x<=n;x++)for(int y=1;y<=n;y++){string z;in>>z;(*v)[x*(n+1)+y]=milli(z);}
 int m;in>>m;for(int i=0;i<m;i++){int u,v;in>>u>>v;d.arcs.emplace_back(u,v);}for(int i=1;i<=n;i++){in>>d.lo[i]>>d.hi[i];--d.lo[i];--d.hi[i];}
 if(!in)throw runtime_error("truncated graph");return d;
}
static Gate parseGate(const string&s){auto c=s.find(':');if(c==string::npos)throw runtime_error("use slot:id,id,...");Gate g;g.slot=stoi(s.substr(0,c));istringstream in(s.substr(c+1));string z;while(getline(in,z,','))g.w.push_back(stoi(z));return g;}
static string tag(const Gate&g){string s=to_string(g.slot)+":";for(size_t j=0;j<g.w.size();j++){if(j)s+=",";s+=to_string(g.w[j]);}return s;}
static void printord(const vector<int>&p){for(int i=0;i<(int)p.size();i++)cout<<(i?" ":"")<<p[i];cout<<'\n';}
int main(int argc,char**argv){try{
 if(argc<4)throw runtime_error("cutprice {route|search|smoke} instance.in root [options]");string mode=argv[1];ifstream fin(argv[2]),fr(argv[3]);auto d=readg(fin);vector<int>p(d.n);for(auto &x:p)fr>>x;
 if(!fr)throw runtime_error("truncated root");cout<<setprecision(17);cerr<<setprecision(17);Router rt(d,p);Planner pl(rt);Options o;
 if(mode=="route"){if(argc<8)throw runtime_error("route input root width pad maxBand slot:word [second]");o.width=stoi(argv[4]);o.pad=stoi(argv[5]);o.maxBand=stoi(argv[6]);o.keep=-1;
  vector<Gate>g;for(int i=7;i<argc;i++)g.push_back(parseGate(argv[i]));rt.route(g,o,[&](const Candidate&c){cout<<c.e.C<<' '<<c.e.G<<' '<<c.e.R<<' ';printord(c.p);});
  cerr<<"R "<<rt.stat.terminals<<' '<<rt.stat.feasible<<' '<<rt.stat.nodes<<' '<<rt.stat.rejectEmpty<<' '<<rt.stat.rejectHall<<' '<<rt.stat.rejectDomain<<' '<<rt.stat.rejectGate<<' '<<rt.stat.rejectArc<<' '<<rt.stat.rejectBand<<'\n';
 }else if(mode=="search"){
  if(argc<8)throw runtime_error("search input root seed attempts width compMode [prior pad band allRoutesPath cpuLimit]");RNG rng(stoull(argv[4]));int attempts=stoi(argv[5]);o.width=stoi(argv[6]);int cm=stoi(argv[7]),prior=argc>8?stoi(argv[8]):2;
  o.pad=argc>9?stoi(argv[9]):5;o.maxBand=argc>10?stoi(argv[10]):140;string ap=argc>11?argv[11]:"-";ofstream out;if(ap!="-")out.open(ap);double limit=argc>12?stod(argv[12]):1e10;
  if(prior>=3){if(argc<15)throw runtime_error("supply path missing for history prior");ifstream fs(argv[14]);if(!fs)throw runtime_error("could not open supply");pl.freq.assign(d.S.size(),0);pl.recent.assign(d.S.size(),0);int a,b,c,h,r;while(fs>>a>>b>>c>>h>>r){if(a<1||a>d.n||b<1||b>d.n||h<0||h>100)throw runtime_error("bad supply");pl.freq[a*(d.n+1)+b]=h;pl.recent[a*(d.n+1)+b]=(r!=0);}}
  clock_t begin=clock();double t0=0;auto seeds=pl.seeds(attempts,prior,max(2,o.maxBand-2*o.pad),rng);t0=(clock()-begin)/double(CLOCKS_PER_SEC);
  vector<int>best=p;double high=-1;cerr<<"BASE\t"<<rt.base.score<<'\t'<<rt.base.C<<'\t'<<rt.base.G<<'\t'<<rt.base.R<<'\t'<<t0<<"\n";
  int i=0;for(const auto&s:seeds){if((clock()-begin)/double(CLOCKS_PER_SEC)>limit)break;auto q=pl.companion(s,cm,rng,max(2,o.maxBand-2*o.pad));L count=rt.stat.nodes,ch=rt.stat.feasible;
   auto a=rt.route(q.gg,o);cerr<<"TRY\t"<<i<<'\t'<<tag(q.gg[0])<<'\t'<<(q.gg.size()>1?tag(q.gg[1]):"-")<<'\t'<<q.witness<<'\t'<<q.source<<'\t'<<int(q.kind)<<'\t'<<a.band<<'\t'<<rt.stat.nodes-count<<'\t'<<rt.stat.feasible-ch<<'\t'<<a.ok;
   if(a.ok){auto&e=a.best.e;cerr<<'\t'<<e.score<<'\t'<<e.C<<'\t'<<e.G<<'\t'<<e.R;if(e.score>high){high=e.score;best=a.best.p;}if(out){out<<i;for(int x:a.best.p)out<<' '<<x;out<<'\n';}}
   cerr<<"\n";++i;}
  cerr<<"END\t"<<high<<'\t'<<rt.stat.calls<<'\t'<<rt.stat.nodes<<'\t'<<rt.stat.terminals<<'\t'<<rt.stat.over<<'\t'<<rt.stat.feasible<<'\t'<<rt.stat.improving<<'\t'<<double(clock()-begin)/CLOCKS_PER_SEC<<"\n";printord(best);
 }else if(mode=="oracle"){
  if(argc<9)throw runtime_error("oracle input root width pad band knownTarget slot:word [second]");o.width=stoi(argv[4]);o.pad=stoi(argv[5]);o.maxBand=stoi(argv[6]);ifstream ft(argv[7]);vector<int> q(d.n);for(int &x:q)ft>>x;if(!ft)throw runtime_error("bad oracle target");
  vector<Gate>gg;for(int j=8;j<argc;j++)gg.push_back(parseGate(argv[j]));sort(gg.begin(),gg.end(),[](const auto&a,const auto&b){return a.slot<b.slot;});
  array<bitset<cutprice::N>,cutprice::K> bm;int h=0;for(int i=0;i<d.n;){if(h<int(gg.size())&&i==gg[h].slot){if(!equal(gg[h].w.begin(),gg[h].w.end(),q.begin()+i))throw runtime_error("oracle target does not carry gate");i+=gg[h++].w.size();}else{bm[h].set(q[i]);i++;}}
  int firstDrop=-1,rankLo=-1,rankHi=-1,levels=0;bool present=true;
  rt.trace=[&](int i,bool retained,const vector<Router::State>&states){if(!present&&!retained)return;const Router::State*hit=nullptr;for(const auto&z:states){bool good=true;for(int b=0;b<=int(gg.size());b++)if((z.bins[b]&~bm[b]).any()){good=false;break;}if(good){hit=&z;break;}}
   if(!retained&&hit){rankLo=1;rankHi=0;for(const auto&x:states){rankLo+=x.rank>hit->rank;rankHi+=x.rank>=hit->rank;}}
   if(retained){levels=i;if(!hit&&present){present=false;firstDrop=i;}}};
  auto a=rt.route(gg,o);cout<<"ORACLE "<<a.ok<<' '<<a.band<<' '<<rt.stat.nodes<<' '<<rt.stat.terminals<<' '<<rt.stat.feasible<<' '<<firstDrop<<' '<<rankLo<<' '<<rankHi<<' '<<levels<<' '<<(a.ok?a.best.e.score:-1)<<' '<<rt.base.score<<' '<<assess(d,q).score<<'\n';
 }else if(mode=="smoke"){
  RNG rng(1);int z=0;for(int x:p)for(int y:p)if(x!=y)for(int t=0;t<d.n-1;t++){
   auto h=pl.quick(x,y,t);vector<int>v;if(!pl.canonical({Gate{t,{x,y}}},v))throw runtime_error("canonical rejected pair");auto e=assess(d,v);
   if(h.c!=e.C||h.g!=e.G||h.r!=e.R||h.bade!=e.bade)throw runtime_error("quick exact disagreement "+to_string(x)+","+to_string(y)+","+to_string(t));++z;}
  cout<<"OK "<<z<<'\n';
 }else throw runtime_error("unknown mode");
 return 0;
 }catch(const exception&e){cerr<<"ERROR "<<e.what()<<'\n';return 2;}
}
