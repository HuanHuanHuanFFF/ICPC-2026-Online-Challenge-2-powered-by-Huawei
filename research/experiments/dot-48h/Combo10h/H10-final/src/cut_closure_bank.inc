namespace ClosureBank {
using Bits=bitset<N>;
struct Unit{Bits tasks,need;int O=0,P=0,k=0,tip=0,count=0;double shape=0;};
int band,matches,tried,decoded,paired,pairedWon,netZero,chosenSize,chosenParts,newAnchor,lower,win,crossMatched;
double loss,gain,timeCost;
Bits prefix(const Plan&a,int p){Bits q;for(int i=1;i<=p;++i)q.set(a.a[i]);return q;}
Unit pack(const Bits&t,const Bits&need,int tip,int count,double v){
 Unit a;a.tasks=t;a.need=need;a.tip=tip;a.count=count;a.shape=v;a.k=t.count();
 for(size_t i=t._Find_first();i<=size_t(n);i=t._Find_next(i))a.O+=V[i].o,a.P+=V[i].p;
 return a;
}
void choose(vector<Unit>&z,Unit w,int maxKeep){
 for(auto&h:z)if(w.tasks==h.tasks){if(w.shape>h.shape)h=move(w);return;}
 if(int(z.size())<maxKeep)z.push_back(move(w));
 else{
    auto far=min_element(z.begin(),z.end(),[](auto&x,auto&y){return x.shape<y.shape;});
    if(w.shape>far->shape)*far=move(w);
 }
}
struct Lists{vector<vector<Unit>> size;};
Lists candidates(const Plan&a,int p,const Bits&A,int cap,bool entering){
 vector<Unit> solo;
 for(int i=entering?p+1:1;i<=(entering?n:p);++i){
    const int x=a.a[i];Bits v=entering?anc[x]:desc[x];v.set(x);
    Bits need=v;
    v=entering?v&~A:v&A;
    const int d=v.count();
    if(d<1||d>cap)continue;
    bool ok=true;
    for(size_t t=v._Find_first();t<=size_t(n);t=v._Find_next(t))
       if((entering&&V[t].l>p)||(!entering&&V[t].r<=p)){ok=false;break;}
    if(!ok)continue;
    const double arm=entering?max(E[a.a[p]][x].g,E[x][a.a[p+1]].g):
       max(0,E[a.a[i-1]][a.a[i+1]].g-E[a.a[i-1]][x].g-E[x][a.a[i+1]].g);
    const double rank=.19*log1p(abs(p-i))+.000005*arm+.04*min(d,12)-.027*d
                     +.073*log1p(V[x].r-V[x].l);
    solo.push_back(pack(v,need,x,1,rank));
 }
 sort(solo.begin(),solo.end(),[](auto&x,auto&y){return x.shape>y.shape;});
 if(solo.size()>37)solo.resize(37);
 Lists q;q.size.resize(cap+1);
 for(auto&x:solo)choose(q.size[x.k],x,9);
 for(size_t i=0;i<solo.size();++i)for(size_t j=0;j<i;++j){
    auto&x=solo[i];auto&y=solo[j];auto S=x.tasks|y.tasks;
    const int d=S.count();
    if(d>cap||d==x.k||d==y.k)continue;
    auto z=pack(S,x.need|y.need,x.tip,2,max(x.shape,y.shape)+.28*min(x.shape,y.shape)+.035*d);
    choose(q.size[d],move(z),9);
 }
 return q;
}
struct Candidate{Bits set;int p,parts,k;double order;bool exactCross;};
bool draw(Plan&out,const Plan&a,double stop,int& cut,int& k0,int&parts0,int fixed=0){
 if(n<24||cpu()+.002>=stop)return false;
 const double start=cpu();ll PO[N]={},PP[N]={};
 for(int i=1;i<=n;++i){int x=a.a[i];PO[i]=PO[i-1]+V[x].o;PP[i]=PP[i-1]+V[x].p;}
 vector<int> pivots;
 for(double f:{.48,.37,.59,.24,.73,.50,.43,.66})pivots.push_back(clamp(int(round(f*n)),1,n-1));
 if(fixed>0&&fixed<n)pivots={fixed};
 else{
    vector<pair<int,int>> event;
    int d[N]={},r[N]={};
    for(int x=1;x<=n;++x)if(V[x].l<V[x].r){++d[V[x].l];--d[V[x].r];}
    for(int i=1;i<n;++i)r[i]=r[i-1]+d[i];
    for(int x=1;x<=n;++x)if(V[x].l==V[x].r){int p=V[x].l;if(p<n&&r[p]>=2)event.push_back({r[p],p});}
    sort(event.rbegin(),event.rend());
    for(size_t i=0;i<min(size_t(3),event.size());++i)if(find(pivots.begin(),pivots.end(),event[i].second)==pivots.end())pivots.push_back(event[i].second);
 }
 vector<Candidate> plans;
 for(int p:pivots){
    if(cpu()+.003>=stop)break;
    ++band;const int cap=min({34,max(7,n/12),p,n-p});Bits A=prefix(a,p);
    auto in=candidates(a,p,A,cap,true),out0=candidates(a,p,A,cap,false);
    const ll OL=PO[p],PR=PP[n]-PP[p];
    for(int z=1;z<=cap;++z)for(auto&u:in.size[z])for(auto&d:out0.size[z]){
       if((u.need&d.tasks).any())continue;
       int i=u.O-d.O,j=u.P-d.P;
       ll difference=(OL+i)*(PR-j)-OL*PR;
       const double area=difference*invB;
       double merit=.23*(u.shape+d.shape)+.07*min(z,14)-.18*max(z-14,0)/5.
               +.065*(u.count+d.count-2)-min(1.3,max(-.26,area*135));
       if(!difference)merit+=.06;
       plans.push_back({(A&~d.tasks)|u.tasks,p,u.count+d.count,z,merit,difference==0});
       ++matches;
    }
 }
 sort(plans.begin(),plans.end(),[](auto&x,auto&y){return x.order>y.order;});
 vector<pair<int,Bits>> seen;int spent[N]={};int use=0;double score=-1e90;
 for(const auto& c:plans){
    if(use>=14||cpu()+.003>=stop)break;
    if(spent[c.p]>=(fixed?14:3))continue;
#ifdef CLOSURE_ONE
    if(c.parts>2)continue;
#endif
    if(find(seen.begin(),seen.end(),pair<int,Bits>(c.p,c.set))!=seen.end())continue;
    seen.emplace_back(c.p,c.set);++use;++spent[c.p];++tried;
    paired+=c.parts>2;netZero+=c.exactCross;
    Plan w;
    if(!IdealInterleave::run(w,a,c.set,c.p,min(stop,cpu()+.0095)))continue;
    if(!AffineLease::validate(w)||prefix(w,c.p)!=c.set)continue;
    ++decoded;
    double v=w.value();
    if(v>score){score=v;out=w;cut=c.p;k0=c.k;parts0=c.parts;}
 }
 timeCost+=cpu()-start;chosenSize=max(chosenSize,k0);chosenParts=max(chosenParts,parts0);pairedWon+=parts0>2;
 return cut>0;
}
bool launch(double start){
 const double end=min(LIMIT-.68,start+.55);
 if(end-start<.25)return false;
 const Plan stored=best;
 Plan branch;int p=0,k=0,h=0;
 if(!draw(branch,stored,min(start+.064,end-.14),p,k,h))return false;
 double t=cpu();cur=best;reset();anneal(t,t+.47*(end-t),false);const Plan deep=best;
 const double fee=branch.value();lower+=fee<deep.value();loss=min(loss,fee-deep.value());
#ifdef CLOSURE_HOLD
 cur=best=deep;bestVal=deep.value();
#else
 cur=best=branch;bestVal=fee;
#endif
 reset();anneal(cpu(),end,false);
 newAnchor+=prefix(best,p)!=prefix(deep,p);
 if(bestVal>deep.value()+1.e-13)++win,gain=max(gain,bestVal-deep.value());
 else best=deep,bestVal=deep.value();
 cur=best;reset();return true;
}
}
