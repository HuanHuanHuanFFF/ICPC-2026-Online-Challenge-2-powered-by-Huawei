// Entire native DAG/interval-window domains, not random numeric tables.
// For n<=5, all Q-ranks are certified by a single prime > all Hadamard bounds.
#include<algorithm>
#include<array>
#include<cstdint>
#include<cstdio>
#include<vector>
#include<unordered_set>
#include<unordered_map>
#include<map>
#include<numeric>
#include<cassert>
using namespace std;
using U=uint64_t;using W=__uint128_t;constexpr U P=(U(1)<<61)-1;
U mul(U a,U b){W t=(W)a*b;U q=(U)(t&P)+(U)(t>>61);return q>=P?q-P:q;}
U sub(U a,U b){return a>=b?a-b:a+P-b;}
U inv(U a){if(a<=1||a==P-1)return a;static unordered_map<U,U> cache;auto it=cache.find(a);if(it!=cache.end())return it->second;U e=P-2,x=a,y=1;while(e){if(e&1)y=mul(y,x);x=mul(x,x);e>>=1;}cache[a]=y;return y;}
struct Mask{U lo=0,hi=0;void put(int i){(i<64?lo:hi)|=U(1)<<(i%64);}bool test(int i)const{return ((i<64?lo:hi)>>(i%64))&1;}bool operator==(const Mask&m)const{return lo==m.lo&&hi==m.hi;}Mask operator&(const Mask&m)const{return {lo&m.lo,hi&m.hi};}bool has(const Mask&m)const{return (m.lo&~lo)==0 && (m.hi&~hi)==0;}};
struct Hash{size_t operator()(const Mask &m)const{return m.lo*0x9e3779b185ebca87ULL+(m.hi^(m.hi>>24))*0x517cc1b727220a95ULL;}};
using Row=array<U,24>;
struct Basis{int k;Row b[24]{};int rank=0;Basis(int k):k(k){};void add(Row a){for(int i=0;i<k;i++)if(a[i]){if(b[i][i]){U z=a[i];for(int j=i;j<k;j++)a[j]=sub(a[j],mul(z,b[i][j]));}else{U z=inv(a[i]);for(int j=i;j<k;j++)b[i][j]=mul(a[j],z);rank++;return;}}}};
struct Core{Mask m;Row row;};
int main(){
 for(int n=2;n<=5;n++){
  vector<vector<int>> perm;map<vector<int>,int> id;vector<int> p(n);iota(p.begin(),p.end(),0);Mask ALL;
  do{id[p]=(int)perm.size();ALL.put(id[p]);perm.push_back(p);}while(next_permutation(p.begin(),p.end()));
  const int f=perm.size(),d=1+(n-1)*(n-1),h=(n-1)*(n-2)/2;vector<Row> mat(f);vector<vector<int>> ix(f,vector<int>(n));vector<vector<int>> ek(n,vector<int>(n,-1));int now=0;
  for(int i=0;i<n-1;i++)for(int j=i+1;j<n-1;j++)ek[i][j]=now++;
  for(int r=0;r<f;r++){auto &a=perm[r];mat[r][0]=1;
   for(int t=0;t<n;t++){ix[r][a[t]]=t;if(t<n-1&&a[t]<n-1)mat[r][1+a[t]*(n-1)+t]=1;}
   for(int i=0;i<n-1;i++)for(int j=i+1;j<n-1;j++)mat[r][d+ek[i][j]]=(ix[r][i]<ix[r][j]);}
  unordered_set<Mask,Hash> dags{ALL},wds{ALL};
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){Mask e;for(int r=0;r<f;r++)if(ix[r][i]<ix[r][j])e.put(r);auto newd=dags;for(Mask m:dags)newd.insert(m&e);dags=move(newd);}
  for(int i=0;i<n;i++){vector<Mask> opts;for(int lo=0;lo<=i;lo++)for(int hi=i;hi<n;hi++){Mask e;for(int r=0;r<f;r++)if(lo<=ix[r][i]&&ix[r][i]<=hi)e.put(r);opts.push_back(e);}
   unordered_set<Mask,Hash> nw;for(Mask m:wds)for(Mask o:opts)nw.insert(m&o);wds=move(nw);}
  unordered_set<Mask,Hash> domains;for(Mask a:dags)for(Mask b:wds)domains.insert(a&b);
  vector<Core> cores;unordered_set<Mask,Hash> same;
  auto add_core=[&](vector<int> plus,vector<int> minus){Core z{};for(int s:plus)z.m.put(s);for(int s:minus)z.m.put(s);if(!same.insert(z.m).second)return;
    for(int j=0;j<h;j++){int t=0;for(int s:plus)t+=(int)mat[s][d+j];for(int s:minus)t-=(int)mat[s][d+j];z.row[j]=t<0?P+t:t;}
    cores.push_back(z);};
  for(int r=0;r<f;r++){auto a=perm[r];
   for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)for(int k=j+1;k<n;k++){int x=a[i],y=a[j],z=a[k];if(x>y||y>z)continue;vector<int> v{x,y,z},ps,ms;
    do{auto q=a;q[i]=v[0];q[j]=v[1];q[k]=v[2];int a0=(v[0]>v[1])+(v[0]>v[2])+(v[1]>v[2]);(a0%2?ms:ps).push_back(id.at(q));}while(next_permutation(v.begin(),v.end()));add_core(ps,ms);}
   for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)for(int k=j+1;k<n;k++)for(int l=k+1;l<n;l++){if(a[i]>a[k]||a[j]>a[l])continue;
    auto b=a,c=a;swap(b[i],b[k]);swap(c[j],c[l]);auto d=b;swap(d[j],d[l]);add_core({r,id.at(d)},{id.at(b),id.at(c)});}
  }
  int bad=0,positive=0,sqneeded=0;long long nrows=0;
  for(Mask S:domains){Basis whole(d+h),s0(d),lc(h),tri(h);
   for(int r=0;r<f;r++)if(S.test(r)){whole.add(mat[r]);s0.add(mat[r]);nrows++;}
   for(auto &e:cores)if(S.has(e.m)){lc.add(e.row);if(__builtin_popcountll(e.m.lo)+__builtin_popcountll(e.m.hi)==6)tri.add(e.row);}
   int real=whole.rank-s0.rank;positive+=real>0;sqneeded+=real>tri.rank;
   if(real!=lc.rank){if(!bad)printf("COUNTER n=%d mask=(%llu,%llu) full=%d local=%d\n",n,(unsigned long long)S.lo,(unsigned long long)S.hi,real,lc.rank);bad++;}
  }
  printf("n=%d linear_orders=%d poset_domains=%zu window_domains=%zu combined_domains=%zu raw_order_rows=%lld local_templates=%zu nonzero_obstructions=%d triangle_alone_insufficient=%d missing_circuits=%d\n",n,f,dags.size(),wds.size(),domains.size(),nrows,cores.size(),positive,sqneeded,bad);fflush(stdout);
 }
}
