namespace MomentPairs {
struct Trio {ll c=0;int g=0,r=0;};
int windows,candidates,balanced,feasible,confirmed,discarded,geom,sideShift,coupled;
double gain,spend;
struct View {
 const Plan& a;
 ll P[N]={},O[N]={};int pos[N]={},L[N]={},R[N]={};
 View(const Plan& q):a(q){
    for(int i=1;i<=n;++i){int x=a.a[i];pos[x]=i;P[i]=P[i-1]+V[x].p;O[i]=O[i-1]+V[x].o;}
    for(int x=1;x<=n;++x){L[x]=V[x].l;R[x]=V[x].r;
       for(int y:V[x].pre)L[x]=max(L[x],pos[y]+1);
       for(int y:V[x].suc)R[x]=min(R[x],pos[y]-1);
    }
 }
 bool joint(const array<int,4>& p)const{
    for(int i=0;i<4;++i)for(int j=i+1;j<4;++j){
       int x=a.a[p[i]],y=a.a[p[j]];
       if(anc[x][y]||anc[y][x])return false;
    }
    return true;
 }
 bool fit(const array<int,4>& p,const array<int,4>& q) const{
    for(int i=0;i<4;++i)if(q[i]<1||q[i]>n||L[q[i]]>p[i]||R[q[i]]<p[i])return false;
    return true;
 }
 Trio delta(const array<int,4>&p,const array<int,4>&q)const{
    ll o[4],v[4];int old[4];
    for(int i=0;i<4;++i)old[i]=a.a[p[i]];
    for(int i=0;i<4;++i){
       o[i]=O[p[i]-1];v[i]=P[n]-P[p[i]];
       for(int j=0;j<4;++j)if(p[j]<p[i])o[i]-=V[old[j]].o;else if(p[j]>p[i])v[i]-=V[old[j]].p;
    }
    Trio z;
    for(int i=0;i<4;++i)z.c+=o[i]*(V[q[i]].p-V[old[i]].p)+v[i]*(V[q[i]].o-V[old[i]].o);
    for(int i=0;i<4;++i)for(int j=i+1;j<4;++j){
       int l=i,r=j;if(p[l]>p[r])swap(l,r);
       z.c+=ll(V[q[l]].o)*V[q[r]].p-ll(V[old[l]].o)*V[old[r]].p;
    }
    int edge[8],b=0;
    for(int t:p)for(int s:{t-1,t})if(s>=0&&s<n&&find(edge,edge+b,s)==edge+b)edge[b++]=s;
    auto at=[&](int b){for(int i=0;i<4;++i)if(p[i]==b)return q[i];return a.a[b];};
    for(int v=0;v<b;++v){
       int b0=edge[v];Edge e=E[at(b0)][at(b0+1)]-E[a.a[b0]][a.a[b0+1]];z.g+=e.g;z.r+=e.e;
    }
    return z;
 }
};
struct Duo{int i,j,O,P;ll code;double merit;};
ll key(int o,int p){return (ll(o+4)<<16)+p+4;}
vector<int> eligible(const View&v,int cut,bool left){
 vector<pair<double,int>> pts;
 for(int p=1;p<=n;++p){
    if((p<=cut)!=left)continue;
    int x=v.a.a[p];
    int cross=left?v.R[x]-cut:cut+1-v.L[x];
    if(cross<=0)continue;
    const int ln=p>1?v.a.a[p-1]:0,rn=p<n?v.a.a[p+1]:0;
    const double merit=log1p(cross)+.28*log1p(v.R[x]-v.L[x])+.06*log1p(abs(p-cut))
             -.0000012*(E[ln][x].g+E[x][rn].g);
    pts.push_back({merit,p});
 }
 sort(pts.rbegin(),pts.rend());vector<int> v0;
 for(int i=0;i<min(82,int(pts.size()));++i)v0.push_back(pts[i].second);
 return v0;
}
vector<Duo> pairs(const View&v,const vector<int>&p,int bo,int bp,bool other){
 vector<Duo> z;
 for(size_t i=0;i<p.size();++i)for(size_t j=0;j<i;++j){
    int l=min(p[i],p[j]),r=max(p[i],p[j]),x=v.a.a[l],y=v.a.a[r];
    if(anc[x][y]||anc[y][x])continue;
    const int S=V[x].o+V[y].o,P=V[x].p+V[y].p;
    const double merit=1.1*(r-l==1)+.24*log1p(min(v.R[x]-v.L[x],v.R[y]-v.L[y]))-.009*(r-l);
    z.push_back({l,r,S,P,key(S/bo,P/bp),merit});
 }
 if(other)sort(z.begin(),z.end(),[](auto&x,auto&y){return x.code==y.code?x.merit>y.merit:x.code<y.code;});
 else sort(z.begin(),z.end(),[](auto&x,auto&y){return x.merit>y.merit;});
 return z;
}
double val(ll c,int g,int r){return (g==0&&n>1?-60.:log(double(max(1,g))))-c*invB-.000002*r;}
bool run(Plan&out,const Plan&a,double stop){
 if(n<28||cpu()+.001>=stop)return false;
 const double start=cpu();const View v(a);
 Plan best=a;const int bo=1450,bp=300;
 for(double slide:{.50,.36,.64,.24,.76,.42,.58}){
    if(cpu()+.0011>=stop)break;
    int c=clamp(int(round(slide*n)),1,n-1);auto X=eligible(v,c,true),Y=eligible(v,c,false);
    if(X.size()<2||Y.size()<2)continue;
    ++windows;auto L=pairs(v,X,bo,bp,false),R=pairs(v,Y,bo,bp,true);
    int steps=0;
    for(auto& x:L){
       if(steps>=1450||cpu()+.0004>=stop)break;
       for(int vi=-1;vi<=1&&steps<1450;++vi)for(int vj=-1;vj<=1&&steps<1450;++vj){
          ll k=key(x.O/bo+vi,x.P/bp+vj);
          auto e=lower_bound(R.begin(),R.end(),k,[](auto&h,ll k){return h.code<k;});
          int row=0;
          for(;e!=R.end()&&e->code==k&&row<8&&steps<1450;++e,++row){
             ++steps;
             if(abs(e->O-x.O)>2*bo||abs(e->P-x.P)>2*bp)continue;
             const array<int,4> p{x.i,x.j,e->i,e->j};
             if(!v.joint(p))continue;
             const bool match=e->O==x.O&&e->P==x.P;balanced+=match;
             for(int q0:{0,1})for(int q1:{0,1}){
                const array<int,4> y{a.a[p[2+q0]],a.a[p[3-q0]],a.a[p[q1]],a.a[p[1-q1]]};
                ++candidates;if(!v.fit(p,y))continue;++geom;
                Trio t=v.delta(p,y);if(a.c+t.c>B)continue;
                ++feasible;double w=val(a.c+t.c,a.g+t.g,a.e+t.r);
                if(w<=best.value()+1.e-13)continue;
                Plan q=a;for(int j=0;j<4;++j)q.a[p[j]]=y[j];q.assess();
                if(q.c!=a.c+t.c||q.g!=a.g+t.g||q.e!=a.e+t.r||!AffineLease::validate(q)){++discarded;continue;}
                best=q;++confirmed;
                double stronger=a.value();
                if(q0==q1){
                   const array<int,4> first{y[0],a.a[p[1]],q0?a.a[p[2]]:y[2],q0?y[3]:a.a[p[3]]};
                   const array<int,4> second{a.a[p[0]],y[1],q0?y[2]:a.a[p[2]],q0?a.a[p[3]]:y[3]};
                   for(auto z:{first,second})if(v.fit(p,z)){
                      Trio d=v.delta(p,z);if(a.c+d.c<=B)stronger=max(stronger,val(a.c+d.c,a.g+d.g,a.e+d.r));
                   }
                   coupled+=w>stronger+1.e-13;
                }
                sideShift=max(sideShift,min(p[2]-p[1],p[3]-p[0]));
             }
          }
       }
    }
 }
 spend+=cpu()-start;if(best.value()<=a.value()+1.e-13)return false;
 out=best;gain=max(gain,out.value()-a.value());return true;
}
}
