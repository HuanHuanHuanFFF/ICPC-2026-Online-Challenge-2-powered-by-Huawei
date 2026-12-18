namespace Rotor {
struct Twine{int x,y,a,link;ll cost[2];Edge e[2];};
struct Label{ll c;int g,r,path;};
struct Rope{int path,orient;};
int domains,patterns,arcs,dom,caps,loops,wins;double spent,gain;
bool may(const Plan& a,int t){
 int x=a.a[t],y=a.a[t+1];
 return t+1<=V[x].r&&t>=V[y].l&&!desc[x][y];
}
bool tie(const Label&a,const Label&b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
double target(const Label&a){return (a.g==0&&n>1?-60.:log(double(max(1,a.g))))-invB*a.c-.000002*a.r;}
bool polish(Plan& out,const Plan&a,const vector<int>&p,int cap,double end){
 const double start=cpu();if(p.empty()||end-start<.0019)return false;
 const int m=p.size();Twine h[N]{};if(m>=N-2)return false;
 for(int i=0;i<m;++i){
   const int t=p[i];if(t<1||t+1>n||(i&&p[i-1]+2>t)||!may(a,t))return false;
   auto&h0=h[i];h0.x=a.a[t];h0.y=a.a[t+1];h0.a=t;h0.link=i&&p[i-1]+2==t;
   h0.cost[1]=ll(V[h0.y].o)*V[h0.x].p-ll(V[h0.x].o)*V[h0.y].p;
 }
 ll mincost[N]={};for(int i=m;i--;){mincost[i]=mincost[i+1]+min(0LL,h[i].cost[1]);}
 int G=a.g,R=a.e;
 for(int i=0;i<m;++i){
    auto&h0=h[i];const int t=h0.a,x=h0.x,y=h0.y;h0.e[0]=E[x][y];h0.e[1]=E[y][x];
    if(!h0.link){h0.e[0]=h0.e[0]+E[a.a[t-1]][x];h0.e[1]=h0.e[1]+E[a.a[t-1]][y];}
    if(i+1==m||!h[i+1].link){h0.e[0]=h0.e[0]+E[y][a.a[t+2]];h0.e[1]=h0.e[1]+E[x][a.a[t+2]];}
    G-=h0.e[0].g;R-=h0.e[0].e;
    if(h0.link){auto z=E[h[i-1].y][x];G-=z.g;R-=z.e;}
 }
 vector<Rope> path{{0,-1}};path.reserve(2048);
 vector<Label> a0[2],b[2];a0[0].push_back({a.c,G,R,0});int records=0;++domains;patterns+=m;
 int ans=0;double base=a.value(),best=base;Label saved{};
 for(int i=0;i<m;++i){
   if(cpu()>=end||path.size()>145000)return false;
   b[0].clear();b[1].clear();auto u=h[i];
   const double scale=max(1,a.g);
   for(int f=0;f<2;++f){
      for(int t=0;t<2;++t){
         auto e=u.e[f];if(u.link)e=e+E[t?h[i-1].x:h[i-1].y][f?u.y:u.x];
         for(auto l:a0[t]){
            l.c+=u.cost[f];if(l.c+mincost[i+1]>B)continue;
            l.g+=e.g;l.r+=e.e;++arcs;
            if(i+1==m){
               double v=target(l);if(v<best+1.e-13)continue;
               best=v;saved=l;ans=path.size();path.push_back({l.path,f});++records;continue;
            }
            bool skip=false;
            for(auto z:b[f])if(tie(z,l)){skip=true;++dom;break;}
            if(skip)continue;
            size_t k=0;for(const auto& z:b[f])if(!tie(l,z))b[f][k++]=z;b[f].resize(k);b[f].push_back(l);
         }
      }
      if(cap&&int(b[f].size())>cap){
         auto ids=vector<int>(b[f].size());iota(ids.begin(),ids.end(),0);vector<char> seen(ids.size());vector<Label> pack;
         for(int z=0;z<5;++z){
           double fee=(z==0?.23:z==1?.77:z==2?1.4:z==3?4.:241.)*scale*invB,rr=scale*.000002*(z==3?.4:1.);
           auto merit=[&](int k){auto t=b[f][k];return t.g-fee*t.c-rr*t.r;};
           const int maxset=(cap+4)/5;
           const int h0=min(int(ids.size()),maxset+int(pack.size()));
           if(h0<int(ids.size()))nth_element(ids.begin(),ids.begin()+h0,ids.end(),[&](int a,int b0){return merit(a)>merit(b0);});
           sort(ids.begin(),ids.begin()+h0,[&](int a,int b0){return merit(a)>merit(b0);});
           for(int k=0,g=0;k<h0&&g<maxset&&int(pack.size())<cap;++k)if(!seen[ids[k]]){
              pack.push_back(b[f][ids[k]]);seen[ids[k]]=1;++g;
           }
         }
         caps+=int(b[f].size())-pack.size();b[f].swap(pack);
      }
      for(auto&v:b[f]){path.push_back({v.path,f});v.path=path.size()-1;}
   }
   a0[0].swap(b[0]);a0[1].swap(b[1]);++loops;
 }
 spent+=cpu()-start;
 if(!ans)return false;
 out=a;for(int i=m;i--;){if(!ans)return false;auto x=path[ans];if(x.orient)swap(out.a[p[i]],out.a[p[i]+1]);ans=x.path;}
 out.assess();
 if(ans||out.c>B||out.c!=saved.c||out.g!=saved.g||out.e!=saved.r)return false;
 wins+=records;gain=max(gain,best-base);return true;
}
vector<int> choose(const Plan&a,int flavor){
 const double G=max(1,a.g),risk=G*.000002,fee=G*invB;double v[N]={};bool yes[N]={};
 auto quality=[&](int x,int y){auto e=E[x][y];return e.g-e.e*risk;};
 for(int i=n-1;i>=1;--i){
   v[i]=v[i+1];if(!may(a,i))continue;
   const int x=a.a[i],y=a.a[i+1],z=a.a[i-1],t=a.a[i+2];
   ll cost=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
   double delta=quality(z,y)+quality(y,x)+quality(x,t)-quality(z,x)-quality(x,y)-quality(y,t)-fee*cost;
   if(flavor==1)delta=-1.;
   else if(flavor==0)delta=max(-17000.,delta);
   else if(flavor==2)delta=max(-17000.,min(17000.,delta))-.34*abs(quality(y,x)-quality(x,y));
   delta+=18500.;
   if(delta+v[i+2]>v[i]+1.e-9)yes[i]=true,v[i]=delta+v[i+2];
 }
 vector<int> p;for(int i=1;i<n;++i)if(yes[i])p.push_back(i),++i;
 return p;
}
bool run(Plan&out,const Plan&a,int flavor,double end){
 if(n<17||cpu()+.009>=end)return false;
 vector<int> p=choose(a,flavor);return p.size()>2&&polish(out,a,p,30,end);
}
}
