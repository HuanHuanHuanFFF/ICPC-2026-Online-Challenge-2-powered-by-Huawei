namespace OrthogonalIdeal {
using Bits=bitset<N>;
struct Seed{Plan p;Bits members;int slot=0,task=0,shift=0;};
int scans,tested,corridors,strict,gateFails,branches,combined,lower,unseenAfter,bestShift;
double paid,peakWarm,peak;
bool wordOK(const Plan&q){
 Bits have;
 for(int i=1;i<=n;++i){int x=q.a[i];if(x<1||x>n||have[x]||V[x].l>i||V[x].r<i||(anc[x]&~have).any())return false;have.set(x);}
 return q.c<=B;
}
Bits prefix(const Plan&a,int k){Bits s;for(int i=1;i<=k;++i)s.set(a.a[i]);return s;}
struct Window{
 int l[N],r[N];
 Window(const Bits& A,int mid){for(int x=1;x<=n;++x){l[x]=V[x].l;r[x]=V[x].r;if(A[x])V[x].r=min(V[x].r,mid);else V[x].l=max(V[x].l,mid+1);}}
 ~Window(){for(int x=1;x<=n;++x){V[x].l=l[x];V[x].r=r[x];}}
};
struct Hint{double value;int p,x,rest,width;};
bool ideal(const Plan&a,int k,int root,int style,Bits&set){
 Bits old=prefix(a,k),need=anc[root];need.set(root);Bits added=need&~old,forced=need;
 if(!added.any())return false;
 for(size_t t=added._Find_first();t<=size_t(n);t=added._Find_next(t))if(V[t].l>k)return false;
 for(int i=1;i<=k;++i){
   int x=a.a[i];if(V[x].r<=k)forced|=anc[x],forced.set(x);
 }
 set=old|need;
 const int remove=added.count();
 for(int j=0;j<remove;++j){
    int at=0;double top=-1e90;
    for(int i=k;i>=1;--i){
       const int x=a.a[i];
       if(forced[x]||!set[x]||(desc[x]&set).any()||V[x].r<=k)continue;
       double v=i;
       if(style)v+=.008*(V[x].r-k)*(n-i+1)+.0021*(E[a.a[i-1]][a.a[i+1]].g-E[a.a[i-1]][x].g-E[x][a.a[i+1]].g);
       if(v>top)top=v,at=x;
    }
    if(!at)return false;set.reset(at);
 }
 if(set.count()!=size_t(k))return false;
 for(size_t x=set._Find_first();x<=size_t(n);x=set._Find_next(x))if((anc[x]&~set).any())return false;
 return true;
}
bool draw(Seed&out,const Plan&a,const Plan&b,const Plan&c,double end,int policy){
 const double start=cpu();if(n<30||start+.007>=end)return false;++scans;
 vector<Hint> priority;
 constexpr double band[]={.19,.28,.39,.46,.54,.61,.72,.80};
 for(double f:band){
    int p=clamp(lround(f*n),1L,long(n-1));
    const Bits A=prefix(a,p),all=A|prefix(b,p)|prefix(c,p);
    for(int i=p+1;i<=n;++i){
       int x=a.a[i];if(!policy){if(all[x]||V[x].l>p)continue;}
       else if(A[x]||V[x].l>p)continue;
       const Bits missing=anc[x]&~A;int d=missing.count()+1;
       if(d>min(36,max(3,p/3))||d>n-p)continue;
       const double depth=i-p,edge=max(E[a.a[p]][x].g,E[x][a.a[p+1]].g);
       double v=log1p(depth)+.09*(V[x].r-V[x].l)/max(1.,n*.07)+.95*edge/1e5+.14*min(d,10)-.052*d;
       if(!policy)v+=.034*(p-V[x].l);
       priority.push_back({v+.001*uni(),p,x,i,d});
    }
 }
 sort(priority.begin(),priority.end(),[](auto a,auto b){return a.value>b.value;});
 int used=0,was[9][N]={};
 Seed keep;double merit=-1e90;
 for(const auto& h:priority){
    if(used>=6||cpu()+.008>=end)break;
    int p=h.p,x=h.x;if(was[0][p]>=2)continue;
    Bits S;if(!ideal(a,p,x,used%2,S))continue;
    bool isNew=S!=prefix(a,p)&&S!=prefix(b,p)&&S!=prefix(c,p);
    if(!policy&&!isNew)continue;
    ++was[0][p];++used;++tested;if(isNew)++strict;
    Plan w;bool ok;
    {
       Window retain(S,p);
       ok=TeeterRoot::run(w,2,1+used%3,min(end,cpu()+.027));
       if(ok&&prefix(w,p)!=S)ok=false;
    }
    if(!ok||!wordOK(w)){++gateFails;continue;}
    const int shifts=((S^prefix(a,p)).count())/2;
    ++corridors;bestShift=max(bestShift,shifts);
    const double value=w.value()+.004*min(22,shifts)+.001*min(35,h.rest-p);
    if(value>merit){merit=value;keep={w,S,p,x,shifts};}
 }
 paid+=cpu()-start;
 if(keep.slot){out=keep;return true;}return false;
}
void run(double end){
 const double start=cpu();
 if(start+.044>=end||!feasible||n<40)return;
 const Plan original=best,inc0=cur,bank=cheap;
 Plan donor;Seed s;bool has=false;
#ifdef ORTHO_RELAXED
 constexpr int policy=1;
#else
 constexpr int policy=0;
#endif
 if(draw(s,original,bank,inc0,min(end-.03,start+.072),policy))donor=s.p,has=true;
 if(!has){cur=best;reset();anneal(cpu(),end,false);return;}
 ++branches;if(donor.value()<original.value())++lower;
 double now=cpu();
 cur=best;reset();anneal(now,now+(end-now)*.45,false);Plan a=best;
 cur=best=donor;bestVal=donor.value();
 if(end-cpu()>.061){
    Window w(s.members,s.slot);reset();double t=cpu();anneal(t,min(end-.04,t+.039),false);
 }
 reset();anneal(cpu(),end-.025,false);Plan b=best;
 if(prefix(b,s.slot)!=prefix(a,s.slot)&&prefix(b,s.slot)!=prefix(inc0,s.slot)&&prefix(b,s.slot)!=prefix(bank,s.slot))++unseenAfter;
 peakWarm=max(peakWarm,b.value()-donor.value());
 if(a.value()>bestVal)best=a,bestVal=a.value();
 Plan q;
 if(CycleQuotient::run(q,a,b,end)&&q.value()>bestVal+1e-13){
    ++combined;peak=max(peak,q.value()-bestVal);
#ifndef ORTHO_HOLD
    best=q;bestVal=q.value();
#endif
 }
 if(bank.c<cheap.c)cheap=bank;
 cur=best;reset();
}
}
