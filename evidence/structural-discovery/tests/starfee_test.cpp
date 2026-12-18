#include <random>
#include <iostream>
#include <numeric>
#include <cstdlib>
#include "../src/StarFee.hpp"
using namespace starfee;using namespace std;
int main(){mt19937 r(619021783);ll checked=0,legal=0,odd=0,stronger=0,direct=0,exact=0;for(int rep=0;rep<450;++rep){
 int k=3+r()%5;vector<Block>b(k);vector<int> a(k);iota(a.begin(),a.end(),0);int n=0;for(auto &s:b){s.len=1+r()%5;n+=s.len;}
 vector<vector<bool>>dag(k,vector<bool>(k));int start=1;
 for(int i=0;i<k;i++){auto&s=b[i];s.lo=1+r()%start;s.hi=start+r()%(n-start-s.len+2);s.o=r()%3000;s.p=1+r()%7000;start+=s.len;for(int j=0;j<i;++j)if(r()%6==0)dag[j][i]=true;}
 Floor f;if(!f.init(b,0,[&](int i,int j){return bool(dag[i][j]);}))abort();vector<pair<ll,ll>>wei(k*k);
 for(int i=0;i<k;i++)for(int j=0;j<k;j++)wei[i*k+j]=f.cost4(i,j);
 do{int p=1;ll mass=0,c=0,v=4*f.base,w=v;vector<int>pos(k);bool yes=true;for(int i=0;i<k;++i){int x=a[i];pos[x]=i;yes&=b[x].lo<=p&&p<=b[x].hi;p+=b[x].len;c+=mass*b[x].p;mass+=b[x].o;if(i){auto [a0,b0]=wei[a[i-1]*k+x];v=min(inf,v+a0);w=min(inf,w+b0);}}
 for(int i=0;i<k;i++)for(int j=i+1;j<k;j++)if(dag[i][j]&&pos[i]>=pos[j])yes=false;
 ++checked;if(!yes)continue;++legal;if(v>4*c||w>4*c)abort();stronger+=w>v;direct+=v>w;exact+=max(v,w)==4*c;
 }while(next_permutation(a.begin(),a.end()));}
 cout<<checked<<" block permutations, "<<legal<<" legal. Star/direct totals above one another "<<stronger<<"/"<<direct<<"; max exact "<<exact<<"; zero unsafe bounds.\n";}
