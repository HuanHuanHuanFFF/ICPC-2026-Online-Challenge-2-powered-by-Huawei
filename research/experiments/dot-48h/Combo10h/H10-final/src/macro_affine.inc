namespace MacroAffine {
using Master=AffineLease::Problem;
constexpr int K=AffineLease::WIDE;
struct Slab{
 int p=0,lo=0,hi=0,len=0,inside=0,risk=0;
 ll O=0,P=0;bitset<N> need,ban;
};
int calls,groups,shots,adopted,checked,changed,exact,maxLength,maxSites,shifts;
double lift,paid;
vector<Slab> extract(const Plan&a,int len,const AffineLease::Cursor& C){
 vector<Slab> shapes;
 for(int l=1;l+len-1<=n;++l){
    Slab b;b.p=l;b.len=len;b.lo=1;b.hi=n-len+1;
    for(int t=0;t<len;++t){
       int j=l+t,x=a.a[j];b.need.set(x);b.ban|=anc[x]|desc[x];b.O+=V[x].o;b.P+=V[x].p;
       if(t)b.inside+=E[a.a[j-1]][x].g,b.risk+=E[a.a[j-1]][x].e;
       b.lo=max(b.lo,V[x].l-t);b.hi=min(b.hi,V[x].r-t);
       for(int y:V[x].pre)if(C.p[y]<l||C.p[y]>=l+len)b.lo=max(b.lo,C.p[y]+1-t);
       for(int y:V[x].suc)if(C.p[y]<l||C.p[y]>=l+len)b.hi=min(b.hi,C.p[y]-1-t);
    }
    b.ban&=~b.need;
    if(b.lo<=l&&l<=b.hi)shapes.push_back(b);
 }
 return shapes;
}
ll det(const Slab&x,const Slab&y){return x.O*y.P-y.O*x.P;}
struct Lease{
 Master h;vector<Slab> node;int len=0;
 bool make(const Plan&a,vector<Slab> bundle){
    if(bundle.size()<2||bundle.size()>K)return false;
    sort(bundle.begin(),bundle.end(),[](const auto&x,const auto&y){return x.p<y.p;});
    node=move(bundle);h.nK=node.size();len=node[0].len;bitset<N> cover,selected;
    int last0=-1;
    for(auto&x:node){
       if(x.len!=len||x.p<=last0||((x.need|x.ban)&cover).any())return false;
       cover|=x.need;last0=x.p+len;
       for(int z=x.p;z<x.p+len;++z)selected.set(z);
    }
    ll so[N]={},sp[N]={},u[K];
    for(int j=1;j<=n;++j){so[j]=so[j-1];sp[j]=sp[j-1];if(!selected[j])so[j]+=V[a.a[j]].o,sp[j]+=V[a.a[j]].p;}
    for(int i=0;i<h.nK;++i)u[i]=det(node[i],node.front());
    for(int i=0;i<h.nK;++i)for(int j=0;j<h.nK;++j){
       const auto&x=node[i];int q=node[j].p,e=q+len-1,row=x.p;
       int prev=q>1?a.a[q-1]:0,next=e<n?a.a[e+1]:0;
       h.can[i][j]=x.lo<=q&&q<=x.hi;
       h.F[i][j]=so[q-1]*x.P+(sp[n]-sp[e])*x.O-j*u[i];
       Edge k=E[prev][a.a[row]]+E[a.a[row+len-1]][next];
       h.G[i][j]=k.g;h.R[i][j]=k.e;h.ex[i][j]=det(x,node[j])-u[i]+u[j];
    }
    for(int i=0;i<h.nK;++i)for(int j=i+1;j<h.nK;++j){
       int firstj=h.nK,lasti=-1;
       for(int v=0;v<h.nK;++v){if(h.can[i][v])lasti=v;if(h.can[j][v])firstj=min(firstj,v);}
       if(firstj<lasti)h.lower+=min(0LL,-h.ex[i][j]),h.upper+=max(0LL,-h.ex[i][j]);
    }
    return true;
 }
 bool dispatch(Plan&out,const Plan&a,const int to[],bool requireBudget=true)const{
    Plan q=a;ll c=0;int g=0,r=0,moved=0;bitset<K> used;
    for(int i=0;i<h.nK;++i){
       int j=to[i];if(j<0||j>=h.nK||used[j]||!h.can[i][j])return false;
       used.set(j);const auto&x=node[i];const auto&y=node[j];
       for(int t=0;t<len;++t)q.a[y.p+t]=a.a[x.p+t];
       c+=h.F[i][j]-h.F[i][i];g+=h.G[i][j]-h.G[i][i];r+=h.R[i][j]-h.R[i][i];
       moved+=i!=j;
    }
    if(requireBudget&&a.c+c+h.lower>B)return false;
    q.assess();
    if(q.g-a.g!=g||q.e-a.e!=r||q.c-a.c-c<h.lower||q.c-a.c-c>h.upper)return false;
    if(requireBudget&&!AffineLease::validate(q))return false;
    out=q;++checked;
    if(moved){++changed;shifts=max(shifts,moved*len);}
    return true;
 }
};
vector<Slab> group(const vector<Slab>& own,int len,int style){
 vector<pair<double,int>> ids;
 int center=(style%5+1)*n/6;
 for(int i=0;i<int(own.size());++i){
    const auto&x=own[i];
    if(x.hi-x.lo<1||abs(x.p-center)>(style%3==0?n:max(25,n/4+3*len)))continue;
    const double quality=(x.inside-.000002*2.e6*x.risk)*1.e-5/max(1,len-1);
    const double v=1.3*log1p(x.hi-x.lo)+.2*quality+.15*log1p(min(x.hi-x.p,x.p-x.lo))-.005*abs(x.p-center);
    ids.push_back({v,i});
 }
 sort(ids.rbegin(),ids.rend());
 bitset<N> used,guard;vector<Slab> take;
 for(auto [_,i]:ids){
    auto&x=own[i];
    if(((x.need|x.ban)&used).any())continue;
    bool ok=true;for(int k=x.p;k<x.p+len;++k)if(guard[k]){ok=false;break;}
    if(!ok)continue;
    if(style%3!=0&&!take.empty()){
       bool any=false;
       for(auto&y:take)if((x.lo<=y.p&&y.p<=x.hi)||(y.lo<=x.p&&x.p<=y.hi)){any=true;break;}
       if(!any)continue;
    }
    for(int k=max(1,x.p-1);k<=min(n,x.p+len);++k)guard.set(k);
    used|=x.need;take.push_back(x);if(take.size()>=size_t(style%2?19:26))break;
 }
 return take;
}
bool run(Plan&out,const Plan&a,double stop){
 if(n<24||cpu()+.0014>=stop)return false;
 ++calls;const double start=cpu();AffineLease::Cursor C(a);Plan top=a;
 for(int len:{2,3,4,5,6,8,10,12}){
    if(cpu()+.001>=stop)break;
    vector<Slab> shapes=extract(a,len,C);
    for(int mode=0;mode<4&&cpu()+.0007<stop;++mode){
       auto g=group(shapes,len,(mode+len)%7);Lease x;
       if(!x.make(a,move(g))||x.h.nK<2)continue;
       ++groups;exact+=x.h.exact();maxSites=max(maxSites,x.h.nK);maxLength=max(maxLength,len);
       int to[K],old[K];
       for(int rank:{1,2,4,0})if(cpu()+.00065<stop&&x.h.linear(to,max(1,a.g),rank,stop)){
          Plan q;++shots;
          if(x.dispatch(q,a,to)&&q.value()>top.value()+1.e-13)top=q;
          if(rank==2&&!x.h.exact()&&cpu()+.0007<stop){
             copy(to,to+x.h.nK,old);
             if(x.h.linear(to,max(1,a.g),rank,stop,old)&&x.dispatch(q,a,to)&&q.value()>top.value()+1.e-13)top=q;
          }
       }
    }
 }
 paid+=cpu()-start;
 if(top.value()<=a.value()+1.e-13)return false;
 ++adopted;lift=max(lift,top.value()-a.value());out=top;return true;
}
}
