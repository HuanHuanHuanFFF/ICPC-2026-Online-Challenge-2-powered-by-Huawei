#define C15_HEADER
#include "project.cpp"
#include <bitset>
Plan best;
double bestVal,LIMIT=4.52,fakeClock=0;
bool feasible=false;
int calls=0;
double cpu(){++calls;return fakeClock;}
#include "tail.hpp"
void reset(int size){
    n=size;C::init();
    Q=n*1000;B=1LL<<45;invB=1./B;
    Cbase=2*n;
    Stitch::r=0;
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)E[i][j]={};
    best=Plan();iota(best.a+1,best.a+n+1,1);best.assess();
    bestVal=best.value();calls=0;feasible=true;fakeClock=0.;
}
void unchanged(){
    Plan previous=best;double value=bestVal;
    Stitch::finish();
    assert(bestVal==value&&best.c==previous.c&&best.g==previous.g&&best.e==previous.e);
    assert(equal(best.a+1,best.a+n+1,previous.a+1));
}
void remember(const Plan&p){
    best=p;best.assess();bestVal=best.value();Stitch::save();
    assert(equal(best.a+1,best.a+n+1,Stitch::h[(Stitch::r-1)%32]+1));
}
int main(){
    reset(500);feasible=false;unchanged();assert(calls==0);
    reset(1);Q=0;remember(best);remember(best);unchanged();assert(calls==0);
    reset(500);Q=0;remember(best);remember(best);unchanged();assert(calls==0);
    reset(500);remember(best);unchanged();assert(calls==0);
    reset(500);Plan p=best;
    for(int i=1;i<=65;i++){
        rotate(p.a+1,p.a+2,p.a+n+1);
        remember(p);
        if(i==32||i==33||i==64||i==65){unchanged();assert(best.valid());}
    }
    fakeClock=LIMIT+.2;calls=0;unchanged();assert(calls==1);
    for(int budget:{54,64}){
        reset(4);Q=4000;Cbase=24;
        V[1].o=V[4].o=0;V[2].o=V[3].o=10;
        E[2][1].g=100000;E[3][4].g=90000;E[1][3].g=100000;
        B=budget;invB=1./B;
        remember(best);assert(best.valid()&&best.c==54);
        swap(best.a[1],best.a[2]);swap(best.a[3],best.a[4]);
        remember(best);assert(best.valid()&&best.c==54);
        if(budget==54)unchanged();
        else{
            Stitch::finish();
            assert(best.valid()&&best.c==64&&best.g==294000&&best.a[1]==2&&best.a[2]==1&&best.a[3]==3&&best.a[4]==4);
        }
    }
    reset(11);
    auto id=[](int x){return x+x*x*512;};
    assert((id(5)^id(11))==(id(7)^id(9)));
    Plan x={{0,5,1,7,9,2,3,4,6,8,10,11}},y={{0,7,9,2,1,5,3,4,6,8,10,11}};
    E[5][11].g=E[11][2].g=100000;E[7][9].g=10;
    remember(x);remember(y);
    unchanged();assert(best.valid());
    cout<<"C45: infeasible, singleton, zero quality, one record, ring 32/33/64/65, deadline, hard budget 54/64, XOR collision all checked\n";
}
