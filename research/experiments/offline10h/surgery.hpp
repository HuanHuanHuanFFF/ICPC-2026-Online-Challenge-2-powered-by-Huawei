// Re-enter one chain with a pre-recorded progress, temperature and random start.
// The probe never calls the wall clock. Restore the complete policy state on exit.
namespace Surgery {
struct Row{
 ll chain,steps,work,clock;uint64_t key;
 double progress,temp,current,best,offered,chosen;
 int depth,used,pivot,before,after,reset;
};
static_assert(sizeof(Row)==112);
struct Query{int at,stop,id;};
vector<Query> qs;vector<Row> table;
int qt,reps;FILE *file;
void init(){
 auto f=fopen(getenv("ASK"),"rb");if(!f)abort();
 int count[3];
 if(fread(count,4,3,f)!=3)abort();
 table.resize(count[0]);qs.resize(count[1]);reps=count[2];
 if(fread(qs.data(),sizeof(Query),qs.size(),f)!=qs.size())abort();
 if(fread(table.data(),sizeof(Row),table.size(),f)!=table.size())abort();
 fclose(f);
 file=fopen(getenv("RESULT"),"w");if(!file)abort();
}
void close(){
 assert(qt==(int)qs.size());
 if(fclose(file))abort();
}
struct Cache {
 int weights[N][N],hist,last;
 double lout[N],lin[N],site[N],avg;
 Plan now,peak,low;
 uint64_t key;ll order,iter,scan;
 double record;
 void capture(){
   assert(!Learn::count);
   memcpy(weights,W,sizeof W);hist=arcHistory;last=Learn::last;
   memcpy(lout,Learn::out,sizeof lout);memcpy(lin,Learn::in,sizeof lin);
   memcpy(site,Site::value,sizeof site);avg=Site::avg;
   now=cur;peak=best;low=cheap;record=bestVal;key=seed;
   order=chains;iter=steps;scan=scanned;
 }
 void restore(){
   memcpy(W,weights,sizeof W);arcHistory=hist;Learn::last=last;
   memcpy(Learn::out,lout,sizeof lout);memcpy(Learn::in,lin,sizeof lin);
   memcpy(Site::value,site,sizeof site);Site::avg=avg;
   cur=now;best=peak;cheap=low;bestVal=record;seed=key;
   chains=order;steps=iter;scanned=scan;
   reset();for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
 }
} saved;
uint64_t mix(uint64_t k){
 k=(k^(k>>30))*0xbf58476d1ce4e5b9ULL;k=(k^(k>>27))*0x94d049bb133111ebULL;return (k^(k>>31))|1;
}
double pts(double value){return 100.*exp(value)/(Q+100000.*(n-1));}
void check(const Row& ref,double value,const char* field,double exp){
 if(fabs(value-exp)>1e-10){
    fprintf(stderr,"chain %lld field %s value %.14f expected %.14f\n",ref.chain,field,value,exp);
    fflush(stderr);exit(4);
 }
}
void step(const Row& ref,bool verify){
 int accepted=0,attempt=0;ll turn=0,same=0,improves=0,stuck=0;
 double blockT=ref.temp*edgeScale,progress=ref.progress;
 BODY
 if(verify){
    check(ref,cur.value(),"chosen",ref.chosen);
    check(ref,bestVal,"best",max(ref.best,ref.offered));
    assert(chains==ref.chain+1&&changed==ref.used);
 }
}
int mismatch(const Plan& a,const Plan& b){
  int y[N],d=0;
  for(int j=0;j<=n;j++)y[a.a[j]]=a.a[j+1];
  for(int j=0;j<=n;j++)d+=y[b.a[j]]!=b.a[j+1];
  return d;
}
void probe(const Plan& origin,const Plan& keep,int changed,double T,double kbest,double record){
 if(qt>=(int)qs.size()||qs[qt].at!=chains-1)return;
 saved.capture();
 assert(changed&&bestVal==record&&kbest==keep.value()&&cur.value()==table[chains-1].chosen);
 double root=origin.value(),chosen0=cur.value();
 int isgood=chosen0==kbest;
 assert(kbest!=root);
 int cut=mismatch(origin,keep),separate=mismatch(origin,best),after=mismatch(keep,best);
 int oldix[N],big=0,foot=0;
 for(int i=1;i<=n;i++)oldix[origin.a[i]]=i;
 for(int i=1;i<=n;i++){
    int d=abs(oldix[keep.a[i]]-i);foot+=d;big=max(d,big);
 }
 while(qt<(int)qs.size()&&qs[qt].at==chains-1){
    const auto q=qs[qt++];
    double reference=max(table[q.stop].offered,table[q.stop].best);
    for(int r=0;r<=reps;++r)for(int a=0;a<2;++a){
      saved.restore();
      cur=a?keep:origin;reset();
      for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
      int hit=-1;
      for(int j=q.at+1;j<=q.stop;++j){
         auto& t=table[j];
         seed=r?mix(t.key^(0x9e3779b97f4a7c15ULL*r)^((uint64_t)q.at<<32)^j):t.key;
         bool same=(r==0&&a==isgood);
         if(same){
           check(t,cur.value(),"current",t.current);
           assert(steps==t.steps&&scanned==t.work&&chains==t.chain);
         }
         step(t,same);
         if(hit==-1&&bestVal>record)hit=j-q.at;
      }
      if(!r&&a==isgood)check(table[q.stop],bestVal,"at end",reference);
      fprintf(file,"%d,%d,%d,%d,%d,%d,%d,%.12g,%.12g,%.12g,%.12g,%.12g,%.12g,%d,%d,%d,%d,%d,%d,%.12g,%.12g,%.12g,%d,%lld,%lld\n",
        q.id,q.at,q.stop,r,a,isgood,changed,T/edgeScale,pts(record),pts(reference),pts(root),pts(kbest),(kbest-root)*price/T,
        cut,separate,after,big,foot,mismatch(cur,best),pts(bestVal),pts(cur.value()),(cur.value()-record)*price/edgeScale,hit,steps-saved.iter,scanned-saved.scan);
    }
    saved.restore();
 }
}
}
