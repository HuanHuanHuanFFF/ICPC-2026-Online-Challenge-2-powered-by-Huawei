// Exact integer remaining fee lower bound; a guided complete path is still rechecked.
namespace BookCurrency {
int calls,outputs,covered,early,productive,viable;double time;
bool build(Plan&out,const Matchbook::Field&d,const Matchbook::Rates&f,const Plan&root,int style,double end){
 const double start=cpu();const int m=d.m;if(end-start<.0022)return false;++calls;
 using Set=bitset<N>;
 ll C=Cbase,pending[N]={},pool=0;int O[N]={},P[N]={},totalO=0,totalP=0,deads[N]={};
 if(d.pre&&d.tail)C+=ll(V[d.pre].o)*V[d.tail].p;
 for(int x=1;x<=m;++x){
    const auto&b=d.b[x];O[x]=b.o;P[x]=b.p;totalO+=b.o;totalP+=b.p;C+=ll(V[b.a].o)*V[b.b].p;++deads[b.r];
 }
 if(d.pre)C+=ll(V[d.pre].o)*totalP;
 if(d.tail)C+=ll(totalO)*V[d.tail].p;
 auto pairprice=[&](int a,int b){
    ll u=ll(O[a])*P[b],v=ll(O[b])*P[a];return d.b[b].need[a]?u:d.b[a].need[b]?v:min(u,v);
 };
 for(int x=1;x<=m;++x){
   if(!(x&15)&&cpu()>=end)return false;
   for(int y=x+1;y<=m;++y){ll u=pairprice(x,y);pool+=u;pending[x]+=u;pending[y]+=u;}
 }
 if(C+pool>B){++early;return false;}++viable;
 ll len=0;
 Set done;out=root;
 const double G=max(1,root.g),r=G*.000002,ch=G*invB*(style==1?2.05:style==2?.31:.91);
 for(int t=1;t<=m;++t){
    if(!(t&7)&&cpu()>=end)return false;
    int inter=m,k=0;for(int j=t;j<=m;++j){k+=deads[j];if(k==j-t+1){inter=j;break;}if(k>j-t+1)return false;}
    const ll old=C+len*totalP+pool;
    const int p=f.off+2*t-1,prev=out.a[p-1];double best=-1.e80;int a=0;
    for(int j=1;j<=m;++j)if(!done[j]){
      const auto&b=d.b[j];if(b.l>t||b.r<t||b.r>inter||(b.need&~done).any())continue;
      const ll bound=C+len*totalP+ll(O[j])*(totalP-P[j])+pool-pending[j];
      if(bound>B)continue;
      auto e=E[prev][b.a];double v=e.g-r*e.e-ch*(bound-old);
      const double center=abs(2*p+1-f.rank[b.a]-f.rank[b.b]);
      v-=(style==2?330.:40.)*center;
      if(t==m){e=E[b.b][d.tail];v+=e.g-r*e.e;}
      if(v>best)best=v,a=j;
    }
    if(!a)return false;
    const auto&b=d.b[a];out.a[p]=b.a;out.a[p+1]=b.b;
    C+=len*P[a];len+=O[a];totalP-=P[a];pool-=pending[a];--deads[b.r];done.set(a);
    for(int j=1;j<=m;++j)if(!done[j])pending[j]-=pairprice(a,j);
 }
 out.assess();if(out.c!=C||!Matchbook::verify(out))return false;
 time+=cpu()-start;++outputs;return true;
}
}
