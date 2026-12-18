namespace FastReply {
constexpr int K=12;
int out[N][K],in[N][K],oc[N],ic[N];
void init(){
 static bool allowed[N][N];
 for(int i=0;i<=n;i++)fill(allowed[i],allowed[i]+n+1,false);
 for(int i=1;i<=n;i++){
  for(int j=0;j<topK[i];j++)allowed[i][nbr[i][j]]=true;
  allowed[0][i]=V[i].l==1;allowed[i][0]=V[i].r==n;
 }
 for(int i=0;i<=n;i++)for(int side=0;side<2;side++){
  pair<int,int> p[N];int count=0;
  for(int j=0;j<=n;j++){
   int x=side?j:i,y=side?i:j;
   if(allowed[x][y])p[count++]={-W[x][y],j};
  }
  int m=count;count=min(count,K);
  partial_sort(p,p+count,p+m);
  (side?ic[i]:oc[i])=count;
  for(int j=0;j<count;j++)(side?in[i]:out[i])[j]=p[j].second;
 }
}
struct Answer {
 double best=0.;
 Move action{};int debt=0,count=0;bool paid=false;
 void offer(int a,int b,int c,int d, double toll){
  int* p=cur.a;
  int x=W[p[a]][p[c+1]],y=W[p[d]][p[b+1]];
  int z=W[p[b]][p[d+1]],s=b==c?0:W[p[c]][p[a+1]];
  if(b==c)y=W[p[d]][p[a+1]];
  int w=b==c?min(x,min(y,z)):min(min(x,y),min(z,s));bool restore=w< -Ledger::S/2;
  if(restore){
   if(w==x)x+=Ledger::S;else if(w==y)y+=Ledger::S;else if(w==z)z+=Ledger::S;else s+=Ledger::S;
   w=b==c?min(x,min(y,z)):min(min(x,y),min(z,s));if(w< -Ledger::S/2)return;
  }
  ++count;
  int amount=x+y+z+s-oldW[p[a]]-oldW[p[b]]-oldW[p[d]]-(b==c?0:oldW[p[c]]);
  Move q{a,b,c,d};q.eval();
  if(cur.c+q.dc>B)return;
  double val=amount-cur.g*invB*q.dc-(restore?toll:0.);
  if(val<=best||!q.ok())return;
  best=val;action=q;paid=restore;
  debt=w==x?a:w==y?a+d-b:w==z?d:a+d-c;
 }
 void query(int t,int k,bool swaps,double toll=0.){
  if(swaps)for(int i=max(1,t);i<=min(n,t+1);i++){
   int l=le(cur.a[i]),h=ri(cur.a[i]);
   for(int j=l;j<=h;j++){
    if(j<i-1&&ri(cur.a[j])>=i)offer(j-1,j,i-1,i,toll);
    if(j>i+1&&le(cur.a[j])<=i)offer(i-1,i,j-1,j,toll);
   }
  }
  if(!k)return;
  auto row=[](int x){return x?ix[x]:0;};
  auto col=[](int x){return x?ix[x]-1:n;};
  auto test=[&](int i,int j){
   int a,b,d;if(t<i&&i<j)a=t,b=i,d=j;
   else if(i<j&&j<t)a=i,b=j,d=t;
   else if(j<t&&t<i)a=j,b=t,d=i;
   else return;
   if(t==d?b-a>spanCap[5][d-b]:d-b>spanCap[5][b-a])return;
   offer(a,b,b,d,toll);
  };
  int x=cur.a[t],y=cur.a[t+1];
  for(int a=0;a<min(k,oc[x]);a++){
   int i=col(out[x][a]);
   for(int b=0;b<min(k,ic[y]);b++)test(i,row(in[y][b]));
   int z=cur.a[i];
   for(int b=0;b<min(k,oc[z]);b++)test(i,col(out[z][b]));
  }
  for(int a=0;a<min(k,ic[y]);a++){
   int j=row(in[y][a]),z=cur.a[j+1];
   for(int b=0;b<min(k,ic[z]);b++)test(row(in[z][b]),j);
  }
 }
};
}
