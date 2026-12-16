// A full conditional scan around one pivot. Discards the parent endpoint filter.
template<int side>inline void fullFlank(const int *limit,int *floor,int *middle,double goal,double base){
 const int x=side>0?pivot:n-pivot,last=n-x;
 int *p=cur.a,room[N],block[N],stack[N],troom=n,flat=n,mid=n;
 for(int t=1;t<=last;t++){
  int i=x+t,j=side>0?i:n+1-i;
  int left=side>0?sl[j]:sr[j],right=side>0?sr[j]:sl[j];
  room[t]=troom=min(troom,right);
  flat=min(flat,left);
  int z=left;
  for(int y:(side>0?V[p[j]].pre:V[p[j]].suc)){
   int s=(side>0?ix[y]:n+1-ix[y])-x;
   if(s>0)z=min(z,s-1);
   else if(side<0)mid=min(mid,-s);
  }
  block[t]=z;
  if(side<0)middle[t]=min(mid,flat);
  else floor[t]=flat;
 }
 int top=0;
 for(int t=last-1;t>=1;t--){
  if(base+highest>goal)return;
  if(block[t+1]<t)stack[top++]=t+1;
  while(top&&block[stack[top-1]]>=t)--top;
  int end=min(t+min(room[t],limit[t]),top?stack[top-1]-1:last);
  for(int u=t+1;u<=end;u++){
   if(side>0)tryIt<false,true>(pivot,pivot+t,pivot+u);
   else tryIt<true,true>(pivot-u,pivot-t,pivot);
  }
 }
}
void fullPivot(const int* limit,double goal,double base){
 int floor[N],middle[N];
 fullFlank<1>(limit,floor,middle,goal,base);
 if(base+highest>goal)return;
 fullFlank<-1>(limit,floor,middle,goal,base);
 int cap=n-pivot;
 for(int t=1;t<=pivot;t++){
  if(base+highest>goal)return;
  cap=min(cap,middle[t]);while(cap&&floor[cap]<t)--cap;
  if(!cap)break;
  int end=min(cap,limit[t]);
  for(int u=1;u<=end;u++)tryIt<false,true>(pivot-t,pivot,pivot+u);
 }
}
