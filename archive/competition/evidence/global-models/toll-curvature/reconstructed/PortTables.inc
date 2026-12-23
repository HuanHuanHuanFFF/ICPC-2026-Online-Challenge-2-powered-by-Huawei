#pragma GCC push_options
#pragma GCC optimize("O3")
namespace PortTables {
constexpr int W16=16, NB=32;
uint64_t sums[NB][1<<W16];
uint16_t pre[N][NB],suc[N][NB],lt[N][NB],full[NB];int names[N],at[N],bn;
inline ll massO(uint64_t s){return s>>32;}
inline ll massP(uint64_t s){return s&UINT64_C(0xffffffff);}
void init(const bitset<N>*must,const bitset<N>*pred){
 bn=(n+W16-1)/W16;
 for(int i=0;i<n;++i)names[i]=i+1;
 stable_sort(names,names+n,[](int x,int y){return ll(V[x].o)*V[y].p<ll(V[y].o)*V[x].p;});
 for(int i=0;i<n;++i){at[names[i]]=i;}
 for(int x=1;x<=n;++x){
   memset(pre[x],0,sizeof pre[x]);memset(suc[x],0,sizeof suc[x]);
   for(int j=0;j<n;++j){int q=j/W16,b=j%W16;pre[x][q]|=(int(pred[x].test(names[j]))<<b);suc[x][q]|=(int(must[x].test(names[j]))<<b);}
 }
 for(int k=0;k<bn;++k){
   int size=min(W16,n-k*W16);full[k]=(1<<size)-1;
   uint64_t one[W16]={};
   for(int j=0;j<size;++j){auto&h=V[names[W16*k+j]];one[j]=(uint64_t(h.o)<<32)|h.p;}
   sums[k][0]=0;
   for(unsigned z=1;z<=full[k];++z)sums[k][z]=sums[k][z&(z-1)]+one[__builtin_ctz(z)];
 }
 for(int j=0;j<=n;++j)for(int k=0;k<bn;++k)lt[j][k]=(1<<clamp(j-k*W16,0,W16))-1;
}
ll price(int u,int v,bool prepaid_direct){
 if(!u||!v)return 0;
 ll direct=prepaid_direct?0:max(0,V[u].o*V[v].p-V[v].o*V[u].p);
 int iu=at[u],iv=at[v];
 int a=iu<iv?u:v,b=iu<iv?v:u,j=at[a],k=at[b];
 int oso=V[u].o+V[v].o,psp=V[u].p+V[v].p;
 int lo=j+1,hi=k;
 while(lo<hi){int m=(lo+hi)/2,z=names[m];if(ll(V[z].o)*psp<=ll(oso)*V[z].p)lo=m+1;else hi=m;}
 int mid=lo;
 uint64_t A=0,C=0,H1=0,H2=0,L1=0,L2=0;
 for(int z=0;z<bn;++z){
   const unsigned pu=pre[u][z],pv=pre[v][z],su=suc[u][z],sv=suc[v][z],fr=full[z]&~(pu|pv|su|sv);
   A+=sums[z][fr&lt[mid][z]&~lt[j+1][z]];
   C+=sums[z][fr&lt[k][z]&~lt[mid][z]];
   H1+=sums[z][pv&~pu&~lt[iu+1][z]];
   H2+=sums[z][pu&~pv&~lt[iv+1][z]];
   L1+=sums[z][sv&~su&lt[iu][z]];
   L2+=sums[z][su&~sv&lt[iv][z]];
 }
 auto prePay=[&](uint64_t m,int f){return massO(m)*V[f].p-massP(m)*V[f].o;};
 return 2*direct+prePay(A,a)-prePay(C,b)+prePay(H1,u)+prePay(H2,v)-prePay(L1,u)-prePay(L2,v);
}
}
#pragma GCC pop_options
