#define main old_bands_main
#include "bands.cpp"
#undef main
struct Wg{int id;W u;I c,g,r;};
struct SD{
 Gate&g;int n;I zeroDebt=0,piv=0,tW=0,pairable=0,samePair=0,capOnly=0,sumPos=0,geo=0,paid=0,pos=0;array<I,6>needed{};I limit;bool capped=false;long double ratio=0,best=0;int ix=-1,iy=-1,iz=-1,topx=-1;array<int,4>tops{};vector<int>seen;
 SD(Gate&z,I m):g(z),n(z.n),limit(m),seen(z.m.size(),-1){}
 bool ok(int y,int z){auto&a=g.m[y];auto&b=g.m[z];if(!g.geo(a,b))return false;if((a.a<b.a&&b.a<a.b&&a.b<b.b)||(b.a<a.a&&a.a<b.b&&b.b<a.b))return false;return abs(a.a-b.a)!=1&&abs(a.a-b.b)!=1&&abs(a.b-b.a)!=1&&abs(a.b-b.b)!=1;}
 void run(){if(g.X<=0)throw runtime_error("positive X needed");for(int i=0;i<int(g.m.size());i++){auto&x=g.m[i];if(x.dir||x.t>0)continue;piv++;if(x.t==0){zeroDebt++;needed[5]++;continue;}array<vector<Wg>,4> b;array<W,4> cap{};W M=W(g.X)*500000*(I(abs(x.O))*g.mp+I(abs(x.P))*g.mo);
  for(int k=0;k<x.nc;k++){auto s=x.cuts[k];W bnd=-W(g.B)*g.singleEdge(s)+M+W(g.B)*((s.s?g.col[s.nw]:g.row[s.nw])-g.H[(s.k-1)*n+s.k]);
   for(auto&en:g.s1[g.oneKey(s)^1]){if(bnd+en.val<=0)break;int j=en.j;if(seen[j]==i)continue;seen[j]=i;auto&y=g.m[j];if(y.dir||y.t>0||!g.geo(x,y))continue;I c,gg,r,det;int t;g.joint(x,y,c,gg,r,t,det);if(t!=1)continue;W raw=g.tangent(c,gg,r);if(raw<=x.t||raw>0)continue;b[k].push_back({j,raw-x.t,c,gg,r});}
   sort(b[k].begin(),b[k].end(),[](auto&a,auto&z){return a.u!=z.u?a.u>z.u:a.id<z.id;});if(!b[k].empty())cap[k]=b[k][0].u;
  }
  W su=0;for(W u:cap)su+=u;long double f=(long double)su/(long double)(-x.t);if(f>ratio){ratio=f;topx=i;for(int k=0;k<4;k++)tops[k]=b[k].empty()?-1:b[k][0].id;}if(su>0)tW++;
  auto arr=cap;sort(arr.begin(),arr.end(),greater<W>());W v=x.t;int need=5;for(int k=0;k<4;k++){v+=arr[k];if(v>0){need=k+1;break;}}needed[need]++;pairable+=su>-x.t;
  for(int k=0;k<x.nc;k++)for(int l=k+1;l<x.nc;l++){auto sk=x.cuts[k],sl=x.cuts[l];if((sk.s?sk.k:sk.k-1)!=(sl.s?sl.k:sl.k-1)||b[k].empty()||b[l].empty())continue;samePair++;
   if(x.t+cap[k]+cap[l]<=0)continue;capOnly++;for(auto&a:b[k]){if(x.t+a.u+cap[l]<=0)break;for(auto&c:b[l]){if(x.t+a.u+c.u<=0)break;if(sumPos>=limit){capped=true;return;}sumPos++;if(!ok(a.id,c.id))continue;geo++;
    I dx=a.c+c.c-x.c,dg=a.g+c.g-x.g,dr=a.r+c.r-x.r;if(g.base.c+dx>g.B)continue;paid++;long double dv=g.gain(dx,dg,dr);if(dv>1e-12L){pos++;if(dv>best){best=dv;ix=i;iy=a.id;iz=c.id;}}
   }}
  }
 }}
 void dump(){cout<<setprecision(17)<<"{\"n\":"<<n<<",\"pivots\":"<<piv<<",\"zero_debt\":"<<zeroDebt<<",\"pivots_with_positive_marginal\":"<<tW<<",\"max_four_port_optimistic_fraction\":"<<ratio<<",\"four_port_bound_positive_pivots\":"<<pairable<<",\"least_independent_spokes_hist_1_2_3_4_impossible\":["<<needed[1]<<','<<needed[2]<<','<<needed[3]<<','<<needed[4]<<','<<needed[5]<<"],\"paired_seams_same_seat\":"<<samePair<<",\"same_seat_optimistic_positive_slots\":"<<capOnly<<",\"same_seat_positive_sum_tests\":"<<sumPos<<",\"geometry_positive_tangent\":"<<geo<<",\"paid_positive_tangent\":"<<paid<<",\"positive\":"<<pos<<",\"gain\":"<<best<<",\"truncated\":"<<(capped?"true":"false");
 if(topx>=0){cout<<",\"four_port_upper_noncombinable_witness\":{\"pivot\":"<<g.fmt(g.m[topx])<<",\"separate_mates\":[";for(int k=0;k<4;k++){if(k)cout<<',';if(tops[k]<0)cout<<"null";else cout<<g.fmt(g.m[tops[k]]);}cout<<"]}";}
 if(ix>=0){array<int,3> a={ix,iy,iz};cout<<",\"winner\":{\"moves\":["<<g.fmt(g.m[ix])<<','<<g.fmt(g.m[iy])<<','<<g.fmt(g.m[iz])<<"],\"states\":[";
  for(int b=0;b<8;b++){auto p=g.pi;for(int k=0;k<3;k++)if(b>>k&1)swap(p[g.m[a[k]].a],p[g.m[a[k]].b]);Raw v=g.f.literal(p);if(!v.ok)throw runtime_error("winner geometry");I dc=v.c-g.base.c,dg=v.g-g.base.g,dr=v.r-g.base.r;auto gain=g.gain(dc,dg,dr);if(b!=7&&g.tangent(dc,dg,dr)>0)throw runtime_error("projected tangent");if(b==7&&(v.c>g.B||fabsl(gain-best)>1e-12))throw runtime_error("gain mismatch");if(b)cout<<',';cout<<'['<<dc<<','<<dg<<','<<dr<<','<<int(v.c<=g.B)<<','<<gain<<']';}cout<<"]}";}
 cout<<"}\n";}
};
int main(int argc,char**argv){try{if(argc<3)return 2;ifstream src(argv[1]),out(argv[2]);Graph f(src);vector<int>p(f.n);for(auto&i:p){out>>i;i--;}if(!out)throw runtime_error("bad root");Gate b(f,p,1);SD s(b,2000000);s.run();s.dump();return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 1;}}
