namespace CX {
using I=__int128_t;
struct M {int i,j,o,p,need,g,r;ll c;I weight;};
struct D {int l=-1,r=-1,mid;int low[5],high[5],zeros;I w;};
vector<M> left,right;vector<D> tree;int pos[N],near[N],near2[N],far[N],far2[N];ll O[N],P[N];
Plan base;I theta;double endTime,score;
long long visits,pt, feasible, hits,probed;
bool timeout;
int dim(const M&m,int d){return d==0?m.i:d==1?m.j:d==2?m.o:d==3?m.p:m.need;}
int build(int l,int r,int depth){if(l>=r)return -1;
 int x=tree.size();tree.push_back({});int m=(l+r)/2,k=depth%4;
 nth_element(right.begin()+l,right.begin()+m,right.begin()+r,[&](M a,M b){return dim(a,k)<dim(b,k);});
 int ll=build(l,m,depth+1),rr=build(m+1,r,depth+1);D& d=tree[x];d.l=ll;d.r=rr;d.mid=m;d.w=right[m].weight;d.zeros=right[m].need==0;
 for(int k=0;k<5;++k)d.low[k]=d.high[k]=dim(right[m],k);
 for(int e:{ll,rr})if(e>=0){auto& z=tree[e];d.w=max(d.w,z.w);d.zeros+=z.zeros;for(int k=0;k<5;++k){d.low[k]=min(d.low[k],z.low[k]);d.high[k]=max(d.high[k],z.high[k]);}}
 return x;
}
void assess(const M&a,const M&b){
 if(a.need&&b.i!=a.need)return;
 if(b.need&&a.j!=b.need)return;
 if(b.i<a.i+2||b.i>a.j-2||b.j<a.j+2)return;
 ++probed;ll cross=ll(a.o)*b.p-ll(a.p)*b.o;I w=a.weight+b.weight-theta*cross;if(w<=0)return;++pt;
 ll c=base.c+a.c+b.c+cross;if(c>B)return;
 auto q=base.a;int x=q[a.i],y=q[b.i],u=q[a.j],v=q[b.j];
 pos[x]=a.j;pos[y]=b.j;pos[u]=a.i;pos[v]=b.i;bool ok=true;
 for(int k:{x,y,u,v}){for(int p:V[k].pre)if(pos[p]>=pos[k])ok=false;for(int p:V[k].suc)if(pos[p]<=pos[k])ok=false;}
 pos[x]=a.i;pos[y]=b.i;pos[u]=a.j;pos[v]=b.j;if(!ok)return;++feasible;
 int g=base.g+a.g+b.g,r=base.e+a.r+b.r;
 double logScore=(g==0&&n>1?-60.:log((double)max(g,1)))-c*invB-.000002*r;
 if(logScore>score+1e-13){Plan t=base;swap(t.a[a.i],t.a[a.j]);swap(t.a[b.i],t.a[b.j]);t.assess();
 assert(t.c==c&&t.g==g&&t.e==r);score=t.value();best=t;++hits;}
}
void query(const M&a,int x){
 if(x<0||timeout)return;
 if(!(++visits&4095)&&cpu()>=endTime){timeout=true;return;}
 auto& d=tree[x];
 if(d.high[0]<a.i+2||d.low[0]>a.j-2||d.high[1]<a.j+2||(a.need&&(a.need<d.low[0]||a.need>d.high[0]))||
  (!d.zeros&&(a.j<d.low[4]||a.j>d.high[4])))return;
 ll upper=ll(a.p)*(a.p<0?d.low[2]:d.high[2])-ll(a.o)*(a.o>0?d.low[3]:d.high[3]);
 if(a.weight+d.w+theta*upper<=0)return;
 assess(a,right[d.mid]);query(a,d.l);query(a,d.r);
}
Edge ed(int i,int x){return E[base.a[i-1]][x]+E[x][i==n?0:base.a[i+1]];}
void run(double cap){
 double start=cpu();endTime=start+cap;theta=500000LL*base.g;score=base.value();best=base;auto q=base.a;
 for(int i=1;i<=n;++i){int x=q[i];O[i]=O[i-1]+V[x].o;P[i]=P[i-1]+V[x].p;pos[x]=i;}
 for(int x=1;x<=n;++x){
  near[x]=near2[x]=n+1;
  for(int z:V[x].suc){int t=pos[z];if(t==near[x])continue;if(t<near[x])near2[x]=near[x],near[x]=t;else near2[x]=min(near2[x],t);}
  for(int z:V[x].pre){int t=pos[z];if(t==far[x])continue;if(t>far[x])far2[x]=far[x],far[x]=t;else far2[x]=max(far2[x],t);}
 }
 for(int i=1;i+2<=n;++i)for(int j=i+2;j<=n;++j){
  int x=q[i],y=q[j];if(j<V[x].l||j>V[x].r||i<V[y].l||i>V[y].r)continue;
  bool aOK=far[y]<i&&(near[x]>j||(near[x]<j&&near2[x]>j));
  bool bOK=near[x]>j&&(far[y]<i||(far[y]>i&&far2[y]<i));
  if(!aOK&&!bOK)continue;
  int a=V[y].o-V[x].o,b=V[y].p-V[x].p;
  ll c=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p+(P[j-1]-P[i])*a-(O[j-1]-O[i])*b;
  Edge e=ed(i,y)+ed(j,x)-ed(i,x)-ed(j,y);
  I weight=I(B)*(500000LL*e.g-ll(base.g)*e.e)-theta*c;
  if(aOK)left.push_back({i,j,a,b,near[x]<j?near[x]:0,e.g,e.e,c,weight});
  if(bOK)right.push_back({i,j,a,b,far[y]>i?far[y]:0,e.g,e.e,c,weight});
 }
 tree.reserve(right.size());int root=build(0,right.size(),0);double setup=cpu()-start;
 for(const auto& a:left){
  if(cpu()>=endTime){timeout=true;break;}if((a.need&&a.need>a.j-2)||a.j+2>n)continue;query(a,root);
 }
 fprintf(stderr,"bank=%zu/%zu visits=%lld tested=%lld positive_tangent=%lld feasible_tangent=%lld improvements=%lld complete=%d cert=%d true_gain=%.12f cpu_ms=%.3f prep_ms=%.3f\n",left.size(),right.size(),visits,probed,pt,feasible,hits,!timeout,!timeout&&!feasible,100.*(exp(score)-exp(base.value()))/(Q+100000*(n-1)),1000*(cpu()-start),1000*setup);
}
}
int main(int argc,char**argv){
 read();int at[N]={};for(int i=1;i<=n;++i){int x=Input::read();if(x<1||x>n||at[x]||i<V[x].l||i>V[x].r)return 3;CX::base.a[i]=x;at[x]=i;}for(int x=1;x<=n;++x)for(int y:V[x].suc)if(at[x]>=at[y])return 3;CX::base.assess();if(CX::base.c>B||CX::base.g<=0)return 2;
 CX::run(argc>1?atof(argv[1]):.30);
 for(int i=1;i<=n;++i)printf("%d%c",best.a[i]," \n"[i==n]);
}
