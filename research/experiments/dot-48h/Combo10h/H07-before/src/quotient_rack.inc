namespace QuotientRack {
struct Entry{Plan p;double value;uint64_t sig;bool was;};
Entry arc[8];int slots,used,snapshots,taken;double lift;
bool legal(const Plan& p){
 if(p.c>B)return false;bitset<N> s;
 for(int i=1;i<=n;++i){int x=p.a[i];if(x<1||x>n||s[x]||V[x].l>i||V[x].r<i||(anc[x]&~s).any())return false;s.set(x);}
 return true;
}
uint64_t shape(const Plan& p){
 uint64_t h=0x9e3779b185ebca83ULL;
 for(int i=1;i<=n;++i)h=(h^p.a[i])*0x100000001b3ULL;
 return h;
}
void capture(const Plan&p){
 ++snapshots;if(!legal(p))return;auto h=shape(p);
 for(int k=0;k<slots;++k)if(arc[k].sig==h)return;
 int id=slots;
 if(id==8){id=0;for(int i=1;i<slots;++i)if(arc[i].value<arc[id].value)id=i;if(p.value()<arc[id].value-.015)return;}
 else ++slots;
 arc[id]={p,p.value(),h,false};
}
bool choose(Plan& out,const Plan&a,double end){
 const double start=cpu();if(slots<1||start+.006>=end)return false;
 int succ[N]={};for(int i=0;i<n;++i)succ[a.a[i]]=a.a[i+1];double v=a.value(),best=v;
 vector<pair<double,int>> near;
 for(int i=0;i<slots;++i)if(!arc[i].was){
    const auto&d=arc[i].p;int diff=0,broken=0;
    for(int j=1;j<=n;++j)diff+=d.a[j]!=a.a[j],broken+=succ[d.a[j]]!=d.a[j+1];
    if(diff<4||broken<3)continue;
    double s=arc[i].value+.00011*min(65,diff)+.000085*min(75,broken);
    near.emplace_back(-s,i);
 }
 sort(near.begin(),near.end());
 for(int j=0;j<min<int>(3,near.size())&&cpu()+.005<end;++j){
    auto i=near[j].second;arc[i].was=true;++used;Plan q;
    if(CycleQuotient::run(q,a,arc[i].p,min(end,cpu()+.027))&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }
 }
 if(best<=v+1.e-13)return false;
 ++taken;lift=max(lift,best-v);return true;
}
}
