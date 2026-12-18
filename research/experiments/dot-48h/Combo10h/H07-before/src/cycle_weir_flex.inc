namespace CycleWeir {
constexpr int Jump=11;
struct Arc{int to;float merit;};
struct Beam{int n;int a[9];double v;};
struct SetMark{vector<int> at;double merit;};
int calls,readiness,expanded,cycles,newSets,tried,adopted;double paid,peak;
double value(double G,ll fee,const Edge&e){return e.g-G*(invB*fee+.000002*e.e);}
vector<SetMark> choose(const Plan&a,int flavor,double stop){
 const double G=max(1,a.g),fund=flavor==0?.88:flavor==1?.23:1.41;
 int P[N]={},O[N]={};
 for(int k=1;k<=n;++k){int x=a.a[k];P[k]=P[k-1]+V[x].p;O[k]=O[k-1]+V[x].o;}
 vector<pair<float,int>> high;
 array<vector<Arc>,N> adj;
 auto cross=[&](int i,int j){
    const int x=a.a[i],y=a.a[j];ll o=O[j-1],p=P[n]-P[j];
    if(i<j)o-=V[x].o;else p-=V[x].p;
    ll actual=ll(O[i-1])*V[x].p+ll(P[n]-P[i])*V[x].o;
    return o*V[x].p+p*V[x].o-actual;
 };
 for(int i=1;i<=n;++i){
    if(!(i&7)&&cpu()>=stop)break;
    const int x=a.a[i];const auto old=E[a.a[i-1]][x]+E[x][a.a[i+1]];
    vector<Arc> v;
    for(int j=V[x].l;j<=V[x].r;++j)if(abs(i-j)>1){
       const int l=a.a[j-1],r=a.a[j+1],y=a.a[j];
       const bool a0=l&&desc[x][l],b0=r&&anc[x][r];
       if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))continue;
       const auto e=E[l][x]+E[x][r]-old;
       double merit=value(G,cross(i,j),e)+(1-fund)*G*invB*cross(i,j)-14500.*(a0+b0);
       merit+=flavor==1?45.*min(70,abs(i-j)):20.*min(25,abs(i-j));
       if(merit>-45000.)v.push_back({j,float(merit)});
    }
    auto better=[](auto a,auto b){return a.merit>b.merit;};
    if(v.size()>Jump){nth_element(v.begin(),v.begin()+Jump,v.end(),better);v.resize(Jump);}
    if(!v.empty()){sort(v.begin(),v.end(),better);high.emplace_back(-v[0].merit,i);adj[i]=move(v);}
 }
 int focus=min(27,int(high.size()));if(int(high.size())>focus)nth_element(high.begin(),high.begin()+focus,high.end());high.resize(focus);sort(high.begin(),high.end());
 vector<SetMark> out,old;
 auto add=[&](const Beam&b,double score){
    vector<int> at(b.a,b.a+b.n);sort(at.begin(),at.end());score+=480.*b.n;
    for(auto&u:old)if(u.at==at){u.merit=max(u.merit,score);return;}
    old.push_back({move(at),score});
 };
 auto cmp=[](auto a,auto b){return a.v>b.v;};
 for(auto [_,u]:high)if(cpu()<stop){
    vector<Beam> now{{1,{u},0.}},next;float safe=-95000.f;
    for(int d=1;d<=7&&!now.empty()&&cpu()<stop;++d){
       next.clear();
       for(const auto& b:now)for(auto [j,merit]:adj[b.a[d-1]]){
          if(j==u&&d>=3){++cycles;add(b,b.v+merit);continue;}
          if(d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+merit<safe)continue;
          Beam v=b;v.a[d]=j;v.n=d+1;v.v+=merit;next.push_back(v);++expanded;
       }
       if(next.size()>11){nth_element(next.begin(),next.begin()+11,next.end(),cmp);next.resize(11);}
       now.swap(next);
    }
 }
 auto rank=[](const auto&a,const auto&b){return a.merit>b.merit;};
 sort(old.begin(),old.end(),rank);const int top=min<int>(17,old.size());
 newSets+=old.size();
 for(int i=0;i<top;++i){
    if(cpu()>=stop)break;
    if(i<8)out.push_back(old[i]);
    for(int j=i+1;j<top;++j){
       vector<int> v;set_union(old[i].at.begin(),old[i].at.end(),old[j].at.begin(),old[j].at.end(),back_inserter(v));
       if(v.size()<5||v.size()>PairIsland::M||v==old[i].at||v==old[j].at)continue;
       bool dup=false;for(const auto& z:out)if(z.at==v){dup=true;break;}
       if(!dup)out.push_back({move(v),.56*(old[i].merit+old[j].merit)+2500.});
       if(out.size()>=27)break;
    }
    if(out.size()>=27)break;
 }
 sort(out.begin(),out.end(),rank);return out;
}
bool run(Plan&out,const Plan&a,int flavor,double end){
 const double start=cpu();if(n<31||end-start<.025)return false;
 ++calls;auto groups=choose(a,flavor,min(end-.010,start+.047));if(groups.empty())return false;++readiness;
 Plan best=a;bool good=false;int k=0;
 for(auto& [v,r]:groups){
   if(cpu()+.004>=end||k>=10)break;++k;++tried;
   Plan p;if(PairIsland::solve(p,a,v,min(end,cpu()+.018),19,1)&&p.value()>best.value()+1.e-13){
      best=p;good=true;++adopted;
   }
 }
 paid+=cpu()-start;
 if(!good)return false;
 out=best;peak=max(peak,best.value()-a.value());return true;
}
}
