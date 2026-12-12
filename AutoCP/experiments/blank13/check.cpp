// Independent exhaustive neighborhood check for tiny feasible instances.
#define TILE_LIB
#include "tile.cpp"

int seen=0,checked=0,proposals=0,tiled=0;
bool legal(Route &s){
 int pos[N]={};
 for(int i=1;i<=n;i++){
  int x=s.a[i];
  if(x<1||x>n||pos[x]||L[x]>i||R[x]<i)return false;
  pos[x]=i;
  for(int y:in[x])if(!pos[y])return false;
 }
 return true;
}
double value(Route &s){
 s.eval();
 return s.G-cur.G-.002*cur.G*(s.Z-cur.Z)-seam::beta*(s.c-cur.c);
}
void verify(int i){
 int nx=seam::gather<true>(i,n,n,seam::lefts);
 int ny=seam::gather<false>(i,n,n,seam::rights);
 double actual=0,brute=0;
 for(int x=0;x<nx;x++)for(int y=0;y<ny;y++){
  auto &a=seam::lefts[x];auto &b=seam::rights[y];
  Route s=cur;
  if(x)rotate(s.a+i-a.p+1,s.a+i-a.mid+1,s.a+i+1);
  if(y)rotate(s.a+i+1,s.a+i+b.mid+1,s.a+i+b.p+1);
  assert(legal(s));
  double z=value(s);
  double approx=a.z+b.z+braid::arc[a.x][b.x]-braid::arc[cur.a[i]][cur.a[i+1]];
  assert(abs(z-approx)<.001);
  actual=max(actual,z);
  checked++;
 }
 auto enumerate=[](int limit){
  vector<pair<int,int>> z{{0,0}};
  for(int p=2;p<=limit;p++)for(int k=1;k<p;k++)z.emplace_back(p,k);
  return z;
 };
 for(auto [a,u]:enumerate(i))for(auto [b,v]:enumerate(n-i)){
  Route s=cur;
  if(a)rotate(s.a+i-a+1,s.a+i-a+1+u,s.a+i+1);
  if(b)rotate(s.a+i+1,s.a+i+1+v,s.a+i+b+1);
  seen++;
  if(legal(s))brute=max(brute,value(s));
 }
 assert(abs(actual-brute)<.001);
}
void walk(Route &s,int i,int radius,double &opt){
 if(i==n+1){
  if(legal(s))opt=max(opt,value(s));
  tiled++;
  return;
 }
 walk(s,i+1,radius,opt);
 for(int r=i+1;r<=min(i+radius-1,n);r++)for(int j=i+1;j<=r;j++){
  rotate(s.a+i,s.a+j,s.a+r+1);
  walk(s,r+1,radius,opt);
  rotate(s.a+i,s.a+i+r-j+1,s.a+r+1);
 }
}
int main(){
 for(int z=0;z<32768;z++)seam::die[z]=-log(-log((z+.5)/32768.));
 for(int t=0;t<110;t++){
  n=4+rn(11);q=n*50;fixedCost=0;B=50000000000;
  cur=Route();
  bool free=t%3==0;
  for(int i=1;i<=n;i++){
   cur.a[i]=i;in[i].clear();out[i].clear();
   L[i]=free?1:1+rn(i);R[i]=free?n:i+rn(n-i+1);
   if(t%3==2&&rn(4)==1)L[i]=R[i]=i;
   o[i]=rn(50001);p[i]=1+rn(10000);
   for(int j=1;j<=n;j++)g[i][j]=100*rd(),risk[i][j]=rd();
  }
  if(!free)for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(rn(10)==0){
   in[j].push_back(i);out[i].push_back(j);
  }
  cur.eval();best=cur;seam::temperature=0;
  seam::reset();seam::prepare();
  for(int i=1;i<n;i++)verify(i);
  if(n<=10){
   Route s=cur;double opt=0;
   int radius=2+rn(7);
   walk(s,1,radius,opt);
   tile::solve<false>(0,n,radius);
   Route v=cur;cur=s;cur.eval();
   if(!legal(v)||abs(value(v)-opt)>=.01)
    cerr<<"tiling case "<<t<<" n="<<n<<" radius="<<radius<<" actual="<<value(v)<<" opt="<<opt<<'\n';
   assert(legal(v)&&abs(value(v)-opt)<.01);
   seam::reset();seam::prepare();
  }
  seam::temperature=17;
  for(int z=0;z<350;z++){
   seam::step();proposals++;
   assert(legal(cur));
   Route s=cur;s.eval();
   assert(s.c==cur.c&&abs(s.G-cur.G)<1.e-7&&abs(s.Z-cur.Z)<1.e-7);
   int so=0,sp=0;
   for(int k=1;k<=n;k++){
    int x=cur.a[k];so+=o[x];sp+=p[x];
    assert(seam::pos[x]==k&&seam::O[k]==so&&seam::P[k]==sp);
   }
  }
 }
 cout<<"PASS brute pairs "<<seen<<" reduced options "<<checked<<" tilings "<<tiled<<" seam proposals "<<proposals<<" applied "<<seam::moves<<'\n';
}
