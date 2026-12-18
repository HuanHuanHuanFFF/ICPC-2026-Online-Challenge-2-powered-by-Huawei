namespace Switchyard {
using DimerEngine::Bowl;
using DimerEngine::Patch;
struct Yard {Bowl f;int start[N],first[N],last[N],pinO[N],pinP[N],box[N];bool gap[N];};
int runs,frames,seen,wetted,joined,selected,slots,holes,dozens;double paid,peak;
Edge edge(const Yard&y,int k,int u,int v){
 const Bowl& f=y.f;
 if(k==0)return E[y.last[0]][f.v[v].x];
 if(k==f.t)return E[f.v[u].y][y.first[k]];
 return y.gap[k]?E[f.v[u].y][y.first[k]]+E[y.last[k]][f.v[v].x]:E[f.v[u].y][f.v[v].x];
}
ll price(const Yard&y,int k,int x){
 int t=y.start[k];const auto& v=y.f.v[x];
 return ll(y.pinO[t-1])*v.P+ll(y.pinP[n]-y.pinP[t+1])*v.O;
}
bool setup(Yard& y,const Plan&a,int style){
 double dp[N]={};bool take[N]={};int at[N]={},p[N]={};
 const double risk=a.g*.000002;double sum=0.;for(int i=1;i<n;++i){auto q=E[a.a[i]][a.a[i+1]];sum+=q.g-risk*q.e;}
 const double h=sum/max(1,n-1);
 for(int i=n-1;i>=1;--i){
   int x=a.a[i],z=a.a[i+1];auto e=E[x][z];
   double score=e.g-risk*e.e-(style?.82:.52)*h;const int l=max(V[x].l,V[z].l-1),r=min(V[x].r,V[z].r-1);
   if(l>=r)score-=190000.;
   if(score+dp[i+2]>dp[i+1])dp[i]=score+dp[i+2],take[i]=1;else dp[i]=dp[i+1];
 }
 Bowl& f=y.f;f.t=0;f.C=a.c;f.G=a.g;f.R=a.e;
 for(int i=1;i<=n;++i){
   p[a.a[i]]=i;
   if(take[i]&&i<n){
      int x=a.a[i],z=a.a[i+1],k=++f.t;auto&v=f.v[k];
      v.x=x;v.y=z;v.O=V[x].o+V[z].o;v.P=V[x].p+V[z].p;
      at[x]=at[z]=k;y.start[k]=i;f.a[k]=k;p[z]=i+1;++i;
   }
 }
 const int m=f.t;if(m<3)return false;
 for(int i=1;i<=n;++i){
    int x=a.a[i];y.pinO[i]=y.pinO[i-1];y.pinP[i]=y.pinP[i-1];if(!at[x])y.pinO[i]+=V[x].o,y.pinP[i]+=V[x].p;
 }
 for(int i=1;i<=m;++i){
   auto&v=f.v[i];y.box[i]=i;
   int L=max(V[v.x].l,V[v.y].l-1),R=min(V[v.x].r,V[v.y].r-1);
   for(int j=1;j<=n;++j)if(!at[j]){
      if(anc[v.x][j]||anc[v.y][j])L=max(L,p[j]+1);
      if(desc[v.x][j]||desc[v.y][j])R=min(R,p[j]-2);
   }
   v.L=lower_bound(y.start+1,y.start+m+1,L)-y.start;
   v.R=upper_bound(y.start+1,y.start+m+1,R)-y.start-1;
   if(v.L>i||v.R<i)return false;
   for(int x:{v.x,v.y})for(int z:V[x].suc)if(at[z]&&at[z]!=i){
      if(at[z]<i)return false;v.child.set(at[z]);f.v[at[z]].parent.set(i);
   }
 }
 y.last[0]=a.a[y.start[1]-1];y.first[m]=a.a[y.start[m]+2];
 for(int i=1;i<m;++i){y.gap[i]=y.start[i]+2<y.start[i+1];
    if(y.gap[i])y.first[i]=a.a[y.start[i]+2],y.last[i]=a.a[y.start[i+1]-1],++holes;}
 f.a[0]=0;f.a[m+1]=m+1;slots+=m;return true;
}
void rebuild(Yard&y,int l,int r){
 auto& f=y.f;
 for(int i=l;i<=r;++i){int x=f.a[i];f.at[x]=i;f.O[i]=f.O[i-1]+f.v[x].O;f.P[i]=f.P[i-1]+f.v[x].P;
    f.lw[i]=i-f.v[x].L;f.rw[i]=f.v[x].R-i;f.seam[i-1]=edge(y,i-1,f.a[i-1],x);}
 f.seam[r]=edge(y,r,f.a[r],f.a[r+1]);
}
void delta(const Yard&y,Patch& q,int* out){
 const auto& f=y.f;const int a=q.l,b=q.i,c=q.j,d=q.r;const auto* p=f.a;
 q.cost=ll(f.O[d]-f.O[b])*(f.P[b]-f.P[a])-ll(f.O[b]-f.O[a])*(f.P[d]-f.P[b]);
 if(c>b)q.cost+=ll(f.O[d]-f.O[c])*(f.P[c]-f.P[b])-ll(f.O[c]-f.O[b])*(f.P[d]-f.P[c]);
 q.delta={0,0};
 bool simple=b==a+1&&c==d-1;
 if(simple){
   out[a+1]=p[d];out[d]=p[a+1];
   int edges[4]={a,a+1,d-1,d};int last=-1;
   auto job=[&](int t){return t==a+1?p[d]:t==d?p[a+1]:p[t];};
   for(int k:edges)if(k!=last){q.delta=q.delta+edge(y,k,job(k),job(k+1))-f.seam[k];last=k;}
   q.cost+=price(y,a+1,p[d])+price(y,d,p[a+1])-price(y,a+1,p[a+1])-price(y,d,p[d]);
 }else{
   int j=a+1;for(int i=c+1;i<=d;++i)out[j++]=p[i];
   for(int i=b+1;i<=c;++i)out[j++]=p[i];for(int i=a+1;i<=b;++i)out[j++]=p[i];
   out[a]=p[a];out[d+1]=p[d+1];
   for(int i=a;i<=d;++i){q.delta=q.delta+edge(y,i,out[i],out[i+1])-f.seam[i];if(i>a)q.cost+=price(y,i,out[i])-price(y,i,p[i]);}
 }
}
bool run(Plan& out,const Plan&root,int style,double end){
 const double start=cpu();if(n<17||start+.013>=end)return false;
 Yard y{};if(!setup(y,root,style))return false;auto&f=y.f;int m=f.t;++runs;rebuild(y,1,m);
 const double baseline=root.value();double best=baseline;int bestpos[N]={};ll c=root.c;int g=root.g,r=root.e;
 vector<pair<double,int>> to;int top[N][20]={},qty[N]={};
 for(int x=1;x<=m;++x){
    if(!(x&7)&&cpu()>=end)return false;to.clear();
    for(int z=1;z<=m;++z)if(x!=z&&!f.v[x].parent[z]){
      auto e=E[f.v[x].y][f.v[z].x];to.emplace_back(-(e.g-root.g*.000002*e.e),z);
    }
    int k=min(19,int(to.size()));if(int(to.size())>k)nth_element(to.begin(),to.begin()+k,to.end());sort(to.begin(),to.begin()+k);
    qty[x]=k;for(int j=0;j<k;++j)top[x][j]=to[j].second;
 }
 for(int t=0;cpu()<end;++t){
   double frac=clamp((cpu()-start)/(end-start),0.,1.);double trade=(.17*(1.-frac)+.02)*edgeScale;++frames;
   for(int k=0;k<416;++k){
      int i=1+pick(m),j=1+pick(m);const int x=f.a[i];int type=pick(5);
      if(type<2&&qty[x])j=f.at[top[x][pick(qty[x])]];
      if(i==j)continue;if(i>j)swap(i,j);
      if(type>=2&&j-i>35)j=i+1+pick(min(35,j-i));
      Patch q{i-1,i,j-1,j};
      if(type==2)q.j=q.i;if(type==3)q.i=q.j=j-1;
      if(type==4)q.i=q.j=i+pick(j-i);
      ++seen;if(!DimerEngine::permits(f,q))continue;++wetted;
      int tmp[N];delta(y,q,tmp);if(f.C+q.cost>B)continue;++joined;
      const auto e=q.delta;const double d=e.g-max(1,f.G)*(.000002*e.e+invB*q.cost);if(d<0&&d<trade*logt[rng()&65535])continue;
      if(q.i==q.l+1&&q.j==q.r-1)swap(f.a[q.l+1],f.a[q.r]);else copy(tmp+q.l+1,tmp+q.r+1,f.a+q.l+1);
      f.C+=q.cost;f.G+=e.g;f.R+=e.e;rebuild(y,q.l+1,q.r);++selected;
      double v=DimerEngine::value(f.C,f.G,f.R);if(v>best+1.e-13){best=v;copy(f.a+1,f.a+m+1,bestpos+1);c=f.C;g=f.G;r=f.R;++dozens;}
   }
 }
 paid+=cpu()-start;if(best<=baseline+1.e-13)return false;
 out=root;for(int i=1;i<=m;++i){int j=bestpos[i];out.a[y.start[i]]=f.v[j].x;out.a[y.start[i]+1]=f.v[j].y;}
 out.assess();if(out.c!=c||out.g!=g||out.e!=r||!DimerEngine::verified(out))return false;
 peak=max(peak,best-baseline);return true;
}
}
