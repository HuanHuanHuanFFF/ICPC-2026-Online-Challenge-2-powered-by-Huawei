// Integer lift of any verified pair-orientation port certificate to actual seam times.
// Node n is the virtual boundary, indexed by a single time zero on both sides.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <ctime>
#include <numeric>
#include <vector>
#include <cstdint>
using namespace std;
using I=long long;
using J=__int128_t;
constexpr int N=503;
constexpr I Z=1000000000000LL,INF=1LL<<58;
int n,lo[N],hi[N],g[N][N],e[N][N],cap,rounds,passes,full;
unsigned char post[N][N],allowed[N][N];
I H,B,L[N][N],R[N][N],u[N],v[N],eta[N][N];
I fixedP[N][N],fixedQ[N][N],bestP[N][N],bestQ[N][N];
I alpha[N],beta[N];
int P[N][N],Q[N][N],z[N],clockprice[N];
I basejob[N],basetime[N],bestjob[N],besttime[N];
I total0,top;
struct Edge{int i,j,s,t;I slack;};
struct Cell{int cost,t;};
vector<Edge> arcs;
vector<Cell> labels;
vector<int> fwd[N],rev[N];
I table[N][N];
I floorq(J a,I b){
 J q=a/b-(a<0&&a%b);
 assert(-INF/8<q&&q<INF/8);
 return I(q);
}
struct Queue {
 int count[N],m,num[N];I sum[N],price[N];
 void reset(int size){
  m=size;
  fill(count,count+m+1,0);fill(sum,sum+m+1,0);
 }
 void step(int h,int sign){for(int k=h;k<=m;k+=k&-k)count[k]+=sign,sum[k]+=price[h]*sign;}
 I cheapest(int cnt)const{
  int h=0;I s=0;
  for(int z=256;z;z>>=1)if(h+z<=m&&count[h+z]<=cnt){
   h+=z;cnt-=count[h];s+=sum[h];
  }
  assert(!cnt);return s;
 }
} pool;
int righttime(int t){return t==n?0:t+1;}
#include "through.hpp"
void add(int i,int j,int s,I slack){
 if(s==(int)labels.size()&&slack==INF)return;
 int idx=arcs.size();
 arcs.push_back({i,j,s,(int)labels.size(),slack});
 if(s!=(int)labels.size())fwd[i].push_back(idx),rev[j].push_back(idx);
}
void build_arc(int i,int j,int pass){
 // h=1 means left of the seam, inclusive of its left endpoint.
 I c=0,raw=0,toll=eta[i][j];
 int a=i==n?0:lo[i],b=i==n?0:hi[i];
 if(j!=n)a=max(a,lo[j]-1),b=min(b,hi[j]-1);
 else a=max(a,n);
 int f=0,m=0;
 pair<I,int> any[N];
 for(int k=0;k<n;k++){
  I p=R[i][k]+L[j][k];
  bool before=j==n||k==i||post[k][i]||post[k][j];
  bool after=i==n||k==j||post[i][k]||post[j][k];
  if(before&&after)return;
  if(before){raw+=p+toll;c+=p;++f;if(k!=i)a=max(a,lo[k]+1);}
  else if(after){if(k!=j)b=min(b,hi[k]-2);}
  else any[++m]={p,k},raw+=min(0LL,p+toll);
 }
 if(a>b)return;
 raw-=max(toll*a,toll*b);
 I offset=I(e[i][j])*(Z/500000)+floorq(-J(g[i][j])*Z,H)-u[i]-v[j];
 I cheap=floorq(J(raw)*Z,B)+offset;
 assert(cheap>=0);
 int s=labels.size();
 if(pass>0)cheap-=alpha[i]+beta[j];
 if(cheap>=2LL*cap&&(!(full&1)||pass>0)){
  add(i,j,s,cheap);return;
 }
 sort(any+1,any+m+1);pool.reset(m);
 int inc[N]={},dec[N]={},left[N]={},bad[N]={},n1[N],n2[N];I pay[N]={};
 for(int h=1;h<=m;h++){
  auto [p,k]=any[h];pool.price[h]=p;
  int l=lo[k]+1,r=hi[k]-1;
  left[r]++;pay[r]+=p;
  if(l<r){
   n1[h]=inc[l];inc[l]=h;n2[h]=dec[r];dec[r]=h;
  }else if(l>r){bad[r]++;bad[l]--;}
 }
 int open=0,conflict=0;
 I omitted=INF;
 for(int t=0;t<=b;t++){
  f+=left[t];c+=pay[t];conflict+=bad[t];
  for(int h=inc[t];h;h=n1[h])pool.step(h,1),++open;
  for(int h=dec[t];h;h=n2[h])pool.step(h,-1),--open;
  if(t<a||conflict||t<f||t>f+open)continue;
  I sum=c+pool.cheapest(t-f);
  I x=floorq(J(sum)*Z,B)+offset-fixedP[i][t]-fixedQ[j][righttime(t)];
  assert(x>=0);
  if(x<2LL*cap){
   if(labels.size()>=16000000)throw 7;
   labels.push_back({int(x),t});
  }else omitted=min(omitted,x);
 }
 add(i,j,s,omitted);
}
void build(int pass){
 arcs.clear();labels.clear();
 for(int i=0;i<=n;i++){
  alpha[i]=*max_element(fixedP[i]+lo[i],fixedP[i]+hi[i]+1);
  beta[i]=*max_element(fixedQ[i]+lo[i],fixedQ[i]+hi[i]+1);
  fwd[i].clear();rev[i].clear();z[i]=clockprice[i]=0;
  fill(P[i],P[i]+n+1,0);fill(Q[i],Q[i]+n+1,0);
 }
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)if(allowed[i][j])build_arc(i,j,pass);
}
void work(int i){
 int a[N],b[N];
 fill(a+lo[i],a+hi[i]+1,cap);fill(b+lo[i],b+hi[i]+1,cap);
 for(int x:fwd[i]){
  auto r=arcs[x];
  for(int j=r.s;j<r.t;j++){
   auto [v,t]=labels[j];
   a[t]=min(a[t],v-Q[r.j][righttime(t)]);
  }
 }
 for(int x:rev[i]){
  auto r=arcs[x];
  for(int j=r.s;j<r.t;j++){
   auto [v,t]=labels[j];int s=righttime(t);
   b[s]=min(b[s],v-P[r.i][t]);
  }
 }
 int best=2*cap;
 for(int t=lo[i];t<=hi[i];t++)best=min(best,a[t]+b[t]-clockprice[t]);
 assert(best>=z[i]);z[i]=best;
 for(int t=lo[i];t<=hi[i];t++){
  int sum=best+clockprice[t];P[i][t]=(a[t]-b[t]+sum)/2;Q[i][t]=sum-P[i][t];
  assert(P[i][t]<=a[t]&&Q[i][t]<=b[t]&&min(P[i][t],Q[i][t])>=-cap);
 }
}
void byTime(int parity){
 static int a[N][N],b[N][N];int value[N];
 fill(value,value+n+1,2*cap);
 for(int i=0;i<n;i++)for(int t=lo[i];t<=hi[i];t++)a[i][t]=b[i][t]=cap;
 for(auto r:arcs)for(int k=r.s;k<r.t;k++){
  auto [v,t]=labels[k];int next=righttime(t);
  if(t&&t%2==parity)a[r.i][t]=min(a[r.i][t],v-Q[r.j][next]);
  if(next&&next%2==parity)b[r.j][next]=min(b[r.j][next],v-P[r.i][t]);
 }
 for(int i=0;i<n;i++)for(int t=lo[i];t<=hi[i];t++)if(t%2==parity)
    value[t]=min(value[t],a[i][t]+b[i][t]-z[i]);
 for(int t=1;t<=n;t++)if(t%2==parity){
  assert(value[t]>=clockprice[t]);clockprice[t]=value[t];
 }
 for(int i=0;i<n;i++)for(int t=lo[i];t<=hi[i];t++)if(t%2==parity){
  int sum=z[i]+clockprice[t];
  P[i][t]=(a[i][t]-b[i][t]+sum)/2;
  Q[i][t]=sum-P[i][t];
  assert(P[i][t]<=a[i][t]&&Q[i][t]<=b[i][t]&&min(P[i][t],Q[i][t])>=-cap);
 }
}
I assignment(bool first){
 for(int i=0;i<=n;i++)fill(table[i],table[i]+n+1,INF);
 for(auto r:arcs){
  I val=r.slack-(first?0:2LL*cap);
  for(int k=r.s;k<r.t;k++){
   auto [v,t]=labels[k];
   val=min(val,I(v)-out_price(r.i,t,r.j)-in_price(r.j,righttime(t),r.i));
  }
  assert(val>=0);table[r.i][r.j]=val;
 }
 I l[N]={},r[N]={};int owner[N]={},way[N]={};
 for(int i=1;i<=n+1;i++){
  int j=0;owner[0]=i;
  I best[N];fill(best,best+n+2,INF);bool used[N]={};
  do{
   used[j]=true;int k=owner[j],to=-1;I step=INF;
   for(int p=1;p<=n+1;p++)if(!used[p]){
    I w=table[k-1][p-1];
    if(w!=INF&&w-l[k]-r[p]<best[p])best[p]=w-l[k]-r[p],way[p]=j;
    if(best[p]<step)step=best[p],to=p;
   }
   assert(to>=0);
   for(int p=0;p<=n+1;p++)if(used[p])l[owner[p]]+=step,r[p]-=step;
   else if(best[p]!=INF)best[p]-=step;
   j=to;
  }while(owner[j]);
  while(j){int k=way[j];owner[j]=owner[k];j=k;}
 }
 I val=0;
 for(int i=0;i<=n;i++){
  for(int j=0;j<=n;j++)assert(table[i][j]>=l[i+1]+r[j+1]);
  assert(table[owner[i+1]-1][i]==l[owner[i+1]]+r[i+1]);
  alpha[i]=l[i+1];beta[i]=r[i+1];val+=alpha[i]+beta[i];
 }
 return val;
}
void save(){
 for(int i=0;i<=n;i++)bestjob[i]=basejob[i]+z[i]+alpha[i]+beta[i],besttime[i]=basetime[i]+clockprice[i];
 for(int i=0;i<=n;i++)for(int t=lo[i];t<=hi[i];t++){
  bestP[i][t]=fixedP[i][t]+P[i][t]+alpha[i];
  bestQ[i][t]=fixedQ[i][t]+Q[i][t]+beta[i];
  bestIn[i][t]=discIn[i][t];bestOut[i][t]=discOut[i][t];bestCut[i][t]=cutOff[i][t];
 }
}
void run(){
 int round[N];iota(round,round+n+1,0);unsigned h=921517;
 top=-1;
 for(int pass=0;pass<passes;pass++){
  build(pass);
  for(int s=0;s<=rounds;s++){
   if(s){
    for(int i=n;i>=1;i--){
     h^=h<<13;h^=h>>17;h^=h<<5;
     swap(round[i],round[h%(i+1)]);
    }
    oneTurn=(full&8)&&pass+1==passes;
    if(!oneTurn&&(full&6)==6){byTime(1);byTime(0);}
    for(int i=0;i<=n;i++)if(oneTurn)through(round[i]);else work(round[i]);
    if(!oneTurn&&(full&6)==2){byTime(1);byTime(0);}
   }
   if(s<=2||s==rounds||(s&(s-1))==0){
    I val=accumulate(z,z+n+1,0LL)+accumulate(clockprice,clockprice+n+1,0LL);
    I extra=assignment(!s);
    I report=total0+val+extra;
    printf("%d %d %zu %zu %lld %lld %lld %lld %.5f\n",pass,s,arcs.size(),labels.size(),total0,val,extra,report,double(clock())/CLOCKS_PER_SEC);
    if(report>top){top=report;save();}
   }
  }
  for(int i=0;i<=n;i++)for(int t=lo[i];t<=hi[i];t++)fixedP[i][t]=bestP[i][t],fixedQ[i][t]=bestQ[i][t];
  for(int i=0;i<=n;i++)basejob[i]=bestjob[i],basetime[i]=besttime[i];
  total0=top;
 }
}
template<class T>void get(FILE* f,T* p,int k){assert(fread(p,sizeof(T),k,f)==size_t(k));}
template<class T>void mat(FILE* f,T x[][N]){for(int i=0;i<=n;i++)get(f,x[i],n+1);}
int main(int argc,char** argv){
 assert(argc==3);
 FILE* f=fopen(argv[1],"rb");assert(f);
 get(f,&n,1);get(f,&cap,1);get(f,&rounds,1);get(f,&passes,1);get(f,&full,1);
 assert(1<=n&&n<=500&&cap>0&&cap<=350000000&&rounds>=0&&passes>=1);
 get(f,&H,1);get(f,&B,1);get(f,lo,n+1);get(f,hi,n+1);
 mat(f,post);mat(f,allowed);mat(f,g);mat(f,e);
 mat(f,L);mat(f,R);get(f,u,n+1);get(f,v,n+1);mat(f,eta);fclose(f);
 try{run();}catch(int code){return code;}
 f=fopen(argv[2],"wb");assert(f);
 for(auto q:{fixedP,fixedQ})for(int i=0;i<=n;i++)assert(fwrite(q[i],sizeof(I),n+1,f)==size_t(n+1));
 fwrite(basejob,sizeof(I),n+1,f);fwrite(basetime,sizeof(I),n+1,f);
 if(full&8)for(int i=0;i<=n;i++)for(int t=0;t<=n;t++){
  I a[3]={bestIn[i][t],bestOut[i][t],bestCut[i][t]};
  fwrite(a,sizeof(I),3,f);
 }
 fclose(f);
}
