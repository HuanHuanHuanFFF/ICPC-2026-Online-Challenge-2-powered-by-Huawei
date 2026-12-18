namespace Gallery {
struct Work{Plan a;double v,t;uint64_t tag;};
Work deck[13];
int kept=0,attempts,wins,complete;double target=-1e99,ts=-1e3,tried=-1e3,paid=0,earned=0,peak=0;
Plan shadow;
uint64_t tags[16]; 
uint64_t hash(const Plan& p){
 uint64_t h=0xcbf29ce484222325ULL;
 for(int i=1;i<=n;++i)h=(h^p.a[i])*0x100000001b3ULL;
 return h;
}
void feed(const Plan& p,double now){
 if(p.c>B)return;
 auto h=hash(p);
 for(auto& a:deck)if(a.tag==h)return;
 int i=kept++%13;
 deck[i]={p,p.value(),now,h};
}
void live(double now,double end,double progress){
 if(n<30||end-now<.25||progress>.92||paid>.039||now<ts+.062)return;
 if(bestVal>target+1.e-13){
  if(shadow.c&&now-tried>.025)feed(shadow,now-.015);
  shadow=best;target=bestVal;
 }
 ts=now;
 if(cur.c<=B&&cur.value()>bestVal-.012)feed(cur,now);
 if(progress<.095||now<tried+.128||kept<3)return;
 tried=now;double start=cpu();if(start+.008>=end)return;
 int bestp=-1;double est=-1e99;
 for(int i=0;i<min(13,kept);++i){
  const auto& d=deck[i];
  if(d.v<bestVal-.012||now-d.t>.90||now-d.t<.075)continue;
  int diff=0,first=0,last=0;
  for(int j=1;j<=n;++j)if(best.a[j]!=d.a.a[j]){
    ++diff;if(!first)first=j;last=j;
  }
  if(diff<7||diff>max(34,n*2/5))continue;
  uint64_t u=d.tag ^ (hash(best)+0xa22f029f1b977a33ULL);
  if(find(tags,tags+16,u)!=tags+16)continue;
  double f=d.v+.000035*min(85,diff)+.000006*min(n/3,last-first);
  if(f>est){est=f;bestp=i;}
 }
 if(bestp>=0){
   auto& d=deck[bestp];tags[attempts%16]=d.tag^(hash(best)+0xa22f029f1b977a33ULL);
   Plan q;++attempts;
   if(SparsePareto::solve(q,best,d.a,min(end-.04,start+.005),14,24)){
     ++complete;
     if(q.value()>bestVal+1.e-13){
       ++wins;
#ifdef TRACE_GALLERY
       double value=100.*(exp(q.value())-exp(bestVal))/(Q+100000.*(n-1));earned+=value;peak=max(peak,value);
#endif
#ifndef GALLERY_KEEP
       cur=q;retain();reset();
       for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
#endif
     }
   }
 }
 paid+=cpu()-start;
}
#ifdef TRACE_GALLERY
void report(){fprintf(stderr,"GALLERY feed %d attempts %d complete %d wins %d cpu %.7f direct %.9f max %.9f\n",kept,attempts,complete,wins,paid,earned,peak);}
#endif
}
