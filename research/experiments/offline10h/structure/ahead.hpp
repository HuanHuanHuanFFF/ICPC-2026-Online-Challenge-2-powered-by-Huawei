namespace Ahead {
constexpr int K=23;
short outRank[N][N],inRank[N][N];
bool live;
struct Hit {
 int count;
 double first,second,soft;
 void offer(double x){
  if(!count)first=second=x,soft=1.;
  else if(x>first){soft=1.+soft*exp(max(-50.,(first-x)/.12));second=first;first=x;}
  else {if(count==1||x>second)second=x;soft+=exp(max(-50.,(x-first)/.12));}
  count++;
 }
};
Hit C,A,B,clean,both4,both8,either4,term,rot,swap;
int restored;
void begin(){
 C=A=B=clean=both4=both8=either4=term=rot=swap={};restored=0;live=true;
}
void end(double* a){
 live=false;
 double table[K]={
   max(C.first,0.),max(A.first,0.),max(B.first,0.),
   C.count?C.first:-3.,A.count?A.first:-3.,B.count?B.first:-3.,
   C.count?C.first+.12*log(C.soft):-3.,A.count?A.first+.12*log(A.soft):-3.,B.count?B.first+.12*log(B.soft):-3.,
   log1p(B.count),B.count?B.first-B.second:0.,log1p(restored),
   max(clean.first,0.),max(both4.first,0.),max(both8.first,0.),max(either4.first,0.),max(term.first,0.),
   log1p(both4.count),log1p(both8.count),log1p(either4.count),max(rot.first,0.),max(swap.first,0.),log1p(swap.count)
 };
 copy_n(table,K,a);
}
void prepare(){
 static bool allowed[N][N];
 for(int i=0;i<=n;i++)fill(allowed[i],allowed[i]+n+1,false);
 for(int i=1;i<=n;i++){
  for(int j=0;j<topK[i];j++)allowed[i][nbr[i][j]]=true;
  allowed[0][i]=V[i].l==1;allowed[i][0]=V[i].r==n;
 }
 for(int i=0;i<=n;i++)for(int side=0;side<2;side++){
  pair<int,int> best[N];int cnt=0;
  for(int j=0;j<=n;j++){
   int a=side?j:i,b=side?i:j;
   if(side)inRank[a][b]=N;else outRank[a][b]=N;
   if(allowed[a][b])best[cnt++]={-W[a][b],j};
  }
  partial_sort(best,best+min(cnt,8),best+cnt);
  for(int h=0;h<min(cnt,8);h++)if(side)inRank[best[h].second][i]=h+1;else outRank[i][best[h].second]=h+1;
 }
}
void offer(int pivot,int a,int b,int c,int d,int paid,double raw,double debt,double two){
 raw/=edgeScale;debt/=edgeScale;two/=edgeScale;
 C.offer(raw);A.offer(debt);B.offer(two);
 if(paid<0)clean.offer(two);else restored++;
 int x=cur.a[pivot],y=cur.a[pivot+1],i=N,j=N;
 auto probe=[&](int l,int r){
  int f=cur.a[l],s=cur.a[r+1];
  if(f==x)i=outRank[f][s];
  if(s==y)j=inRank[f][s];
 };
 if(b==c){
  probe(a,b);probe(b,d);probe(d,a);
  rot.offer(two);
 }else{
  probe(a,c);probe(d,b);probe(c,a);probe(b,d);
  swap.offer(two);
 }
 if(max(i,j)<=4)both4.offer(two);
 if(max(i,j)<=8)both8.offer(two);
 if(min(i,j)<=4)either4.offer(two);
 if(min(i,j)<=8||max(b-a,d-c)<=1)term.offer(two);
}
}
