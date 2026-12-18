// T69. Exhaust all independent transposition outcomes. Both terminals are allowed.
#include <array>
#include <algorithm>
#include <vector>
#include <cmath>
#include <numeric>
#include <cstdint>
#include <cstdio>
#include <cassert>
#include <random>
#include "switch_field.hpp"
using namespace SwitchField;
using namespace std;
Field f;
using L=long long;
int main(){
    mt19937_64 rng(1414624453);
    puts("n,trial,k,choices,queries,covered,variance,rel_ratio,rel_credit,rel_bill,rel_variance");
    for(int n=2;n<=17;n++)for(int rep=0;rep<24;rep++){
        f.clear(n);
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)f.W[i][j]=int(rng()%2000001)-1000000;
        for(int i=1;i<=n;i++){
            f.pay[i]={double(1+rng()%10000),double(rng()%50001)};
            if(rep==0)f.pay[i].o=0;
            if(rep==1)f.pay[i]={10000.,50000.};
            if(rep==2)f.pay[i].o=2*f.pay[i].p;
        }
        int k=rep<3?(n+1)/2:rep%((n+1)/2+1);
        vector<int> h(n+1);iota(h.begin(),h.end(),0);shuffle(h.begin(),h.end(),rng);
        for(int i=0;i<k;i++){
            int a=h[i*2],b=h[i*2+1];
            if(a>b)swap(a,b);
            f.add(a,b,rep<3?1.:double(1+rng()%15));
        }
        f.build();
        struct Stat{long double mass,sum,sq,credit;};
        Stat vals[19][19]={};
        L orig=0,s0=0;
        for(int i=1;i<=n;i++)orig+=L(f.pay[i].p)*L(f.pfx[i].o);
        for(int i=0;i<=n;i++)s0+=L(f.W[i][i]);
        long double weight=0,ref=0,refC=0;
        for(int mask=0;mask<1<<k;mask++){
            vector<int> p(n+1),t(n+1,-1),inv(n+1);
            for(int i=0;i<=n;i++)p[i]=(i+1)%(n+1);
            L w=1;
            for(int i=0;i<k;i++){
                auto [a,b,d]=f.pair[i];
                if(mask>>i&1)swap(p[a],p[b]);else w*=L(d);
            }
            int count=0;
            for(int i=0;i<=n;i++){
                inv[p[i]]=i;
                if(t[i]!=-1)continue;
                for(int j=i;t[j]<0;j=p[j])t[j]=count;
                count++;
            }
            auto evaluate=[&](Stat &u){
                L gain=0,o=0,b=0;int x=0;
                for(int j=0;j<=n;j++){
                    gain+=L(f.W[x][p[x]?p[x]-1:n]);
                    x=p[x];o+=L(f.pay[x].o);b+=o*L(f.pay[x].p);
                    assert((x==0)==(j==n));
                }
                L cost=b-orig;
                u.mass+=w;u.sum+=static_cast<long double>(w)*cost;
                u.sq+=static_cast<long double>(w)*cost*cost;
                u.credit+=static_cast<long double>(w)*(gain-s0);
            };
            if(count==1){
                Stat u{};evaluate(u);weight+=w;ref+=u.sum;refC+=u.credit;
            }
            if(count!=2)continue;
            for(int x=0;x<=n;x++)for(int y=0;y<=n;y++)if(t[x]!=t[y]){
                int k0=inv[y];swap(p[x],p[k0]);assert(p[x]==y);
                evaluate(vals[x][y]);swap(p[x],p[k0]);
            }
        }
        assert(abs(ref/weight-f.mean)<.005L+1.e-10L*abs(ref/weight));
        assert(abs(refC/weight-f.base)<.0001L);
        int count=0,positive=0;
        long double e[4]={};
        for(int x=0;x<=n;x++)for(int y=0;y<=n;y++){
            auto q=f.query(x,y);auto u=vals[x][y];
            if(!u.mass){assert(!q.ratio);continue;}
            assert(q.ratio>0);count++;
            long double c=u.sum/u.mass,v=u.sq/u.mass-c*c;
            if(v>100)positive++;
            e[0]=max(e[0],abs(q.ratio-u.mass/weight)/(1+u.mass/weight));
            e[1]=max(e[1],abs(q.credit-u.credit/u.mass)/1.e6L);
            e[2]=max(e[2],abs(q.bill-c)/(1+static_cast<long double>(f.pfx[n].p)*f.pfx[n].o));
            e[3]=max(e[3],max(0.L,v-q.variance)/powl(1+static_cast<long double>(f.pfx[n].p)*f.pfx[n].o,2));
        }
        for(double v:e)assert(v<1.e-8);
        printf("%d,%d,%d,%d,%d,%d,%d,%.10g,%.10g,%.10g,%.10g\n",n,rep,k,1<<k,(n+1)*n,count,positive,double(e[0]),double(e[1]),double(e[2]),double(e[3]));
    }
}
