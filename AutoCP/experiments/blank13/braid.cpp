// https://codeforces.com/contest/2291/problem/A
// Gibbs-resample a complete interleaving of up to 3 tracks.
#define FRAG_LIB
#include "fragment.cpp"
namespace braid {
constexpr int MAXS=30000;
constexpr float NEG=-1e28f;
struct Atom{
 int end,head,size,lo,hi,cum,wo,op,wp,need[3],origin;
};
Atom A[3][N];
int tr[N],id[N],count[3],seq[N],parts[N],num;
int low,high;
struct Cell {float v[3];unsigned char how[3];} dp[MAXS];
float arc[N][N],beta,temp,inv;
float logs[3073];U choose[3073];
int traversed,repaired,cuts,tries;
void setup(){
 for(int i=0;i<=3072;i++){
  double w=exp(-double(i)/256);logs[i]=log1p(w);choose[i]=w/(1+w)*4294967296.;
 }
}
void prepare(){
 float scale=.002*cur.G;
 beta=max(1.,cur.G)/B;
 for(int x=0;x<=n;x++)for(int y=0;y<=n;y++)arc[x][y]=g[x][y]-scale*risk[x][y];
}
// A streaming multinomial draw doubles as the DP backpointer.
template<bool heat>
inline void merge(float &a,int &i,float b,int j){
 if(b<=NEG/2)return;
 if constexpr(heat){
  float delta=abs(a-b)*inv;
  if(delta<3072){
   int q=int(delta);
   bool weak=rnd()<choose[q];
   if((a<b)!=weak)i=j;
   a=max(a,b)+temp*logs[q];return;
  }
 }
 if(b>a)a=b,i=j;
}
template<int C,bool heat>
inline float link(Cell& s,int a,int b,int c,int nxt,int &r){
 float v=s.v[0]+arc[a][nxt];r=0;
 merge<heat>(v,r,s.v[1]+arc[b][nxt],1);
 if constexpr(C==3)merge<heat>(v,r,s.v[2]+arc[c][nxt],2);
 return v;
}
template<int C,bool heat>
void solve(){
 int x=count[0],y=count[1],z=count[2],X=(y+1)*(z+1),Y=z+1;
 int total=(x+1)*X;
 if(total>=MAXS||!x||!y)return;
 traversed+=total;tries++;
 dp->v[0]=0;dp->v[1]=dp->v[2]=NEG;
 for(int i=0,h=0;i<=x;i++){
  const auto &a=A[0][i];
  for(int j=0;j<=y;j++){
   const auto &b=A[1][j];
   int ab=a.cum+b.cum,wo=a.wo+b.wo;
   for(int k=0;k<=z;k++,h++){
    if(h==0)continue;
    const auto &c=A[2][k];
    int t=low-1+ab+c.cum;
    int output=wo+c.wo;
    Cell &s=dp[h];s.v[0]=s.v[1]=s.v[2]=NEG;
    int r;
    if(i&&t>=a.lo&&t<=a.hi&&j>=a.need[1]&&k>=a.need[2]){
     s.v[0]=link<C,heat>(dp[h-X],A[0][i-1].end,b.end,c.end,a.head,r)-beta*(output-a.op)*a.wp;
     s.how[0]=r;
    }
    if(j&&t>=b.lo&&t<=b.hi&&i>=b.need[0]&&k>=b.need[2]){
     s.v[1]=link<C,heat>(dp[h-Y],a.end,A[1][j-1].end,c.end,b.head,r)-beta*(output-b.op)*b.wp;
     s.how[1]=r;
    }
    if constexpr(C==3)if(k&&t>=c.lo&&t<=c.hi&&i>=c.need[0]&&j>=c.need[1]){
     s.v[2]=link<C,heat>(dp[h-1],a.end,b.end,A[2][k-1].end,c.head,r)-beta*(output-c.op)*c.wp;
     s.how[2]=r;
    }
   }
  }
 }
 int d=-1;
 float value=link<C,heat>(dp[total-1],A[0][x].end,A[1][y].end,A[2][z].end,cur.a[high+1],d);
 if(value<=NEG/2)return;
 int off[3]={X,Y,1},h=total-1,end=high;
 bool changed=false;
 int old=cur.a[high+1],broken=0;
 while(h){
  Atom &a=A[d][count[d]--];
  if(a.origin+a.size-1!=end)changed=true;
  if(cur.a[a.origin+a.size]!=old)broken++;
  old=a.head;
  for(int t=a.size-1;t>=0;t--)seq[end--]=cur.a[a.origin+t];
  int nxt=dp[h].how[d];
  h-=off[d];d=nxt;
 }
 if(!changed)return;
 broken+=old!=cur.a[low];
 Route tmp=cur;
 copy(seq+low,seq+high+1,tmp.a+low);tmp.eval();
 if(tmp.c>max(B,cur.c))return;
 if(!heat&&!better(tmp,cur))return;
 cur=tmp;repaired++;cuts+=broken;
 if(better(cur,best))best=cur;
}
int radius;
// 0 independent colors, 1-3 detached runs, 4 a split of the route.
void shuffle(){
 int mode=rn(8);
 int c=mode==1||mode==2||mode==4?3:2;
 int k;
 if(mode<3)k=c==3?8+rn(10):9+rn(27);
 else if(mode<7)k=10+rn(radius);
 else k=9+rn(22);
 k=min(k,n);
 int w=k;
 if(rn(100)<47)w=min(n,w+rn(radius));
 low=1+rn(n-w+1);high=low+w-1;
 int label[N]={};
 if(mode<3){
  int rep=rn(2);
  for(int j=0;j<k;j++)label[j]=(j&&rep&&rn(2))?label[j-1]:rn(c);
 }else if(mode<7){
  int sz=1+rn(mode==3?2:mode==4?3:7),s=rn(k);
  for(int j=s;j<min(k,s+sz);j++)label[j]=1;
  if(c==3){
   s=rn(k);sz=1+rn(4);
   for(int j=s;j<min(k,s+sz);j++)label[j]=2;
  }
 }else{
  int s=rn(k);for(int j=0;j<=s;j++)label[j]=1;
 }
 memset(tr,-1,sizeof(tr));
 for(int i=0;i<3;i++)count[i]=0,A[i][0].end=cur.a[low-1];
 int used=0;
 for(int x=0,l=low;x<k;x++){
  int e=l;
  for(;e<high-k+1+x;e++){
   if(rn(high-e)<k-x-1)break;
  }
  int t=label[x],u=++count[t];
  auto &a=A[t][u];
  a={cur.a[e],cur.a[l],e-l+1,0,n,A[t][u-1].cum+e-l+1,A[t][u-1].wo,0,0,{},l};
  for(int z=l;z<=e;z++){
   int j=cur.a[z];tr[j]=t;id[j]=u;
   a.lo=max(a.lo,L[j]+e-z);a.hi=min(a.hi,R[j]+e-z);
   a.op+=o[j];a.wp+=p[j];
   for(int v:in[j])if(tr[v]>=0)a.need[tr[v]]=max(a.need[tr[v]],id[v]);
  }
  a.wo+=a.op;
  l=e+1;used|=1<<t;
 }
 if(temp>.01){
  if(c==2)solve<2,true>();else solve<3,true>();
 }else{
  if(c==2)solve<2,false>();else solve<3,false>();
 }
}
void relax(double until){
 setup();
 int spread=0;
 for(int i=1;i<=n;i++)spread+=R[i]-L[i];
 radius=min(130,max(28,spread/n/2+5));
 double begin=elapsed(),lastG=-1,logging=0,offset=0;
 int attempts=0,actual=0;
 for(double now=begin;now<until;now=elapsed()){
  double t=(now-begin)/(until-begin);
  if(abs(lastG-cur.G)>max(1.,cur.G)*.005){prepare();lastG=cur.G;}
  if(tries>=2048){
   double desired=1.1*exp(-3.2*t),obs=(cuts+.1)/tries;
   offset=clamp(offset+.16*clamp(log(desired/obs),-1.0,1.0),-1.3,1.);
   attempts+=tries;actual+=cuts;
   tries=repaired=cuts=0;
  }
  temp=13.0*exp(-1.8*t+offset);
  inv=256/temp;
  if(cur.c>B)beta=80*max(1.,cur.G)/B;
#ifdef LOCAL
  if(t>=logging){
   cerr<<fixed<<setprecision(4)<<now<<" f="<<best.F<<" cur="<<cur.F<<" tries="<<attempts+tries<<" repl="<<actual+cuts<<" states="<<traversed<<" T="<<temp<<" offset="<<offset<<"\n";
   logging+=.1;
  }
#endif
  for(int i=0;i<64;i++)shuffle();
 }
}
}
void polish(double until){
 cur=best;
 while(elapsed()<until){
  int k=min(n,13+rn(16));
  int w=min(n,k+(rn(2)?0:rn(k*2)));
  int a=1+rn(n-w+1);
  solver.run(a,w,k,rn(2),0,2500);cur=best;
 }
}
#ifndef BRAID_LIB
int main(int argc,char**argv){
 limit=4.20;
#ifdef LOCAL
 if(argc>1)limit=atof(argv[1]);
 if(argc>2)seed=atoi(argv[2]);
#endif
 init();start();bootstrap();
 if(n>=3){
  braid::relax(limit*.82);
  polish(limit);
 }
#ifdef LOCAL
 cerr<<"time="<<elapsed()<<" score="<<best.F<<" cost="<<best.c<<"/"<<B<<" polish="<<solver.trials<<'\n';
#endif
 for(int i=1;i<=n;i++)cout<<best.a[i]<<" \n"[i==n];
}
#endif
