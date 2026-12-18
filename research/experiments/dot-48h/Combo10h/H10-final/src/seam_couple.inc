namespace SeamCouple {
struct Jump{int i=0,j=0;ll c=0;Edge e{};double v=-1e60;};
constexpr int Keep=6;
struct Menu{Jump a[Keep];int n=0;};
int tried,completed,taken,joint,behindBoth,overspent,valid,largest;
long long offers,combos;
double gain,spent;
void add(Menu& q,Jump v){
 int z=min(q.n,Keep-1);
 if(q.n==Keep&&v.v<=q.a[z].v)return;
 while(z&&v.v>q.a[z-1].v)q.a[z]=q.a[z-1],--z;
 q.a[z]=v;q.n=min(Keep,q.n+1);
}
Edge delta(const Plan& a,int t,int y,bool left){
 int x=a.a[t];
 return left?E[a.a[t-1]][y]-E[a.a[t-1]][x]:E[y][a.a[t+1]]-E[x][a.a[t+1]];
}
Jump local(const Plan& a,const ll* o,const ll* p,int i,int j){
 int x=a.a[i],y=a.a[j];
 ll fee=ll(V[y].o-V[x].o)*(p[j-1]-p[i])+ll(V[x].p-V[y].p)*(o[j-1]-o[i])
                                      +ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
 auto z=delta(a,i,y,true)+delta(a,i,y,false)+delta(a,j,x,true)+delta(a,j,x,false);
 return {i,j,fee,z};
}
pair<ll,Edge> mix(const Plan&a,const Jump&x,const Jump&y){
 ll c=x.c+y.c;auto e=x.e+y.e;
 int a0[2]={x.i,x.j},b0[2]={y.i,y.j};
 for(int i=0;i<2;++i)for(int j=0;j<2;++j){
    const int p=a0[i],q=b0[j];
    int x0=a.a[p],x1=a.a[a0[i^1]],y0=a.a[q],y1=a.a[b0[j^1]];
    if(p<q){
       c+=ll(V[x1].o-V[x0].o)*(V[y1].p-V[y0].p);
       if(q==p+1)e=e+E[x1][y1]-E[x1][y0]-E[x0][y1]+E[x0][y0];
    }else{
       c+=ll(V[y1].o-V[y0].o)*(V[x1].p-V[x0].p);
       if(p==q+1)e=e+E[y1][x1]-E[y1][x0]-E[y0][x1]+E[y0][x0];
    }
 }
 return {c,e};
}
double value(ll c,int g,int e){
 if(!g)return -60.-c*invB-.000002*e;
 return log(double(g))-c*invB-.000002*e;
}
bool clash(const Jump& x,const Jump& y){return x.i==y.i||x.i==y.j||x.j==y.i||x.j==y.j;}
bool run(Plan&out,const Plan&a,double stop){
 if(n<18||cpu()+.005>=stop)return false;
 const double t=cpu();++tried;
 Menu left[N],right[N];ll O[N]{},P[N]{};
 const int jump=max(5,n/31);const double mass=max(1,a.g),rho=.000002*mass,slope=mass*invB;
 auto edges=[&](Edge e){return e.g-rho*e.e;};
 for(int i=1;i<=n;++i){O[i]=O[i-1]+V[a.a[i]].o;P[i]=P[i-1]+V[a.a[i]].p;}
 for(int i=1;i<=n-jump;++i){
    if((i&7)==0&&cpu()+.001>=stop)break;
    int x=a.a[i];
    for(int j=i+jump;j<=n;++j){
       int y=a.a[j];
       if(V[x].l>j||j>V[x].r||V[y].l>i||i>V[y].r||anc[x][y]||desc[x][y])continue;
       Jump z=local(a,O,P,i,j);++offers;
       double score=edges(z.e)-slope*z.c;
       z.v=score-edges(delta(a,i,y,true));add(left[i],z);
       z.v=score-edges(delta(a,i,y,false));add(right[i],z);
       z.v=score-edges(delta(a,j,x,true));add(left[j],z);
       z.v=score-edges(delta(a,j,x,false));add(right[j],z);
    }
 }
 const double old=a.value();double best=old+1.e-13;bool got=false;
 for(int i=1;i<n;++i){
    if((i&15)==0&&cpu()+.0006>=stop)break;
    for(int u=0;u<right[i].n;++u)for(int v=0;v<left[i+1].n;++v){
       auto x=right[i].a[u],y=left[i+1].a[v];
       if(clash(x,y))continue;
       ++combos;
       auto [fee, e]=mix(a,x,y);const ll c=a.c+fee;
       if(c>B)continue;
       bool xbad=a.c+x.c>B||value(a.c+x.c,a.g+x.e.g,a.e+x.e.e)<=old+1.e-13;
       bool ybad=a.c+y.c>B||value(a.c+y.c,a.g+y.e.g,a.e+y.e.e)<=old+1.e-13;
       if(!xbad&&!ybad)continue;
       double final=value(c,a.g+e.g,a.e+e.e);if(final<=best)continue;
       Plan q=a;swap(q.a[x.i],q.a[x.j]);swap(q.a[y.i],q.a[y.j]);q.assess();
       if(q.c!=c||q.g!=a.g+e.g||q.e!=a.e+e.e)continue;
       bool okay=true;bitset<N> seen;
       for(int t=1;t<=n;++t){
          int z=q.a[t];
          if(t<V[z].l||t>V[z].r||(anc[z]&~seen).any()){okay=false;break;}
          seen.set(z);
       }
       if(!okay)continue;
       ++valid;
       largest=max(largest,max(x.j-x.i,y.j-y.i));
       behindBoth+=xbad&&ybad;overspent+=a.c+x.c>B||a.c+y.c>B;
       best=final;out=q;got=true;
    }
 }
 ++completed;
 spent+=cpu()-t;
 if(got){++joint;gain=max(gain,out.value()-old);}
 return got;
}
}
