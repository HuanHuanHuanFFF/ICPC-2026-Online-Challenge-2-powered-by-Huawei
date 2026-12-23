#define main bands_profile_main
#include "bands.cpp"
#undef main
struct Wing{int id;I c,g,r;W u;};
struct Triple{
 Gate&b;int n;I maxPairs;bool cap=false;vector<Wing>L,R;vector<int>seen;
 I piv=0,considered=0,pairsGeom=0,positiveWings=0,pairedWings=0,latent=0,negativeWitness=0,unknownDouble=0,pivU=0,windowPos=0,pp=0,paid=0,posit=0,tie=0,money=0,maxChecks=0;long double best=0,largestRatio=0; W bestT=0;bool upperPresent=false;
 int wi=-1,wj=-1,wk=-1;array<I,3>wDelta{};vector<array<int,3>>samples;vector<vector<int>>ep;
 Triple(Gate&z,I q):b(z),n(z.n),maxPairs(q),seen(z.m.size(),-1){}
 bool compatible(int j,int k)const{const auto&u=b.m[j];const auto&v=b.m[k];if(Gate::clash(u,v)||!b.geo(u,v))return false;
  if((u.a<v.a&&v.a<u.b&&u.b<v.b)||(v.a<u.a&&u.a<v.b&&v.b<u.b))return false;
  return abs(u.a-v.a)!=1&&abs(u.a-v.b)!=1&&abs(u.b-v.a)!=1&&abs(u.b-v.b)!=1;
 }
 void run(){
  if(b.X<=0)throw runtime_error("pure hinge tangent needs X>0");for(int i=0;i<int(b.m.size());i++){const auto&x=b.m[i];if(x.dir||x.t>0)continue;piv++;L.clear();R.clear();W capdet=W(b.X)*500000*(I(abs(x.O))*b.mp+I(abs(x.P))*b.mo);
   for(int ci=0;ci<x.nc;ci++){auto a=x.cuts[ci];int seat=a.s?a.k:a.k-1;auto&wing=seat==x.a?L:R;
    W bound=-W(b.B)*b.singleEdge(a)+capdet+W(b.B)*((a.s?b.col[a.nw]:b.row[a.nw])-b.H[(a.k-1)*n+a.k]);
    for(auto&m:b.s1[b.oneKey(a)^1]){if(bound+m.val<=0)break;int j=m.j;if(seen[j]==i)continue;seen[j]=i;const auto&y=b.m[j];if(y.dir||y.t>0||Gate::clash(x,y))continue;considered++;if(!b.geo(x,y))continue;
     int ct;I c,g,r,d;b.joint(x,y,c,g,r,ct,d);if(ct!=1)continue;pairsGeom++;W total=b.tangent(c,g,r);if(total>0||total<=x.t)continue;
     wing.push_back({j,c,g,r,total-x.t});positiveWings++;
    }
   }
   if(L.empty()||R.empty())continue;pairedWings++;
   auto cmp=[](const Wing&a,const Wing&b){return a.u!=b.u?a.u>b.u:a.id<b.id;};sort(L.begin(),L.end(),cmp);sort(R.begin(),R.end(),cmp);
   bool has=false;for(int j=0;j<min<int>(32,L.size())&&!has;j++)for(int k=0;k<min<int>(32,R.size())&&!has;k++)if(compatible(L[j].id,R[k].id)){has=true;latent++;if(samples.size()<3)samples.push_back({i,L[j].id,R[k].id});}
   if(!has&&(L.size()>32||R.size()>32))unknownDouble++;
   W up=x.t+L.front().u+R.front().u;long double ratio=(long double)(L.front().u+R.front().u)/(long double)(-x.t);largestRatio=max(largestRatio,ratio);if(!upperPresent||up>bestT){upperPresent=true;bestT=up;}
   if(up<=0){if(has)negativeWitness++;continue;}pivU++;
   for(const auto&y:L){if(x.t+y.u+R.front().u<=0)break;
    for(const auto&z:R){if(x.t+y.u+z.u<=0)break;if(windowPos>=maxPairs){cap=true;return;}windowPos++;if(!compatible(y.id,z.id))continue;pp++;
     I c=y.c+z.c-x.c,g=y.g+z.g-x.g,r=y.r+z.r-x.r;W net=b.tangent(c,g,r);if(net!=x.t+y.u+z.u||net<=0)throw runtime_error("tangent sum");
     if(b.base.c+c>b.B){money++;continue;}paid++;long double v=b.gain(c,g,r);if(v>1e-12L){posit++;if(v>best){best=v;wi=i;wj=y.id;wk=z.id;wDelta={c,g,r};}}else tie++;
    }
   }
  }
 }
 string detail(int i,int j,int k,bool check)const{
  auto&x=b.m[i];auto&y=b.m[j];auto&z=b.m[k];const Edit*all[]={&x,&y,&z};ostringstream o;o<<setprecision(18)<<"{\"moves\":["<<b.fmt(x)<<','<<b.fmt(y)<<','<<b.fmt(z)<<"],\"states\":[";
  I gc[8],gg[8],gr[8];long double ds[8];for(int v=0;v<8;v++){auto pi=b.pi;for(int t=0;t<3;t++)if(v>>t&1)swap(pi[all[t]->a],pi[all[t]->b]);auto val=b.f.literal(pi);if(!val.ok)throw runtime_error("native geometry");gc[v]=val.c-b.base.c;gg[v]=val.g-b.base.g;gr[v]=val.r-b.base.r;ds[v]=b.gain(gc[v],gg[v],gr[v]);if(v)o<<',';o<<'['<<gc[v]<<','<<gg[v]<<','<<gr[v]<<','<<int(val.c<=b.B)<<','<<ds[v]<<']';if(v!=7&&b.tangent(gc[v],gg[v],gr[v])>0)throw runtime_error("projected positive tangent");}
  if(gc[7]!=gc[3]+gc[5]-gc[1]||gg[7]!=gg[3]+gg[5]-gg[1]||gr[7]!=gr[3]+gr[5]-gr[1])throw runtime_error("native hinge interaction");
  if(check&&(gc[7]!=wDelta[0]||gg[7]!=wDelta[1]||gr[7]!=wDelta[2]||fabsl(ds[7]-best)>1e-12L))throw runtime_error("native winner agreement");o<<"]}";return o.str();
 }
 void dump(){
  cout<<setprecision(17)<<"{\"n\":"<<n<<",\"root\":"<<b.sc<<",\"C\":"<<b.base.c<<",\"B\":"<<b.B<<",\"X\":"<<b.X<<",\"eligible_unary_pivots\":"<<piv<<",\"partner_open_cut_candidates\":"<<considered<<",\"one_seam_pair_geometry\":"<<pairsGeom<<",\"positive_conditional_wings\":"<<positiveWings<<",\"pivots_both_sides\":"<<pairedWings<<",\"pivots_with_compatible_double_rebate\":"<<latent<<",\"32x32_no_witness_but_tail_unchecked\":"<<unknownDouble<<",\"compatible_but_even_unrestricted_top_sum_nonpositive\":"<<negativeWitness<<",\"pivots_with_positive_top_sum\":"<<pivU<<",\"positive_sum_pairs_before_cross_satellite_check\":"<<windowPos<<",\"geometry_valid_ternary_positive_tangent\":"<<pp<<",\"affordable_positive_tangent\":"<<paid<<",\"positive_tangent_budget_blocked\":"<<money<<",\"max_independent_rebate_fraction_of_pivot_debt\":"<<largestRatio<<",\"upper_exists\":"<<(upperPresent?"true":"false")<<",\"max_optimistic_log_temporal_gain\":"<<((long double)bestT/(500000.L*b.X*b.B))<<",\"true_positive\":"<<posit<<",\"gain\":"<<best<<",\"truncated\":"<<(cap?"true":"false");
  if(wi>=0)cout<<",\"winner\":"<<detail(wi,wj,wk,true);cout<<",\"rebate_examples\":[";for(int i=0;i<int(samples.size());i++){if(i)cout<<',';auto a=samples[i];cout<<detail(a[0],a[1],a[2],false);}cout<<"]}\n";
 }
};
int main(int argc,char**argv){try{if(argc<3)return 2;ifstream in(argv[1]),r(argv[2]);Graph f(in);vector<int>p(f.n);for(auto&x:p){r>>x;--x;}if(!r)throw runtime_error("bad start");Gate g(f,p,1);Triple t(g,argc>3?stoll(argv[3]):2000000);t.run();t.dump();return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 1;}}
