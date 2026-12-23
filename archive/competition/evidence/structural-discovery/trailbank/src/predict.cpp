#include "benchutil.hpp"
using namespace tb;
template<int K>void run(const Graph &d,const Prefix &p,int cap){
 trailhist::Collector<K>b;double st=(double)std::clock()/CLOCKS_PER_SEC;p.fill(b);double hist=(double)std::clock()/CLOCKS_PER_SEC-st;
 Root r(d,p.inc.back());PriceTable t(d,r);double pc=(double)std::clock()/CLOCKS_PER_SEC-st-hist;
 std::cout<<"x,method,rank,y,tot,episodes,last,loc,latest,rawvalue\n";
 for(int x=1;x<=d.n;x++){auto all=rankRow(t,b,x,cap);for(int i=0;i<NM;i++){int k=0;for(const auto&q:all[i]){
  auto h=b.get(x,q.y);std::cout<<x<<','<<name(i)<<','<<(++k)<<','<<q.y<<','<<(h?h->tot:0)<<','<<(h?h->ep:0)<<','<<(h?h->last:0)<<','<<(h?h->loc:0)<<','<<(b.lastword[x]==q.y)<<','<<std::setprecision(11)<<q.value<<'\n';}}}
 std::cerr<<"{\"n\":"<<d.n<<",\"K\":"<<K<<",\"sample_count\":"<<p.t.size()<<",\"protect\":\"prefix-only\",\"history_cpu\":"<<hist<<",\"price_cpu\":"<<pc<<",\"rank_and_csv_cpu\":"<<double(std::clock())/CLOCKS_PER_SEC-st-hist-pc<<"}\n";
}
int main(int argc,char**argv){if(argc!=5){std::cerr<<"Requires graph.in chronological-prefix.binary cap K(12 or 500)\n";return 2;}
 std::ios_base::sync_with_stdio(false);std::ifstream f(argv[1]);Graph d=Graph::read(f);Prefix p(d.n,argv[2]);int cap=std::stoi(argv[3]),K=std::stoi(argv[4]);
 if(cap<1||cap>32)throw std::invalid_argument("cap");if(K==12)run<12>(d,p,cap);else if(K==500)run<500>(d,p,cap);else return 3;
}
