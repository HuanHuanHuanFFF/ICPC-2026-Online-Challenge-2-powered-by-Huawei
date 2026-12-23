#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <random>
#include "../src/PortWitness.hpp"
using namespace porttree;
int main(){std::mt19937 r(190114377);long long words=0,clauses=0,hard=0,dead=0;
for(int rep=0;rep<700;++rep){int n=4+r()%10,k=1+r()%((n+1)/2);std::vector<int> p(n+1),seq(n+1),c(n+1),l(n+1),u(n+1),pos(n+1);std::vector<std::vector<int>> pre(n+1);std::iota(p.begin(),p.end(),0);std::shuffle(p.begin()+1,p.end(),r);for(int j=0;j<=n;++j)c[p[j]]=p[(j+1)%(n+1)];
for(int i=1;i<=n;++i){auto x=p[i];l[x]=1+r()%i;u[x]=i+r()%(n+1-i);for(int j=1;j<i;++j)if(r()%11==0)pre[x].push_back(p[j]);}
seq=p;std::shuffle(seq.begin(),seq.end(),r);std::vector<Offer> o;for(int j=0;j<k;++j)o.push_back({seq[2*j],seq[2*j+1],0});
Basis b;if(!b.init(n,c.data(),o))abort();std::vector<U> valid;auto isgood=[&](const int*w){for(int i=1;i<=n;++i)pos[w[i]]=i;for(int x=1;x<=n;++x){if(pos[x]<l[x]||pos[x]>u[x])return false;for(int v:pre[x])if(pos[v]>=pos[x])return false;}return true;};
int a[M];for(U z=0;z<=b.full;++z)if(b.route(z,a)){++words;if(isgood(a))valid.push_back(z);}
for(U z=0;z<=b.full;++z)if(b.route(z,a)){
 U lock=(r()&b.full);auto w=witness(b,a,b.full&~lock,[&](int x){return std::make_pair(l[x],u[x]);},[&](int x,auto emit){for(int v:pre[x])emit(v);});
 if((w.kind==0)!=isgood(a))abort();if(!w.kind)continue; ++clauses;hard+=w.kind==2;dead+=!w.choices;
 for(U y:valid)if(!((y^z)&lock)&&!((y^z)&w.choices))abort();
}}
printf("700 finite domains, %lld physical words, %lld violated certificates, %lld precedence and %lld closed with locks; zero false exclusions vs all completions.\n",words,clauses,hard,dead);}
