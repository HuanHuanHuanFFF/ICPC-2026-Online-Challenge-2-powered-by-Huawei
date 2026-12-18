namespace CollinearSwitch {
constexpr int K=253;using Bits=bitset<N>;
struct Bank{int l=0,r=0,k=0,m=0;double key=-1e90;};
int offered,complete,changed,certs,fired,closed,extraEdges,visited;
long long states;
double gain,paid;
struct Game{
 const Plan& a;Bank b;
 int role[N],pos[N],other[N],unary[K]{},deny[K][4]{};
 ll O[N]{},P[N]{},cost[K]{},carry[K]{},floor;
 Edge one[K][2]{},link[K][4]{},end[4]{};
 Game(const Plan&q,Bank c):a(q),b(c),floor(q.c){}
 bool prepare(double stop){
    fill(role,role+N,-1);
    for(int t=1;t<=n;++t){int x=a.a[t];pos[x]=other[x]=t;
       O[t]=O[t-1]+V[x].o;P[t]=P[t-1]+V[x].p;}
    ll u=0,v=0;
    for(int i=0;i<b.m;++i){
       if(!(i&15)&&cpu()>=stop)return false;
       int l=b.l+i*b.k,r=b.r+i*b.k;
       for(int j=0;j<b.k;++j){int x=a.a[l+j],y=a.a[r+j];other[x]=r+j;other[y]=l+j;role[x]=role[y]=i;
          unary[i]|=V[x].l>r+j||V[x].r<r+j||V[y].l>l+j||V[y].r<l+j;}
       ll a=O[l+b.k-1]-O[l-1],f=O[r+b.k-1]-O[r-1],c=P[l+b.k-1]-P[l-1],d=P[r+b.k-1]-P[r-1];
       ll dx=f-a,dy=d-c;
       if(u||v){if(u*dy-v*dx)return false;}else{u=dx;v=dy;}
       cost[i]=dx*(P[r-1]-P[l+b.k-1])-dy*(O[r-1]-O[l+b.k-1])+f*c-a*d;
       carry[i]=min(0LL,cost[i]);floor+=carry[i];
    }
    if(floor>B)return false;
    auto get=[&](int i,int j)->pair<int*,bool>{
       if(i+1==j)return {deny[i],false};
       if(j+1==i)return {deny[j],true};
       if(i==b.m-1&&j==0)return {deny[b.m-1],false};
       if(j==b.m-1&&i==0)return {deny[b.m-1],true};
       return {nullptr,false};
    };
    for(int x=1;x<=n;++x){
       if(!(x&15)&&cpu()>=stop)return false;
       for(int y:V[x].suc){
          int i=role[x],j=role[y];
          if(i<0&&j<0)continue;
          if(i==j){unary[i]|=other[x]>=other[y];continue;}
          if(i<0){unary[j]|=pos[x]>=other[y];continue;}
          if(j<0){unary[i]|=other[x]>=pos[y];continue;}
          auto [p,swapSide]=get(i,j);
          for(int f=0;f<2;++f)for(int g=0;g<2;++g){
             if((f?other[x]:pos[x])<(g?other[y]:pos[y]))continue;
             if(p)p[swapSide?g+2*f:f+2*g]=1;
             else if((f==1&&unary[i])||(g==1&&unary[j]))continue;
             else {++extraEdges;return false;}
          }
       }
    }
    for(int t=1;t<n;++t){
       int x=a.a[t],y=a.a[t+1],i=role[x],j=role[y];
       if(i<0&&j<0)continue;
       int x1=a.a[other[x]],y1=a.a[other[y]];
       Edge z=E[x][y];
       if(i==j){one[i][1]=one[i][1]+E[x1][y1]-z;continue;}
       if(i<0){one[j][1]=one[j][1]+E[x][y1]-z;continue;}
       if(j<0){one[i][1]=one[i][1]+E[x1][y]-z;continue;}
       Edge* w=i+1==j?link[i]:(i==b.m-1&&j==0?end:nullptr);
       if(!w)return false;
       w[1]=w[1]+E[x1][y]-z;w[2]=w[2]+E[x][y1]-z;w[3]=w[3]+E[x1][y1]-z;
    }
    return true;
 }
 struct Label{ll c;int g,r,h;};
 struct Back{int old;unsigned char mode;};
 static bool better(const Label&a,const Label&b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
 bool solve(Plan&out,double stop){
    if(!prepare(stop))return false;
    array<int,K> pick{};
    double top=a.value()+1.e-13;
    bool did=false,perfect=true;
    for(int f=0;f<2;++f){
       if(unary[0]&&f)continue;
       vector<Back> path;path.reserve(b.m*4);path.push_back({-1,(unsigned char)f});
       vector<Label> cur[2],nxt[2];ll money=B-floor;
       ll c=(f?cost[0]:0)-carry[0];
       if(c>money)continue;
       cur[f].push_back({c,a.g+one[0][f].g,a.e+one[0][f].e,0});
       unsigned loops=0;bool okay=true;
       for(int i=1;i<b.m&&okay;++i){
          if(cpu()+.0008>=stop){okay=false;break;}
          nxt[0].clear();nxt[1].clear();
          for(int t=0;t<2&&okay;++t){
             if(t&&unary[i])continue;
             ll dc=(t?cost[i]:0)-carry[i];
             for(int last=0;last<2&&okay;++last){
                if(deny[i-1][last+2*t])continue;
                Edge e=one[i][t]+link[i-1][last+2*t];
                for(auto u:cur[last]){
                   if(u.c+dc>money)continue;
                   Label v{u.c+dc,u.g+e.g,u.r+e.e,u.h};
                   ++states;
                   bool living=true;
                   for(auto q:nxt[t]){
                      if(!(++loops&2047)&&cpu()+.0006>=stop){okay=false;break;}
                      if(better(q,v)){living=false;break;}
                   }
                   if(!okay)break;
                   if(!living)continue;
                   auto& q=nxt[t];
                   for(size_t j=0;j<q.size();)if(better(v,q[j])){q[j]=q.back();q.pop_back();}else ++j;
                   q.push_back(v);
                   if(q.size()>7500){okay=false;break;}
                }
             }
          }
          if(!okay)break;
          if(path.size()+nxt[0].size()+nxt[1].size()>285000){okay=false;break;}
          for(int t=0;t<2;++t){
             for(auto& q:nxt[t]){
                path.push_back({q.h,(unsigned char)t});q.h=path.size()-1;
             }
             swap(cur[t],nxt[t]);
          }
       }
       if(!okay){perfect=false;continue;}
       for(int last=0;last<2;++last){
          int k=last+2*f;if(deny[b.m-1][k])continue;
          auto d=end[k];
          for(auto v:cur[last]){
             if(v.g+d.g<=0)continue;
             const double z=log(double(v.g+d.g))-(floor+v.c)*invB-.000002*(v.r+d.e);
             if(z<=top)continue;
             top=z;did=true;int h=v.h;
             for(int i=b.m-1;i>=0;--i){pick[i]=path[h].mode;h=path[h].old;}
          }
       }
    }
    complete+=perfect;
    if(!did)return false;
    int count=0;Plan q=a;
    for(int i=0;i<b.m;++i)if(pick[i]){
       ++count;for(int j=0;j<b.k;++j)swap(q.a[b.l+i*b.k+j],q.a[b.r+i*b.k+j]);
    }
    q.assess();
    if(q.c>B||abs(q.value()-top)>1.e-12)return false;
    Bits vis;for(int t=1;t<=n;++t){
       int x=q.a[t];if(t<V[x].l||t>V[x].r||(anc[x]&~vis).any())return false;vis.set(x);
    }
    changed=max(changed,count);closed+=count==b.m;++fired;out=q;return true;
 }
};
vector<Bank> choose(const Plan&a,double end){
 ll O[N]{},P[N]{};
 for(int t=1;t<=n;++t){int x=a.a[t];O[t]=O[t-1]+V[x].o;P[t]=P[t-1]+V[x].p;}
 vector<Bank> list;
 for(int k:{1,2,3,5,8})for(int m:{n/(2*k),min(112,n/(2*k)),min(36,n/(2*k))}){
    if(m<19||cpu()>=end)continue;
    int span=k*m;Bank best;
    const int grid=max(1,n/15);
    for(int l=1;l+2*span-1<=n;l+=grid){
       if(cpu()>=end)break;
       for(int r=l+span;r+span-1<=n;r+=grid){
          ll u=0,v=0;bool ok=true;
          for(int i=0;i<m;++i){int x=l+i*k,y=r+i*k;
             ll a=O[y+k-1]-O[y-1]-O[x+k-1]+O[x-1],b=P[y+k-1]-P[y-1]-P[x+k-1]+P[x-1];
             if(u||v){if(u*b-v*a){ok=false;break;}}else u=a,v=b;
          }
          if(!ok)continue;
          int good=0;
          for(int i=0;i<m;++i){bool legal=true;
             for(int j=0;j<k;++j){
                int x=l+i*k+j,y=r+i*k+j,u=a.a[x],v=a.a[y];
                legal&=y>=V[u].l&&y<=V[u].r&&x>=V[v].l&&x<=V[v].r;
             }
             good+=legal;
          }
          if(good<3)continue;
          double z=good*1.4+(r-l)*.005;
          if(z>best.key)best={l,r,k,m,z};
       }
    }
    if(best.l&&none_of(list.begin(),list.end(),[&](Bank v){return v.l==best.l&&v.r==best.r&&v.k==best.k&&v.m==best.m;}))list.push_back(best);
 }
 sort(list.begin(),list.end(),[](Bank a,Bank b){return a.key>b.key;});
 return list;
}
bool run(Plan&out,const Plan&a,double stop){
 if(n<48||cpu()+.015>=stop)return false;
 const double t=cpu();auto plans=choose(a,min(stop-.009,t+.031));
 bool got=false;double best=a.value();
 for(auto& b:plans){
    if(cpu()+.002>=stop)break;
    ++offered;Game g(a,b);Plan q;
    if(g.solve(q,min(stop,cpu()+.033))&&q.value()>best+1.e-13){
       best=q.value();out=q;got=true;
    }
 }
 if(got)gain=max(gain,best-a.value());
 paid+=cpu()-t;return got;
}
}
