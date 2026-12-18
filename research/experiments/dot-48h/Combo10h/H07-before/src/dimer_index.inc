struct IntervalIndex {
 static constexpr int K=10;
 uint8_t logs[N];
 int16_t L[K][N],R[K][N];
 Bits pref[N],bad[K][N];
 bool has;
 void reset(const Bowl&f){
   const int n=f.t;has=false;pref[0].reset();logs[0]=logs[1]=0;
   for(int i=1;i<=n;++i){
      if(i>1)logs[i]=logs[i>>1]+1;
      L[0][i]=f.lw[i];R[0][i]=f.rw[i];bad[0][i]=f.v[f.a[i]].child;has|=bad[0][i].any();
      pref[i]=pref[i-1];pref[i].set(f.a[i]);
   }
   for(int k=1;1<<k<=n;++k){const int h=1<<(k-1);
      for(int j=1;j+2*h-1<=n;++j){
         L[k][j]=min(L[k-1][j],L[k-1][j+h]);R[k][j]=min(R[k-1][j],R[k-1][j+h]);
         if(has)bad[k][j]=bad[k-1][j]|bad[k-1][j+h];
      }
   }
 }
 bool movable(const Bowl&f,int a,int b,int dist)const{
    if(a==b||!dist)return true;const int* z=dist>0?f.rw:f.lw;dist=abs(dist);
    if(z[a+1]<dist||z[b]<dist)return false;
    if(b-a<=2)return true;
    int k=logs[b-a],high=b-(1<<k)+1;auto& w=z==f.rw?R:L;
    return w[k][a+1]>=dist&&w[k][high]>=dist;
 }
 bool hits(int a,int b,int l,int r)const{
    if(!has||a==b||l==r)return false;
    const int k=logs[b-a],high=b-(1<<k)+1;
    return ((bad[k][a+1]|bad[k][high])&(pref[r]^pref[l])).any();
 }
 bool permitted(const Bowl&f,const Patch&q)const{
    const int a=q.l,b=q.i,c=q.j,d=q.r;
    return movable(f,a,b,d-b)&&movable(f,c,d,a-c)&&movable(f,b,c,(d-c)-(b-a))&&!hits(a,b,b,d)&&!hits(b,c,c,d);
 }
};
