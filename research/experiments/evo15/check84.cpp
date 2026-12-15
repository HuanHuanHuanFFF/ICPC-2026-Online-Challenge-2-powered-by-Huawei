#define main routeMain
#ifdef DIRECT
#include "../../solvers/CF2291A-Pro-Beam-Codex-V84.2.cpp"
#else
#include "../../solvers/CF2291A-Pro-Beam-Codex-V84.cpp"
#endif
#undef main
#include <random>
#include <cassert>
#include <iostream>

// 对全部可行前缀检查，任何一个合法完成都不得超过该前缀的未来上界。
namespace beam {
int checks=0,valid=0;
void verify(){
    vector<int> order(n);iota(order.begin(),order.end(),1);
    do{
        int pos[N]={};
        ll cost=base,total=0;
        int mass=Q,e=0,last=0;
        bool ok=true;int k=0;
        for(int v:order){
            pos[v]=++k;
            if(k<lo[v] || k>hi[v])ok=false;
            cost+=total*p[v];total+=o[v];
            for(int x:out[v])if(pos[x])ok=false;
            mass+=gain(last,v);e+=risk(last,v);last=v;
        }
        if(!ok || cost>budget || mass<=0)continue;
        ++valid;
        double exact=log(double(mass))-double(cost)/budget-.000002*e;
        State s{};
        s.mass=Q;s.cost=floorCost;
        for(int i=1;i<=n;i++){
            s.deg[i]=indeg[i];s.due[hi[i]]++;
            s.rows+=rowMax[i];s.cols+=colMax[i];s.riskLeft+=ports::maxRisk[i];
            for(int j=1;j<=n;j++){
                s.regret[i]+=extra[j][i];
                s.gap[i]+=ports::gap(i,j);
                if(i<j)s.uncertain+=ports::gap(i,j);
            }
        }
        for(int k=1;k<=n;k++){
            int limit=k,slack=0;
            for(;limit<=n;limit++){
                slack+=1-s.due[limit];
                if(slack<=0)break;
            }
            int j=order[k-1];
            assert(slack==0 && hi[j]<=limit && s.deg[j]==0);
            ports::Bound prices;
            prices.collect(s,k);
            ll lb=s.cost+s.regret[j];
            assert(lb<=cost);
            int q=s.mass+gain(s.seq[k-1],j);
            int raw=min(s.cols-colMax[j],s.rows);
            int r=s.riskSum+risk(s.seq[k-1],j);
            double value=prices.after(s,k,j,limit,lb,q,raw)-.000002*r-double(lb)/budget;
            if(value+1e-8<exact){
                fprintf(stderr,"underestimate n=%d position=%d deadline=%d selected=%d value=%.6f true=%.6f\n",n,k,limit,j,value,exact);
                exit(2);
            }
            ++checks;
            s.seq[k]=j;s.riskSum=r;s.mass=q;s.cost=lb;
            s.rows-=rowMax[j];s.cols-=colMax[j];
            s.deg[j]=-1;--s.due[hi[j]];
            for(int v:out[j])--s.deg[v];
            s.uncertain-=s.gap[j];s.riskLeft-=ports::maxRisk[j];
            for(int v=1;v<=n;v++)s.regret[v]-=extra[j][v],s.gap[v]-=ports::gap(j,v);
        }
        assert(s.cost==cost);
    }while(next_permutation(order.begin(),order.end()));
}
void tests(){
    mt19937 mt(28827);
    for(int rep=0;rep<180;rep++){
        n=rep==0?4:6;
        base=100;Q=30000*n;
        ll length=0;budget=base;
        for(int i=1;i<=n;i++){
            out[i].clear();indeg[i]=0;before[i].reset();
            ports::length[i]=ports::lastLength[i]=ports::maxRisk[i]=0;
            rowMax[i]=colMax[i]=0;
            lo[i]=1;hi[i]=n;
            if(!rep)lo[i]=hi[i]=i;
            else if(rep%3){
                lo[i]=1+mt()%i;hi[i]=i+mt()%(n+1-i);
            }
            o[i]=mt()%50001;p[i]=1+mt()%10000;
            budget+=length*p[i];length+=o[i];
            for(int j=1;j<=n;j++)edge[i][j]=i==j?0:((mt()%100001)<<10)+(mt()%1001);
        }
        if(rep%2)budget+=budget/3;
        floorCost=base;
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(rep%5 && mt()%7==0){
            out[i].push_back(j);indeg[j]++;before[j]|=before[i];before[j].set(i);
        }
        for(int a=1;a<=n;a++)for(int b=1;b<=n;b++)if(a!=b){
            bool ab=before[b][a] || hi[a]<=lo[b];
            bool ba=before[a][b] || hi[b]<=lo[a];
            ll left=1LL*o[a]*p[b],right=1LL*o[b]*p[a];
            ll least=ab?left:ba?right:min(left,right);
            if(a<b)floorCost+=least;
            extra[b][a]=ba?0:left-least;
            if(!ba && lo[a]+1<=hi[b] && lo[b]<=hi[a]+1){
                rowMax[a]=max(rowMax[a],gain(a,b));colMax[b]=max(colMax[b],gain(a,b));
            }
        }
        ports::prepare();
        verify();
    }
    cout<<valid<<" valid orders, "<<checks<<" prefix checks\n";
}
}
int main(){beam::tests();}
