// Explicit rank in the full, unpruned W4 tuple order. Verifies both partial
// prefix ranking and that the budget-independent pruning count at a cap is real.
#include "quotient_radius.hpp"
#include <cstdio>
using namespace mquot;
using Count=unsigned long long;
struct Summary {Count records=0,slices=0,partial=0,complete=0;};
static void tuples(int i,Row& z,int d,int n,std::vector<Row>& all){
    if(i>d){z[d+1]=n;all.push_back(z);return;}
    for(int u=z[i-1]+1;u<=n-d+i-1;++u) {
        z[i]=u;tuples(i+1,z,d,n,all);
    }
}
static bool same(const Row& a,const Row& b,const Plan& p,int level){
    for(int i=0;i<=level;++i)if(a[p.step[i].i]!=b[p.step[i].i])return false;
    return true;
}
static void check(const Instance& g,int d,bool optimize,bool windows,bool fixed,Summary& st){
    Pattern pat(d);Plan plan;
    std::vector<Row> all;Row z{};tuples(1,z,d,g.n,all);
    std::vector<int> structural{0};
    do{
        if(!pat.prepare())continue;
        plan.build(pat,windows,optimize);
        std::sort(all.begin(),all.end(),[&](const Row& a,const Row& b){
            for(int h=0;h<d;++h){
                int i=plan.step[h].i;
                if(a[i]!=b[i])return a[i]<b[i];
            }
            return false;
        });
        Row start{};
        for(int k=0;k<int(all.size());++k) {
            ++st.records;
            for(int level=0;level<d;++level) {
                ++st.slices;
                if(!k || !same(all[k-1],all[k],plan,level))start[level]=k;
                require(plan.before(all[k],level)==U64(start[level]),"prefix rank mismatch");
            }
            Vec v=pat.witness(all[k]);Score x;
            bool pass=g.structural(v,x) && (!fixed || (v.front()==0 && v.back()==g.n-1));
            structural.push_back(structural.back()+pass);
        }
    }while(pat.next());
    Solver s(g,true,true,optimize,true);
    for(int cap:{1,2,5,8,13,21,34,55,100,200,500,1000,0}){
        auto a=s.solve(d,cap,fixed);
        require(a.counted && a.covered<structural.size(),"invalid coverage count");
        require(U64(structural[a.covered])==a.structural,"skipped a valid tuple");
        if(a.complete){
            require(a.covered+1==structural.size(),"full count wrong");++st.complete;
        }else{
            require(a.nodes==U64(cap) && a.covered+1<structural.size(),"cap failed");++st.partial;
        }
    }
}
int main(){
    try {
        Summary st;
        for(int k=0;k<4;++k) {
            int n=8;
            Instance g(n);g.B=10000;g.Q=100;g.C0=n;
            std::fill(g.p.begin(),g.p.end(),1);
            if(k&1){g.l[0]=g.r[0]=0;g.r[3]=5;g.l[5]=3;}
            if(k&2)g.dag={{0,3},{0,5},{2,4},{3,6},{5,7}};
            for(int d=1;d<=4;++d)for(int v=0;v<4;++v)check(g,d,v&1,k&1,v&2,st);
        }
        std::printf("tuples=%llu prefix_ranks=%llu stopped=%llu complete=%llu\nPASS\n",
            st.records,st.slices,st.partial,st.complete);
    }catch(const char* msg){std::printf("FAIL %s\n",msg);return 1;}
}

