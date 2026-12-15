// Standalone property test; never submitted.
#define main candidate_main
#include "candidate.cpp"
#undef main
#include <cassert>

static int tests, legalCount;
static double optimum;
static bool onTape;
static Sol cand;
static bool legal(const Sol &s){
    bool used[N]={};
    for(int i=1;i<=n;++i){
        int v=s.a[i];
        if(v<1||v>n||used[v]||lo[v]>i||hi[v]<i)return false;
        for(int u:pred[v])if(!used[u])return false;
        used[v]=true;
    }
    return true;
}
static double linear(const Sol &s){
    double z=0.;
    i64 pref=0;
    for(int i=1;i<=n;++i){
        int u=s.a[i];
        z+=E[s.a[i-1]][u]-price*pref*P[u];
        pref+=O[u];
    }
    return z;
}
static void enumerate(int i,int j,int at){
    const auto &A=grid.A,&D=grid.D;
    if(i==A.k&&j==D.k){
        if(legal(cand)){
            ++legalCount;
            optimum=max(optimum,linear(cand));
        }
        return;
    }
    for(int d=0;d<2;++d){
        const Track &t=d?D:A;
        int h=d?j:i;
        if(h==t.k)continue;
        const Car &c=t.x[h+1];
        int z=onTape?tape.pos[i+j+1]:at;
        for(int l=c.start;l<=c.end;++l)cand.a[z++]=cur.a[l];
        enumerate(i+!d,j+d,z);
    }
}
int main(){
    limit=1e8;
    loom.init();
    int fron=0,tapes=0,nontrivial=0;
    for(int trial=0;trial<5000;++trial){
        n=7+rn(8);Q=50*n;
        cur=Sol{};
        for(int i=1;i<=n;++i){
            cur.a[i]=i;pred[i].clear();succ[i].clear();
            for(int j=1;j<=n;++j)gain[i][j]=uni()*100,risk[i][j]=uni();
            O[i]=rn(50001);P[i]=1+rn(10000);
        }
        for(int i=n;i>1;--i)swap(cur.a[i],cur.a[1+rn(i)]);
        for(int i=1;i<=n;++i){
            int u=cur.a[i];lo[u]=1;hi[u]=n;
            if(trial%4){
                lo[u]=1+rn(i);hi[u]=n-rn(n-i+1);
                if(!rn(9))lo[u]=hi[u]=i;
            }
            for(int j=i+1;j<=n;++j)if(rn(10)==0){
                int v=cur.a[j];succ[u].push_back(v);pred[v].push_back(u);
            }
        }
        cur.eval();budget=cur.cost+1;price=(.1+uni()*4)*n/budget;
        bool repair=!rn(11);refresh(repair);
        onTape=rn(2);
        bool active;
        if(onTape){
            active=tape.make(.25+.75*uni(),.2+.5*uni(),rn(3)?1:2+rn(2));
        }else{
            grid.make(.15+.55*uni(),.25+.75*uni(),rn(2),rn(4)?0:.92);
            active=grid.trim();
        }
        if(!grid.A.k||!grid.D.k)continue;
        ++tests;tapes+=onTape;nontrivial+=active;
        optimum=-1e80;cand=cur;enumerate(0,0,1);
        Sol s=cur;
        if(active){
            if(onTape)loom.run<true>(s,0);else loom.run<false>(s,0);
        }
        assert(legal(s));
        assert(abs(optimum-linear(s))<1e-7);
        if(active){
            if(onTape)loom.run<true>(s,.125);else loom.run<false>(s,.125);
            assert(legal(s));
        }
        s=cur;
        if(frontier.run(s,5,5+rn(12),.25+.75*uni(),repair)){
            ++fron;
            assert(legal(s));
            assert(linear(s)>=linear(cur)-1e-7);
        }
    }
    printf("grids=%d tape=%d nontrivial=%d legal=%d frontier_changes=%d\n",tests,tapes,nontrivial,legalCount,fron);
}
