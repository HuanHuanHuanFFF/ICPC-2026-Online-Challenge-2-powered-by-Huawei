namespace ShadowFrontier {
struct Proposal{int x=0,from=0,to=0;double v=-1e9;ll fee=0;};
int tested,eligible,complete,taken,travels,longest,ranked,lockTry,lockBuilt,locksWon;
double lifted,paid,nesting;
struct Window{
 int l[N],r[N];
 Window(const Plan& a,const vector<Proposal>& P,int half,bool hard){
    for(int t=1;t<=n;++t){
       int x=a.a[t];l[x]=V[x].l;r[x]=V[x].r;
       V[x].l=max(l[x],t-half);V[x].r=min(r[x],t+half);
    }
    for(auto& p:P)if(p.x){
        int x=p.x;V[x].l=max(l[x],min(p.from,p.to)-half);
        V[x].r=min(r[x],max(p.from,p.to)+half);
    }
    if(hard&&!P.empty()){
       auto p=P[0];int x=p.x,mid=(p.from+p.to)/2;
       if(p.to<p.from)V[x].r=min(V[x].r,mid);
       if(p.to>p.from)V[x].l=max(V[x].l,mid+1);
    }
 }
 ~Window(){for(int x=1;x<=n;++x)V[x].l=l[x],V[x].r=r[x];}
};
vector<Proposal> suggest(const Plan&a,const Plan&s,double until,int half){
 int p[N],q[N],l[N],r[N],L[N]{},R[N]{};ll O[N]{},P[N]{};
 for(int t=1;t<=n;++t){
    int x=a.a[t];p[x]=t;q[s.a[t]]=t;
    O[t]=O[t-1]+V[x].o;P[t]=P[t-1]+V[x].p;
    L[t]=L[t-1]+(V[x].l==t);R[t]=R[t-1]+(V[x].r==t);
 }
 for(int x=1;x<=n;++x){
    l[x]=V[x].l;r[x]=V[x].r;
    for(int y:V[x].pre)l[x]=max(l[x],p[y]-half+1);
    for(int y:V[x].suc)r[x]=min(r[x],p[y]+half-1);
 }
 vector<Proposal> pool;p[0]=0;
 const double mass=max(1,a.g),price=mass*invB;
 for(int t=1;t<=n;++t){
   if((t&15)==0&&cpu()>=until)break;
   int x=a.a[t],b=a.a[t-1],c=a.a[t+1];
   const Edge orig=E[b][c]-E[b][x]-E[x][c];
   Proposal top,bottom;
   for(int u=l[x];u<=r[x];++u)if(abs(u-t)>max(7,n/32)){
       int j=u<t?u-1:u,i=u<t?u:u+1;
       Edge z=orig+E[a.a[j]][x]+E[x][a.a[i]]-E[a.a[j]][a.a[i]];
       ll c0=u<t?ll(V[x].o)*(P[t-1]-P[u-1])-ll(V[x].p)*(O[t-1]-O[u-1]):
                  ll(V[x].p)*(O[u]-O[t])-ll(V[x].o)*(P[u]-P[t]);
       int bad=u<t?R[t-1]-R[u-1]:L[u]-L[t];
       double scout=.00022*(abs(t-q[x])-abs(u-q[x]));
       double score=(z.g-price*c0-.000002*mass*z.e)/mass-.00032*bad+scout+.004*abs(u-t)/n;
       if(score>top.v)top={x,t,u,score,c0};
       double cscore=score-.75*price*c0/mass;
       if(cscore>bottom.v)bottom={x,t,u,cscore,c0};
   }
   if(top.x)pool.push_back(top);
   if(bottom.x&&bottom.to!=top.to)pool.push_back(bottom);
 }
 vector<Proposal> ans;
 int lim=3;ranked+=pool.size();
 for(int k=0;k<lim;++k){
    Proposal v;double bv=-1.e90;
    for(auto w:pool){
       bool okay=true;
       for(auto z:ans)if(w.x==z.x)okay=false;
       if(!okay)continue;
       double s=w.v;
       for(auto z:ans){
          s-=.008/(1.+abs(w.from-z.from)+abs(w.to-z.to));
          if(w.fee<0&&z.fee>0)s+=.0009;
       }
       if(s>bv)bv=s,v=w;
    }
    if(v.x)ans.push_back(v);else break;
 }
 return ans;
}
bool run(Plan& q,const Plan& a,const Plan& scout,double stop,bool locked){
 if(cpu()+.018>=stop||n<22)return false;
 const double start=cpu();++tested;
 auto trace=suggest(a,scout,start+.027,3);
#ifdef SHADOW_LOCAL
 trace.clear();
#endif
 if(locked&&trace.empty())return false;
 eligible+=!trace.empty();bool ok;
 {
    Window hold(a,trace,3,locked);
    ok=SlidingFees::compute(q,locked?nullptr:&a,stop);
 }
 paid+=cpu()-start;
 if(!ok)return false;
 ++complete;
 int pos[N];for(int t=1;t<=n;++t)pos[a.a[t]]=t;
 for(auto p:trace)for(int t=1;t<=n;++t)if(q.a[t]==p.x){
    int dist=abs(t-pos[p.x]);travels+=dist>=8;longest=max(longest,dist);break;
 }
 lifted=max(lifted,q.value()-a.value());return true;
}
}
