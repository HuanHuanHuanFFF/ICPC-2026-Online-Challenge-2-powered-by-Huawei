namespace Matchbook {
using Set=bitset<N>;
constexpr ll FAR=1LL<<55;
struct Block{int a,b,o,p,l,r;Set need,next;};
struct Rates{int m=0,off=0,L[N]={},R[N]={},rank[N]={};ll w[N][N];};
int priced,auctions,cycles,cycleGroups,proposed,structures,paidValid,direct,nonsolo,mutators;
double spent,higher=-1.e90;
Plan alternate;
bool endpoints(int x,int y,int& l,int& r){
 if(x==y||anc[x][y]||(desc[x]&anc[y]).any())return false;
 l=max(V[x].l,V[y].l-1);r=min(V[x].r,V[y].r-1);return l<=r;
}
bool slots(int&l,int&r,int m,int off){
 if(r<off+1||l>off+2*m-1)return false;
 l=1+max(0,l-off)/2;r=min(m,1+(r-off-1)/2);return l<=r;
}
bool matrix(Rates& f,const Plan&root,int off,int style,double end){
 const int m=f.m=(n-off)/2;f.off=off;
 const double gain=max(1,root.g),C=gain*invB,E0=gain*.000002;
 for(int t=1;t<=n;++t)f.rank[root.a[t]]=t;
 for(int j=1;j<=m;++j){f.L[j]=root.a[off+2*j-1];f.R[j]=root.a[off+2*j];}
 for(int i=1;i<=m;++i){
   if(!(i&7)&&cpu()>=end)return false;
   const int x=f.L[i];for(int j=1;j<=m;++j){
      const int y=f.R[j];int l,r;f.w[i][j]=FAR;
      if(!endpoints(x,y,l,r))continue;
      if(!slots(l,r,m,off))continue;
      const auto e=E[x][y];const int delta=abs(i-j);
      ll z=ll(max(0,V[x].o*V[y].p-V[y].o*V[x].p));
      const double stable=style==0?135.0:style==1?540.0:40.0;
      f.w[i][j]=llround(-e.g+E0*e.e+stable*delta+.16*C*z+(j==i?-1100.:0.));
      ++priced;
   }
   if(f.w[i][i]>=FAR)return false;
 }
 return true;
}
bool hungarian(const Rates& a,int* out,double end,const int* row=nullptr,const int* col=nullptr){
 const int m=a.m;ll u[N]={},v[N]={},minv[N];int p[N]={},way[N]={};
 for(int i=1;i<=m;++i){
    if(cpu()>=end)return false;
    p[0]=i;int j0=0;bool used[N]={};fill(minv,minv+m+1,FAR);
    do{
       int x=p[j0],k=0;used[j0]=true;ll d=FAR;
       for(int j=1;j<=m;++j)if(!used[j]){
          const ll q=a.w[x][j];if(q<FAR&&(!row||!row[x]||row[x]==j)&&(!col||!col[j]||col[j]==x)){const ll z=q-u[x]-v[j];if(z<minv[j])minv[j]=z,way[j]=j0;}
          if(minv[j]<d)d=minv[j],k=j;
       }
       if(!k||cpu()>=end)return false;
       for(int j=0;j<=m;++j)if(used[j])u[p[j]]+=d,v[j]-=d;else if(minv[j]<FAR)minv[j]-=d;
       j0=k;
    }while(p[j0]);
    do{int k=way[j0];p[j0]=p[k];j0=k;}while(j0);
 }
 for(int j=1;j<=m;++j)out[p[j]]=j;
 ++auctions;return true;
}
struct Field{Block b[N];int m,pre,tail,off,topo[N],count[N];};
bool setup(Field&d,const Rates& f,const Plan&root,const int* perm,double end){
 d.m=f.m;d.off=f.off;d.pre=f.off?root.a[1]:0;d.tail=f.off+2*f.m<n?root.a[f.off+2*f.m+1]:0;
 const int m=d.m;int owner[N]={},used[N]={};
 for(int i=1;i<=m;++i){
   const int j=perm[i],x=f.L[i];
   if(j<1||j>m||used[j]||f.w[i][j]>=FAR)return false;
   const int y=f.R[j];
   used[j]=1;owner[x]=owner[y]=i;
   int l,r;if(!endpoints(x,y,l,r)||!slots(l,r,m,f.off))return false;
   d.b[i]={x,y,V[x].o+V[y].o,V[x].p+V[y].p,l,r,{}, {}};
   if(d.b[i].l>d.b[i].r)return false;
 }
 for(int i=1;i<=n;++i)if(owner[i])for(int j:V[i].suc){int a=owner[i],b=owner[j];if(b&&b!=a)d.b[a].next.set(b),d.b[b].need.set(a);}
 int endp=0;int left[N]={};
 for(int z=1;z<=m;++z){left[z]=d.b[z].need.count();if(!left[z])d.topo[endp++]=z;}
 for(int j=0;j<endp;++j){int x=d.topo[j];auto& b=d.b[x];
   if(b.l>b.r)return false;
   for(size_t y=b.next._Find_first();y<=size_t(m);y=b.next._Find_next(y)){
      d.b[y].l=max(d.b[y].l,b.l+1);if(!--left[y])d.topo[endp++]=y;
   }
 }
 if(endp!=m)return false;
 for(int j=m-1;j>=0;--j){int x=d.topo[j];auto& b=d.b[x];if(b.l>b.r)return false;
   for(size_t y=b.need._Find_first();y<=size_t(m);y=b.need._Find_next(y))d.b[y].r=min(d.b[y].r,b.r-1);
 }
 for(int j=1;j<=m;++j)++d.count[d.b[j].r];
 return cpu()<end;
}
bool schedule(Plan&out,const Field& d,const Rates& f,const Plan& root,int style,double end){
 int dead[N]={};copy(d.count,d.count+d.m+1,dead);Set used;
 out=root;const double G=max(1,root.g),V0=G*.000002;
 for(int t=1;t<=d.m;++t){
   if(!(t&15)&&cpu()>=end)return false;
   int bound=d.m,required=0;
   for(int i=t;i<=d.m;++i){required+=dead[i];if(required==i-t+1){bound=i;break;}if(required>i-t+1)return false;}
   int choice=0,pos=f.off+2*t-1,prev=out.a[pos-1];double top=-1e90;
   for(int j=1;j<=d.m;++j)if(!used[j]){const auto& b=d.b[j];if(b.l>t||b.r<t||b.r>bound||(b.need&~used).any())continue;
     auto e=E[prev][b.a];double z=e.g-V0*e.e;
     double err=abs(2*pos+1-f.rank[b.a]-f.rank[b.b]);
     if(style==0)z=z*.15-1450.*err;
     else if(style==1)z-=30.*err;
     else z=z*.30-6850.*b.o/max(1.,double(b.p))-55.*err;
     if(t==d.m){auto q=E[b.b][d.tail];z+=(style==1?1.:.1)*(q.g-V0*q.e);}
     if(z>top)top=z,choice=j;
   }
   if(!choice)return false;
   const auto b=d.b[choice];used.set(choice);--dead[b.r];out.a[pos]=b.a;out.a[pos+1]=b.b;
 }
 out.assess();return true;
}
bool verify(const Plan&p){
 if(p.c>B)return false;Set s;
 for(int t=1;t<=n;++t){int x=p.a[t];if(x<1||x>n||s[x]||V[x].l>t||V[x].r<t||(anc[x]&~s).any())return false;s.set(x);}return true;
}
bool evaluate(Plan&res,const Rates&f,const Plan&a,const int* assign,int methods,double end){
 ++proposed;Field z{};if(!setup(z,f,a,assign,end))return false;++structures;
 bool ok=false;double best=res.value();
 for(int k=0;k<methods&&cpu()<end;++k){Plan q;if(!schedule(q,z,f,a,k,end)||!verify(q))continue;++paidValid;
    if(q.value()>best+1.e-13){res=q;best=q.value();ok=true;}
    if(q.value()>higher+1.e-13){higher=q.value();alternate=q;}
 }
 direct+=ok;return ok;
}
bool run(Plan& out,const Plan&a,int off,int flavor,double end){
 const double start=cpu();if(n<30||end-start<.028)return false;
 Rates f;
 if(!matrix(f,a,off,flavor,min(end-.008,start+.037)))return false;
 const int m=f.m;int master[N]={},current[N]={};if(!hungarian(f,master,min(end-.006,start+.096)))return false;
 Plan best=a;for(int i=1;i<=m;++i)current[i]=i;
 evaluate(best,f,a,master,3,min(end,cpu()+.033));
 Set visited;vector<vector<int>> record;
 for(int i=1;i<=m;++i)if(!visited[i]){
   vector<int> v;for(int j=i;!visited[j];j=master[j])visited.set(j),v.push_back(j);
   if(v.size()>1)record.push_back(move(v));
 }
 cycles+=record.size();auto gain=[&](const vector<int>& v){ll z=0;for(int x:v)z+=f.w[x][x]-f.w[x][master[x]];return z/double(v.size());};
 sort(record.begin(),record.end(),[&](auto&a,auto&b){return gain(a)>gain(b);});
 for(const auto& v:record){
   if(cpu()+.003>=end)break;
   for(int x:v)current[x]=master[x];Field shape{};
   if(setup(shape,f,a,current,min(end,cpu()+.011))){++cycleGroups;evaluate(best,f,a,current,2,min(end,cpu()+.018));}
   else for(int x:v)current[x]=x;
 }
 if(cpu()+.006<end){
    vector<tuple<ll,int,int>> opts;
    for(int i=1;i<=m;++i)for(int j=i+1;j<=min(m,i+36);++j){
      ll a0=f.w[i][current[j]],b=f.w[j][current[i]];if(a0>=FAR||b>=FAR)continue;
      ll d=a0+b-f.w[i][current[i]]-f.w[j][current[j]];if(d<8000)opts.emplace_back(d,i,j);
    }
    if(opts.size()>22){nth_element(opts.begin(),opts.begin()+22,opts.end());opts.resize(22);}sort(opts.begin(),opts.end());
    for(auto [_,i,j]:opts){if(cpu()+.002>=end)break;++mutators;
      swap(current[i],current[j]);evaluate(best,f,a,current,2,min(end,cpu()+.012));swap(current[i],current[j]);}
 }
 spent+=cpu()-start;
 if(best.value()<=a.value()+1e-13)return false;
 out=best;return true;
}
}
