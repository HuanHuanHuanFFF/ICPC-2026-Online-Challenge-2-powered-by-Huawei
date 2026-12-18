// Offline branch counterfactual: same parent, two first moves, matched continuation seeds.
void accounting(){
 Plan p=cur;p.assess();
 if(p.g!=cur.g||p.c!=cur.c||p.e!=cur.e||p.c>B)abort();
 for(int i=1;i<=n;i++){
  int x=p.a[i];
  if(ix[x]!=i||i<V[x].l||i>V[x].r)abort();
  for(int y:V[x].pre)if(ix[y]>=i)abort();
 }
}
Plan root;
int home[N];
double previous;
void resettrial(){
 cur=root;reset();
 for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
 Ledger::now=0;copy_n(Ledger::quota,2,Ledger::balance);
}
void scan(Repair& r,Pend::Hold& wait,int k,double progress,Move q={}){
 r.beta=k==6?0.:wide+uni()*(wPeak-wide);
 r.temp=edgeScale*gumb*(1.-roll*progress)*uni();r.coeff=cur.g*invB;
 Ledger::now=k;r.prepare(wait,k+2<7,k);r.scan();
 if(k&&rescueMode&&q.b==q.c&&Ledger::balance[0]&&pick(100)<rescueProb){cross<1>(r,&q);cross<-1>(r,&q);}
 if(pick(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;
}
struct Line {
 double h,raw,debt,stat,dyn,frozen,rare,excess,stagegap,leftroom,rightroom,travel,
        weak2,angle,fee,tip,other,peak,tail,finish,change;
};
bool same(Line a,Line b){return !memcmp(&a,&b,sizeof(a));}
Line run(Move first,int next,double h,uint64_t key,double progress,int cache){
 seed=key;arcHistory=cache;resettrial();
 Line t{};
 Ledger::Book book;Pend::Hold wait{};Repair r{};
 Move q=first;
 t.h=h/edgeScale;t.peak=-1e90;
 for(int k=0;k<=6;k++){
  if(k){
   scan(r,wait,k,progress,q);
   if(r.highest< -1e10)break;
   q=r.move;next=r.next;
  }
  auto forbid=[&](int e){book.mark(W[cur.a[e]][cur.a[e+1]],-Ledger::S*(1+k));};
  q.eval();forbid(q.a);forbid(q.b);forbid(q.d);if(q.b!=q.c)forbid(q.c);
  q.apply();
  auto update=[&](int i){int& w=W[cur.a[i]][cur.a[i+1]];book.post(w);oldW[cur.a[i]]=w;};
  update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);
  r.pivot=next;if(k<6)wait.apply(q,r.pivot);
  accounting();
  double val=(cur.value()-previous)*price/edgeScale;
  t.peak=max(t.peak,val);t.finish=val;t.change=k;
  if(k==1)t.tail=val;
  if(!k){
   int i=cur.a[r.pivot],j=cur.a[r.pivot+1],s=r.pivot;
   auto& a=Bridge::m;
   t.raw=val;t.debt=-double(W[i][j])/edgeScale;
   t.stat=(a.charge[i]+a.charge[j])/edgeScale;
   t.dyn=(a.dyn[s][i]-a.dyn[s+1][j])/edgeScale;
   t.frozen=(a.dyn[home[i]][i]-a.dyn[home[j]][j])/edgeScale;
   t.tip=double(!i||!j);
   namespace f=Bridge::LocalFlow;
   auto cost=[](int i,int s){
    if(!i)return 0.;
    double p=.5*(f::L[s][i]+f::R[s][i]);
    return clamp(-.25*log(max(1.e-20,p*n)),-1.,1.);
   };
   t.rare=cost(i,s)+cost(j,s+1);
   t.excess=(i?Bridge::m.mass[i]-1:0)+(j?Bridge::m.mass[j]-1:0);
   auto dx=[](int i,int s){return i?abs(s-home[i]):0;};
   t.travel=(dx(i,s)+dx(j,s+1))*.02;
   t.stagegap=(i?min(1.,.02*abs(home[i]-s)):0)-(j?min(1.,.02*abs(home[j]-s-1)):0);
   t.leftroom=i?log1p(max(0,s-le(i))):0;
   t.rightroom=j?log1p(max(0,ri(j)-s-1)):0;
   t.weak2=wait.count?wait.debt(0)/edgeScale:0.;
   t.angle=(i&&j)?ll(V[i].o*V[j].p-V[j].o*V[i].p)*invB*price/edgeScale:0.;
   t.fee=q.dc*invB*price/edgeScale;
   t.other=double(q.b!=q.c);t.tail=val;
  }
 }
 book.undo();return t;
}
int main(){
#ifdef _WIN32
 _setmode(_fileno(stdout),_O_BINARY);
#endif
 read();Trim::run();lists(Q+n*85000.);initSpan();
 for(int i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
 static_assert(sizeof(Line)==21*sizeof(double));
 for(int stage=0;stage<2;stage++){
  for(int i=1;i<=n;i++)root.a[i]=Input::read();
  root.assess();previous=root.value();resettrial();
  for(int i=1;i<=n;i++)home[root.a[i]]=i;
  initW();auto& a=Bridge::m;
  a.prepare(.25,9,.44);if(!Bridge::LocalFlow::fit())abort();
  double phase=stage?.27:.02;
  int epoch=0;
  for(int rep=0;rep<256;rep++){
   resettrial();
   Repair r{};Pend::Hold wait{};
   r.pivot=pick(n+1);
   int tour=pick(tourMax);
   for(int j=0;j<tour;j++){int d=pick(n+1);if(oldW[cur.a[d]]<oldW[cur.a[r.pivot]])r.pivot=d;}
   arcHistory=epoch;
   scan(r,wait,0,phase);epoch=arcHistory;
   if(r.second< -1e10)continue;
   Line results[3][2];
   for(int i=0;i<3;i++){
    uint64_t key=uint64_t(rng())<<32;key+=rng();key|=1;uint64_t keepSeed=seed;
    results[i][0]=run(r.move,r.next,r.highest,key,phase,epoch);
    results[i][1]=run(r.backup,r.alternate,r.second,key,phase,epoch);
    if(i==0&&rep%8==0){
     if(!same(results[i][1],run(r.backup,r.alternate,r.second,key,phase,epoch)))abort();
     if(!same(results[i][0],run(r.move,r.next,r.highest,key,phase,epoch)))abort();
    }
    seed=keepSeed;
   }
   int id[2]={stage,rep};
   fwrite(id,sizeof(int),2,stdout);
   fwrite(results,sizeof(Line),6,stdout);
  }
 }
}
