// Offline certifier. A full root follows the ordinary input.
void emit(Anchors::I x){
 if(x<0)putchar('-'),x=-x;
 if(x>=10)emit(x/10);
 putchar('0'+int(x%10));
}
int main(){
 using namespace Anchors;
 read();
 for(int i=1;i<=n;i++)cur.a[i]=Input::read();
 cur.assess();
 bool exact=solve(cur,1.5);
 printf("%d %d %d %lld %d %d %.6f\n",int(exact),rep,k,cur.c,cur.g,cur.e,cpu());
 for(int i=1;i<=n;i++)printf("%d%c",cur.a[i]," \n"[i==n]);
 if(exact){
  for(int i=1;i<=k;i++){printf("%d %d ",row[i],slot[i]);emit(u[i]);putchar(' ');emit(v[i]);putchar('\n');}
 }
}
