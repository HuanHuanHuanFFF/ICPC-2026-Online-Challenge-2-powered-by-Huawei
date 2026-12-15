// A complete, finite one-step census, *not* a timed solver.
#define REPLAY_CENSUS
#include "experiment.cpp"

namespace replay {
vector<pair<int,int>> possible;
// Rank ties keep enumeration order. Unchanged outsiders need only their
// first two order statistics, since the proposed v leaves that set.
void collectPairs(const int *idx,double jitter) {
    int m=int(pool.size());
    auto better=[](double a,int i,double b,int j) {
        return a>b || (a==b&&i<j);
    };
    auto wins=[&](int i,int j) {
        return j==-1 || better(pool[i].m.rank,i,pool[j].m.rank,j);
    };
    auto inner=[&](int i) {
        return idx[0]==i||idx[1]==i||idx[2]==i||idx[3]==i;
    };
    int bestOut=-1,second=-1;
    for(int v=0;v<m;++v)if(!inner(v)) {
        if(wins(v,bestOut))second=bestOut,bestOut=v;
        else if(wins(v,second))second=v;
    }
    for(int i=0;i<4;++i) {
        int u=idx[i],w=idx[i==3?2:3];
        for(int v=0;v<m;++v)if(!inner(v)) {
            int z=v==bestOut?second:bestOut;
            double a=pool[u].base+jitter*globalSearch::gumbel[pool[v].g];
            double b=pool[v].base+jitter*globalSearch::gumbel[pool[u].g];
            // Weakest unchanged top w already beats all unchanged outs.
            bool ok=better(pool[w].m.rank,w,a,u) && better(b,v,a,u)
                    && (z<0 || better(b,v,pool[z].m.rank,z));
            if(m<=18) {
                int beatU=0,beatV=0;
                for(int j=0;j<m;++j) {
                    double r=j==u?a:j==v?b:pool[j].m.rank;
                    beatU+=better(r,j,a,u);
                    beatV+=better(r,j,b,v);
                }
                assert(ok==(beatU>=4&&beatV<4));
            }
            if(ok)possible.emplace_back(i,v);
        }
    }
}

struct Census {
    Stats stats;
    ll pairs=0,starts=0;
    double exchange=0,first=0,changed=0,won=0,high=0;
    explicit Census(string name):stats(move(name)){}
    // Cache only within one t. A changed first route determines its whole
    // continuation because all edits were confined to t.
    map<array<int,N>,Route> memo;
    void trial(Change e,double prob) {
        int t=e.t;
        oneTree=true;
        Result step=run(origin,baseField,t,&hist.pre[t],nullptr,&e);
        assert(e.stage==3 && step.until==t+1);
        oneTree=false;
        exchange+=prob;
        bool diff=step.first.r.a!=hist.pre[t+1].r.a;
        Route result=parent;
        if(diff) {
            first+=prob;
            auto it=memo.find(step.first.r.a);
            if(it==memo.end()) {
                ++starts;
                if(t+1==H || ((t+1)%6==0 && double(t-5)/H>.59 && step.first.r.a==origin.r.a))
                    result=step.first.r;
                else result=run(origin,baseField,t+1,&step.first,&hist).end;
                memo.emplace(step.first.r.a,result);
                auto full=run(origin,baseField,t,&hist.pre[t],&hist,&e);
                assert(full.end.a==result.a);
            } else result=it->second;
        }
        if(result.a!=parent.a)changed+=prob;
        if(result.a!=origin.r.a && points(result)>threshold+1e-9)won+=prob;
        if(result.a!=origin.r.a && points(result)>threshold+.005)high+=prob;
        stats.observe(result,diff,!diff);
    }
    void compute(bool veto,double acquisition) {
        reset(parent);
        stats.top=parent;
        double begin=elapsed(),sched=cpu();
        ll usefulCount=ll(useful(hist).size());
        for(int t=0;t<hist.end;++t) {
            auto &meta=hist.treeInfo[t];
            memo.clear();
            if(veto) {
                for(int j=0;j<meta.depth;++j) {
                    auto [k,omit]=meta.used[j];
                    trial({t,k,true,omit},1./usefulCount);
                }
                pairs+=meta.depth;
                continue;
            }
            for(int k=0;k<meta.nodes;++k) {
                ++stats.slots;
                Change e{t,k};
                possible.clear();
                collect=true;
                run(origin,baseField,t,&hist.pre[t],nullptr,&e);
                collect=false;
                assert(e.stage==1||e.stage==2);
                if(e.count<5)continue;
                pairs+=4LL*(e.count-4);++stats.enough;
                stats.m+=e.count;
                for(auto [a,b]:possible) {
                    forcedRank=a;forcedOutside=b;
                    trial({t,k},1./(4.*(e.count-4)*H*K));
                }
            }
        }
        stats.tries=veto?pairs:H*K;
        stats.archive(10);
        stats.seconds=elapsed()-begin;
        stats.thread=cpu()-sched;
        stats.bank=acquisition;
        stats.flush();
        cout<<stats.name<<" s="<<stats.seconds<<" slots="<<stats.slots
            <<" pairs="<<pairs<<" applicable="<<stats.ok<<" different trees="
            <<stats.first<<" unique starts="<<starts<<" different ends="<<stats.seen.size()
            <<" high="<<stats.high<<" best-T="<<points(stats.terminal)-threshold
            <<" p="<<exchange<<' '<<first<<' '<<changed<<' '<<won<<' '<<high<<'\n';
    }
};
int census(char **argv) {
    dest=argv[3];master=stoull(argv[4]);bankSize=stoi(argv[5]);init(argv[2]);
    double begin=elapsed();
    seedBank();
    double acquisition=elapsed()-begin;
    output("O",origin.r);output("T",parent);output("seed",recordSeed);
    table.open(dest+".csv");
    table<<"arm,n,ports,width,ratio,seed,M,O,T,seedbest,tries,slots,enough,m,ok,first,joined,"
            "accepted,changed,distinct,raw,tiny,high,large,safe,end,best,at1,at3,wall,cpu,bank\n"
         <<setprecision(15);
    ofstream prob(dest+".prob.csv");
    prob<<setprecision(15)<<"arm,pairs,starts,pSwap,pTree,pEnd,pWin,pHigh\n";
    for(bool veto:{false,true}) {
        Census c(veto?"X":"A");
        c.compute(veto,acquisition);
        prob<<c.stats.name<<','<<c.pairs<<','<<c.starts<<','<<c.exchange<<','<<c.first
            <<','<<c.changed<<','<<c.won<<','<<c.high<<'\n';
    }
    return 0;
}
} // namespace replay
int main(int argc,char **argv) {assert(argc==6);return replay::census(argv);}
