namespace DimerEngine {
using Bits=bitset<N>;
struct Group{int x,y,O,P,L,R;Bits child,parent;};
struct Bowl{int t,pre,post,off;Group v[N];int a[N],at[N],O[N],P[N],lw[N],rw[N];Edge seam[N];ll C;int G,R;};
int waves,checked,legal,adopted,full,increases,independent,seedTried,seedGot;double elapsed,peak,seedLoss;
Edge edge(const Bowl& f,int a,int b){
 int u=a?f.v[a].y:f.pre,v=b<=f.t?f.v[b].x:f.post;
 return E[u][v];
}
bool setup(Bowl& f,const Plan& root,int off,int width){
 f.off=off;f.t=(n-off)/width;
 f.pre=off?root.a[off]:0;f.post=off+width*f.t<n?root.a[off+width*f.t+1]:0;
 if(f.t<2||f.t+1>=N)return false;
 int group[N]={};f.a[0]=0;f.a[f.t+1]=f.t+1;
 for(int i=1;i<=f.t;++i){
   int t=off+width*(i-1)+1,x=root.a[t],y=root.a[t+width-1];Group& g=f.v[i];
   g.x=x;g.y=y;g.O=g.P=0;g.L=1;g.R=f.t;f.a[i]=i;
   for(int j=0;j<width;++j){int z=root.a[t+j];group[z]=i;g.O+=V[z].o;g.P+=V[z].p;
      int e=V[z].l-off-j-1,l=V[z].r-off-j-1;
      g.L=max(g.L,e>0?1+(e+width-1)/width:1);g.R=min(g.R,1+l/width);
   }
   if(g.L>i||g.R<i)return false;
 }
 for(int x=1;x<=n;++x)if(group[x])for(int z:V[x].suc){
    int a=group[x],b=group[z];if(b&&a!=b){if(a>b)return false;f.v[a].child.set(b);f.v[b].parent.set(a);}
 }
 f.C=root.c;f.G=root.g;f.R=root.e;return true;
}
void rebuild(Bowl&f,int a,int b){
 for(int t=a;t<=b;++t){int x=f.a[t];f.at[x]=t;f.O[t]=f.O[t-1]+f.v[x].O;f.P[t]=f.P[t-1]+f.v[x].P;
    f.lw[t]=t-f.v[x].L;f.rw[t]=f.v[x].R-t;f.seam[t-1]=edge(f,f.a[t-1],x);}
 f.seam[b]=edge(f,f.a[b],f.a[b+1]);
}
struct Patch{int l,i,j,r;ll cost;Edge delta;};
bool shift(const Bowl&f,int a,int b,int d){
 if(!d)return true;const int* z=d>0?f.rw:f.lw;d=abs(d);
 for(int i=a+1;i<=b;++i)if(z[i]<d)return false;
 return true;
}
bool permits(const Bowl&f,const Patch&q){
 const int a=q.l,b=q.i,c=q.j,d=q.r;
 if(!shift(f,a,b,d-b)||!shift(f,b,c,(d-c)-(b-a))||!shift(f,c,d,a-c)){
    if(b!=c)return false;
    if(!shift(f,a,b,d-b)||!shift(f,b,d,a-b))return false;
 }
 Bits mid,right,first;
 for(int i=b+1;i<=c;++i)mid.set(f.a[i]);for(int i=c+1;i<=d;++i)right.set(f.a[i]);
 auto latter=mid|right;
 for(int i=a+1;i<=b;++i)if((f.v[f.a[i]].child&latter).any())return false;
 if(b!=c)for(int i=b+1;i<=c;++i)if((f.v[f.a[i]].child&right).any())return false;
 return true;
}
void evaluate(const Bowl&f,Patch&q){
 const int a=q.l,b=q.i,c=q.j,d=q.r;const int* p=f.a;
 auto e=[&](int i,int j){return edge(f,p[i],p[j]);};
 q.cost=ll(f.O[d]-f.O[b])*(f.P[b]-f.P[a])-ll(f.O[b]-f.O[a])*(f.P[d]-f.P[b]);
 if(b==c)q.delta=e(a,b+1)+e(b,d+1)+e(d,a+1)-f.seam[a]-f.seam[b]-f.seam[d];
 else{
   q.delta=e(a,c+1)+e(d,b+1)+e(c,a+1)+e(b,d+1)-f.seam[a]-f.seam[b]-f.seam[c]-f.seam[d];
   q.cost+=ll(f.O[d]-f.O[c])*(f.P[c]-f.P[b])-ll(f.O[c]-f.O[b])*(f.P[d]-f.P[c]);
 }
}
void apply(Bowl& f,const Patch&q){
 int a=q.l,b=q.i,c=q.j,d=q.r;
 if(b==c)rotate(f.a+a+1,f.a+b+1,f.a+d+1);
 else {int u[N],z=0;for(int i=c+1;i<=d;++i)u[z++]=f.a[i];for(int i=b+1;i<=c;++i)u[z++]=f.a[i];for(int i=a+1;i<=b;++i)u[z++]=f.a[i];
   copy(u,u+z,f.a+a+1);
 }
 f.C+=q.cost;f.G+=q.delta.g;f.R+=q.delta.e;rebuild(f,a+1,d);
}
double value(ll c,int g,int r){return (g==0&&n>1?-60.:log((double)max(1,g)))-c*invB-.000002*r;}
bool verified(Plan& p){
 Bits used;
 for(int i=1;i<=n;++i){int x=p.a[i];if(x<1||x>n||used[x]||V[x].l>i||V[x].r<i||(anc[x]&~used).any())return false;used.set(x);}
 return p.c<=B;
}
bool coarseSeed(Bowl&f,const Plan&root,int flavor,double end){
 const int m=f.t;ll C=f.C,remain[N]={},all=0;Bits seen;
 int L[N]={},R[N]={},cnt[N]={},newa[N]={};
 int G=f.G,risk=f.R,Lsum=0,Psum=0;
 for(int i=0;i<=m;++i)G-=f.seam[i].g,risk-=f.seam[i].e;
 for(int x=1;x<=m;++x){
   if(!(x&15)&&cpu()>=end)return false;
   for(int y=x+1;y<=m;++y){const ll a=ll(f.v[x].O)*f.v[y].P,b=ll(f.v[y].O)*f.v[x].P;
      C-=a;all+=min(a,b);remain[x]+=min(a,b);remain[y]+=min(a,b);
   }
   L[x]=f.v[x].L;R[x]=f.v[x].R;Psum+=f.v[x].P;
 }
 for(int x=1;x<=m;++x)for(int y=x+1;y<=m;++y)if(f.v[x].child[y])L[y]=max(L[y],L[x]+1);
 for(int x=m;x;--x)for(int y=x-1;y>0;--y)if(f.v[x].parent[y])R[y]=min(R[y],R[x]-1);
 for(int x=1;x<=m;++x){if(L[x]>R[x])return false;++cnt[R[x]];}
 double weight=flavor?1.08:.64,price=max(1,root.g)*invB,pen=max(1,root.g)*.000002;
 for(int t=1;t<=m;++t){
   if(!(t&7)&&cpu()>=end)return false;
   int b=m,w=0;for(int j=t;j<=m;++j){w+=cnt[j];if(w==j-t+1){b=j;break;}}
   double best=-1e85;int id=0,prev=newa[t-1];
   const ll base=C+ll(Lsum)*Psum+all;
   for(int x=1;x<=m;++x)if(!seen[x]&&L[x]<=t&&R[x]<=b&&R[x]>=t&&(f.v[x].parent&~seen).none()){
      const int p=f.v[x].P,o=f.v[x].O;
      ll z=C+ll(Lsum)*p+ll(Lsum+o)*(Psum-p)+all-remain[x];if(z>B)continue;
      auto e=edge(f,prev,x);double q=e.g-pen*e.e-weight*price*(z-base)+15.*(b-R[x]);
      if(t==m){const auto d=edge(f,x,m+1);q+=d.g-pen*d.e;}
      else if(R[x]==t&&flavor)q+=250.;
      if(q>best)best=q,id=x;
   }
   if(!id)return false;
   auto e=edge(f,prev,id);G+=e.g;risk+=e.e;C+=ll(Lsum)*f.v[id].P;
   Lsum+=f.v[id].O;Psum-=f.v[id].P;all-=remain[id];--cnt[R[id]];seen.set(id);newa[t]=id;
   for(int j=1;j<=m;++j)if(!seen[j])remain[j]-=min(ll(f.v[id].O)*f.v[j].P,ll(f.v[j].O)*f.v[id].P);
 }
 auto e=edge(f,newa[m],m+1);G+=e.g;risk+=e.e;
 if(C>B)return false;
 copy(newa+1,newa+m+1,f.a+1);f.C=C;f.G=G;f.R=risk;rebuild(f,1,m);++seedGot;return true;
}
bool solve(Plan& out,const Plan& root,int off,int width,int mode,double end){
 const double t0=cpu();if(n<12||end-t0<.006)return false;
 Bowl f{};if(!setup(f,root,off,width)||f.C>B)return false;rebuild(f,1,f.t);
 const int m=f.t;int keep[N]={};ll lc=f.C;int lg=f.G,lr=f.R;
 const double baseline=value(lc,lg,lr);double best=baseline;bool found=false;
 if(mode&4&&cpu()+.007<end){
    ++seedTried;
    if(coarseSeed(f,root,off,min(end-.004,t0+.027))){
       double z=value(f.C,f.G,f.R);seedLoss=z-baseline;
       if(z>baseline+1.e-13){best=z;copy(f.a+1,f.a+m+1,keep+1);lc=f.C;lg=f.G;lr=f.R;found=true;}
    }
 }
 int choices[N][36]={},num[N]={};
 if(mode&2){
   for(int i=1;i<=m;++i){int size=0;pair<float,int> q[N];
      for(int j=1;j<=m;++j)if(i!=j&&!f.v[i].parent[j]&&f.v[i].L+1<=f.v[j].R&&f.v[i].R+1>=f.v[j].L){
         auto e=edge(f,i,j);q[size++]={float(-e.g+root.g*.000002*e.e),j};
      }
      const int t=min(size,32);if(size>t)nth_element(q,q+t,q+size);sort(q,q+t);num[i]=t;
      for(int j=0;j<t;++j)choices[i][j]=q[j].second;
      if(!(i&15)&&cpu()>=end)return false;
   }
 }
 for(int tick=0;cpu()<end;++tick){
   double phase=clamp((cpu()-t0)/(end-t0),0.,1.);
   double temp=(.18*(1.-phase)+.025)*edgeScale;
   ++waves;
   for(int h=0;h<512;++h){
      int x=1+pick(m),y=0,type=pick(6);
      if(type>=4&&num[f.a[x]])y=f.at[choices[f.a[x]][pick(min(14,num[f.a[x]]))]];
      if(!y){const int radius=(rng()&3)?min(14,m-1):m-1;int l=max(1,x-radius),r=min(m,x+radius);y=l+pick(r-l+1);}
      if(x==y)continue;
      if(x>y)swap(x,y);
      Patch q{x-1,x,x,y};
      if(type==0)q.i=q.j=y-1;
      if(type==2)q.i=q.j=x+pick(y-x);
      if(type==3&&(mode&1)&&y-x>=2){q.j=y-1;q.i=x+pick(q.j-x+1);if(q.i==q.j)q.j=q.i;}
      ++checked;if(!permits(f,q))continue;++legal;evaluate(f,q);
      const auto e=q.delta;if(f.C+q.cost>B)continue;
      const double d=e.g-max(1,f.G)*(.000002*e.e+invB*q.cost);
      if(d<0&&d<temp*logt[rng()&65535])continue;
      apply(f,q);++adopted;
      double z=value(f.C,f.G,f.R);
      if(z>best+1.e-13){best=z;copy(f.a+1,f.a+m+1,keep+1);lc=f.C;lg=f.G;lr=f.R;found=true;++increases;}
   }
 }
 elapsed+=cpu()-t0;if(!found)return false;
 out=root;for(int i=1;i<=m;++i){int u=keep[i],j=off+width*(i-1)+1;
    for(int h=0;h<width;++h)out.a[j+h]=root.a[off+width*(u-1)+1+h];}
 out.assess();if(out.c!=lc||out.g!=lg||out.e!=lr||!verified(out))return false;
 ++full;peak=max(peak,best-baseline);return true;
}
}
