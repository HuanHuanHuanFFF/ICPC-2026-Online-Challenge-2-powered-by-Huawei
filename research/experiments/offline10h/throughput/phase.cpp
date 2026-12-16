// Same segmentation domain, with a second tangent through its first selected answer.
#include "mosaic.hpp"
#include <chrono>
using rotation_frontier::Wide;
int main(){
    string name,stage;int N,records;
    rotation_frontier::Table t;
    cout<<"case,stage,time,at,rows,rotations,root,actual,delta,fee,qg,risk,parts,touch,honest_first,cert,gap,elapsed_us,cert_us\n"<<fixed<<setprecision(13);
    while(cin>>name>>N>>records){
        read(name);assert(n==N);
        for(int i=0;i<records;i++){
            double at,sec;
            cin>>stage>>sec>>at;
            for(int j=1;j<=n;j++)cin>>a[j];a[n+1]=0;
            Value old=check();assert(old.c<=B);
            auto start=chrono::steady_clock::now();
            t.build(n,a,v);
            auto solve=[&](int price){
                auto edge=[&](int x,int y){auto k=h[a[x]][a[y]];return Wide(B)*(500000LL*k.g-1LL*price*k.e);};
                return rotation_frontier::tile(n,t,po,pp,500000LL*price,edge);
            };
            auto examine=[&](const rotation_frontier::Tiling& q){
                int copy[505],z[505],u[505];copy_n(a,n+2,copy);copy_n(po,n+1,z);copy_n(pp,n+1,u);
                for(int j=1;j<=n;j++)a[j]=copy[q.ranks[j]];
                auto r=check();
                copy_n(copy,n+2,a);copy_n(z,n+1,po);copy_n(u,n+1,pp);return r;
            };
            auto tangent=[&](Value f,int price){
                return Wide(B)*(500000LL*(f.g-old.g)-1LL*price*(f.e-old.e))-Wide(500000)*price*(f.c-old.c);
            };
            auto trial=solve(old.g);Value winner=examine(trial);
            assert(tangent(winner,old.g)==trial.value);
            bool first=(winner.c<=B&&winner.score()>=old.score());
            if(!first)winner=old;
            auto t1=chrono::steady_clock::now();
            Wide gap=trial.value-tangent(winner,old.g);
            if(winner.g!=old.g){
                auto second=solve(winner.g);
                auto next=examine(second);
                assert(second.value==tangent(next,winner.g));
                gap=second.value-tangent(winner,winner.g);
                if(gap>0)cerr<<"gap "<<name<<" "<<stage<<" "<<old.g<<" "<<winner.g<<" "<<next.g<<"\n";
            }
            assert(gap>=0);
            auto end=chrono::steady_clock::now();
            auto delta=[](auto a,auto b){return chrono::duration<double,micro>(a-b).count();};
            cout<<name<<","<<stage<<","<<sec<<","<<at<<","<<t.rows.size()<<","<<t.total<<","<<old.score()<<","<<winner.score()<<","<<winner.score()-old.score()<<","<<winner.c<<","<<winner.g<<","<<winner.e<<","<<trial.moved<<","<<trial.touching<<","<<first<<","<<(gap==0)<<","<<(long double)gap/(500000.L*winner.g*B)<<","<<delta(t1,start)<<","<<delta(end,t1)<<"\n";
        }
    }
}
