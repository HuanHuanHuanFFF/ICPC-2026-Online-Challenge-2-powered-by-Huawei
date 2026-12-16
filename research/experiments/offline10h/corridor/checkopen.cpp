#define C15_HEADER
#include "project.cpp"
namespace Ledger {constexpr int S=1<<23;}
int W[N][N];double price;
#include "floating.hpp"
namespace C{
FloatPath::Engine choice;
void test(int count){
    mt19937 gen(173341);
    int wins=0,no=0;ll options=0,paths=0;
    for(int r=0;r<count;r++){
        n=2+gen()%9;init();Q=n*38723;Cbase=9;
        Plan p,q,z;iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,gen);q=p;shuffle(q.a+1,q.a+n+1,gen);
        for(int x=1;x<=n;x++){
            V[x].p=1+gen()%10000;V[x].o=gen()%50001;
            for(int y=1;y<=n;y++){
                E[x][y]={int(gen()%100001),int(gen()%1001)};
                W[x][y]=gen()%7?int(gen()%200001)-100000:-Ledger::S;
            }
        }
        int before[N]={},fresh[N]={};
        for(int i=1;i<n;i++){before[q.a[i]]=q.a[i+1];fresh[p.a[i]]=p.a[i+1];}
        p.assess();q.assess();B=max(p.c,q.c);invB=1./B;
        price=Q+gen()%10000;
        auto rr=radial(p,q);
        bool ok[1024]={};
        for(auto&v:rr){
            int bits=0;
            for(int t=1;t<=n;t++){bits|=1<<(v.a[t]-1);ok[bits]=true;}
        }
        Plan w;double best=-1.e80;bool restricted=r%2;
        double beta=r%3?.81:1.;
        auto dfs=[&](auto&&self,int t,int mask)->void{
            if(t>n){
                ++paths;w.assess();
                for(int j=1;j<n;j++){
                    int x=w.a[j],y=w.a[j+1];
                    if(W[x][y]>=0||W[x][y]<=-Ledger::S/2||before[x]==y||(restricted&&fresh[x]!=y))continue;
                    best=max(best,tval(w,int(price))-beta*W[x][y]);++options;
                }
                return;
            }
            for(int x=1;x<=n;x++){
                int b=1<<(x-1);
                if(!(mask&b)&&ok[mask|b]){w.a[t]=x;self(self,t+1,mask|b);}
            }
        };
        dfs(dfs,1,0);
        auto root=choice.solve(p,q,z,before,fresh,restricted,beta);
        if(root<0){assert(best<-1.e70);++no;continue;}
        int h=1;while(h<=n&&z.a[h]!=root)++h;
        assert(h<n&&structok(z));
        int next=z.a[h+1];
        assert(W[root][next]<0&&W[root][next]>-Ledger::S/2&&before[root]!=next&&(!restricted||fresh[root]==next));
        assert(abs(tval(z,int(price))-beta*W[root][next]-best)<1.e-5&&abs(choice.projected-best)<1.e-5);
        ++wins;
    }
    cout<<"samples "<<count<<" paths "<<paths<<" options "<<options<<" feasible "<<wins<<" empty "<<no<<"\n";
}
}
int main(){C::test(50000);}
