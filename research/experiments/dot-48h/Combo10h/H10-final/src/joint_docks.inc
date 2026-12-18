namespace JointDocks {
constexpr int K=AffineLease::WIDE;
int offered,banks,paired,forced,validPairs,newArcs,coupled,won,oversize,maxPairs;
double lift,paid,fromSingle;
struct Pair{
 int slot;bitset<N> take,ban;double merit;
};
vector<int> group(const Plan&a,const AffineLease::Cursor&C,int mode){
 const int center=n*(mode%5+1)/6;
 vector<Pair> z;
 for(int s=1;s<n;++s){
    const int x=a.a[s],y=a.a[s+1];
    if(anc[y][x]||anc[x][y]||C.hi[x]-C.lo[x]<3||C.hi[y]-C.lo[y]<3)continue;
    if(mode%3&&abs(s-center)>max(18,n/3))continue;
    const double m=log1p(C.hi[x]-C.lo[x])+log1p(C.hi[y]-C.lo[y])+.41*log1p(min(min(C.hi[x]-s,s-C.lo[x]),min(C.hi[y]-s-1,s+1-C.lo[y])))
         +.12*E[x][y].g*1.e-5-.003*(mode%3?1.:.25)*abs(s-center);
    bitset<N> in;in.set(x);in.set(y);
    z.push_back({s,in,anc[x]|desc[x]|anc[y]|desc[y],m});
 }
 sort(z.begin(),z.end(),[](const auto&x,const auto&y){return x.merit>y.merit;});
 bitset<N> used,blocked;vector<int> slots;
 for(auto&x:z){
    const int s=x.slot;if(blocked[s]||blocked[s+1]||((x.take|x.ban)&used).any())continue;
    slots.push_back(s);used|=x.take;
    for(int t=max(1,s-1);t<=min(n,s+2);++t)blocked.set(t);
    if(slots.size()>=size_t(mode%2?17:21))break;
 }
 sort(slots.begin(),slots.end());return slots;
}
struct Dock{
 vector<int> p;
 AffineLease::Problem L,R;
 struct Suggest{int x,y,d;double merit;};
 bool make(const Plan&a,vector<int> first){
    p=move(first);if(p.size()<2)return false;
    bitset<N> seen;int last=-1;
    for(int s:p){
       if(s<=last||s<1||s+1>n)return false;
       last=s+2;
       const int x=a.a[s],y=a.a[s+1];
       if((seen&(anc[x]|desc[x]|anc[y]|desc[y])).any()||anc[x][y]||anc[y][x])return false;
       seen.set(x);seen.set(y);
    }
    vector<int> q=p;for(auto&v:q)++v;
    AffineLease::Cursor loc(a);
    return L.make(a,loc,p)&&R.make(a,loc,move(q));
 }
 bool fresh(const Plan&q,const Plan&a,int& differs)const{
    int slots=0;differs=0;
    for(int s:p)if(q.a[s]!=a.a[s]||q.a[s+1]!=a.a[s+1]){
       ++slots;bool copy=false;
       for(int t:p)if(a.a[t]==q.a[s]&&a.a[t+1]==q.a[s+1]){copy=true;break;}
       differs+=!copy;
    }
    return slots>=2&&differs>0;
 }
 bool run(Plan&out,const Plan&a,double end,double floorScore){
    Plan bestSolo=a,bestJoint=a;
    double solo=a.value(),both=floorScore;
    vector<Plan> X{a},Y{a};
    auto offer=[&](const Plan&q,vector<Plan>&out){
       bool same=false;for(auto&w:out){
          bool eq=true;for(int s:p)if(q.a[s]!=w.a[s]||q.a[s+1]!=w.a[s+1]){eq=false;break;}
          same|=eq;if(eq)break;
       }
       if(!same)out.push_back(q);
       if(q.c<=B&&q.value()>solo+1.e-13)solo=q.value(),bestSolo=q;
    };
    int to[K];
    for(int rank:{1,2,0,4}){
       if(cpu()+.00065>=end)break;
       Plan q;
       if(L.linear(to,max(1,a.g),rank,end)&&L.candidate(q,a,to,false))offer(q,X);
       if(R.linear(to,max(1,a.g),rank,end)&&R.candidate(q,a,to,false))offer(q,Y);
    }
    auto keep=[&](Plan&z){
       z.assess();++paired;
       if(z.c>B){++oversize;return;}
       ++validPairs;
       if(z.value()<=both+1.e-13)return;
       if(!AffineLease::validate(z))return;
       both=z.value();bestJoint=z;
    };
    for(auto&x:X)for(auto&y:Y){
       if(cpu()+.00037>=end)break;
       Plan z=x;for(int i:p)z.a[i+1]=y.a[i+1];
       keep(z);
    }
    vector<Suggest> hints;
    for(int x=0;x<L.nK;++x)for(int y=0;y<R.nK;++y)if(x!=y){
       int u=L.job[x],v=R.job[y];
       const auto uv=E[u][v];if(uv.g<18000)continue;
       for(int j=0;j<L.nK;++j)if(L.can[x][j]&&R.can[y][j]){
          int s=p[j],prev=s>1?a.a[s-1]:0,next=s+1<n?a.a[s+2]:0;
          Edge e=E[prev][u]+uv+E[v][next]-(E[prev][a.a[s]]+E[a.a[s]][a.a[s+1]]+E[a.a[s+1]][next]);
          double merit=e.g-max(1,a.g)*(.000002*e.e+.44*invB*(L.F[x][j]-L.F[x][x]+R.F[y][j]-R.F[y][y]));
          if(merit>6500)hints.push_back({x,y,j,merit});
       }
    }
    sort(hints.begin(),hints.end(),[](const auto&x,const auto&y){return x.merit>y.merit;});
    for(int seed=0;seed<3&&seed<int(hints.size())&&cpu()+.00085<end;++seed){
       int rowL[K],rowR[K],columnL[K],columnR[K];
       fill(rowL,rowL+K,-1);fill(rowR,rowR+K,-1);fill(columnL,columnL+K,-1);fill(columnR,columnR+K,-1);
       int chosen=0;
       for(size_t i=seed;i<hints.size()&&chosen<8;++i){
          const auto&v=hints[i];
          if(rowL[v.x]>=0||rowR[v.y]>=0||columnL[v.d]>=0)continue;
          rowL[v.x]=rowR[v.y]=v.d;columnL[v.d]=v.x;columnR[v.d]=v.y;++chosen;
       }
       if(chosen<2)continue;
       int ml[K],mr[K];AffineLease::Problem A=L,D=R;
       for(int i=0;i<L.nK;++i)for(int j=0;j<L.nK;++j){
          if((rowL[i]>=0&&rowL[i]!=j)||(columnL[j]>=0&&columnL[j]!=i))A.can[i][j]=false;
          if((rowR[i]>=0&&rowR[i]!=j)||(columnR[j]>=0&&columnR[j]!=i))D.can[i][j]=false;
       }
       for(int t:{2,0})if(cpu()+.00042<end){
          if(!A.linear(ml,max(1,a.g),t,end)||!D.linear(mr,max(1,a.g),t,end))continue;
          Plan z=a;
          for(int i=0;i<L.nK;++i)z.a[p[ml[i]]]=L.job[i],z.a[p[mr[i]]+1]=R.job[i];
          ++forced;keep(z);
       }
    }
    ForcedProjection::Atlas atlas;
    if(!hints.empty()&&atlas.init(L,2,max(1,a.g),end)){
       int used0[K]={};int tried=0;
       for(const auto& h:hints){
          if(tried>=11||cpu()+.00063>=end)break;
          if(used0[h.d]>=2)continue;
          double loss;int s;Plan q,z;
          if(!atlas.force(h.x,h.d,to,loss,s)||!L.candidate(q,a,to,false))continue;
          ++tried;++used0[h.d];
          vector<int> r=p;for(int &j:r)++j;AffineLease::Cursor C(q);AffineLease::Problem rhs;
          if(!rhs.make(q,C,move(r)))continue;
          ForcedProjection::Atlas k;
          if(!k.init(rhs,2,max(1,q.g),end)||!k.force(h.y,h.d,to,loss,s)||!rhs.candidate(z,q,to,false))continue;
          ++forced;
          keep(z);
       }
    }
    int freshPairs=0;
    if(bestJoint.value()>max(solo,a.value())+1.e-13&&fresh(bestJoint,a,freshPairs)){
       ++coupled;newArcs=max(newArcs,freshPairs);fromSingle=max(fromSingle,bestJoint.value()-solo);
    }
#ifdef DOCKS_SINGLE
    if(solo<=floorScore+1.e-13)return false;
    out=bestSolo;return true;
#else
    if(both<=floorScore+1.e-13)return false;
    out=bestJoint;return true;
#endif
 }
};
bool run(Plan&out,const Plan&a,double stop){
 if(n<27||cpu()+.0013>=stop)return false;
 ++offered;const double t=cpu();AffineLease::Cursor C(a);Plan best=a;
 for(int k=0;k<9&&cpu()+.0009<stop;++k){
    Dock d;if(!d.make(a,JointDocks::group(a,C,k)))continue;
    ++banks;maxPairs=max(maxPairs,int(d.p.size()));
    Plan t;double start=cpu();
    if(d.run(t,a,min(stop,start+.0075),best.value())&&t.value()>best.value()+1.e-13)best=t;
 }
 paid+=cpu()-t;
 if(best.value()<=a.value()+1.e-13)return false;
 out=best;++won;lift=max(lift,out.value()-a.value());return true;
}
}
