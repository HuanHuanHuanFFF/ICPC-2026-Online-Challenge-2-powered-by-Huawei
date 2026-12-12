// Compiled after the V6 kernel by lab.py. No time checkpoints affect decisions.
namespace trial {
using pivot::sample;
double points(const Route &s) {
    return 100.0 * s.quality / (qsum + 100000.0 * (n-1)) * exp(-s.cost/double(budget)-2e-6*s.risk);
}
uint64_t hashRoute(const Route &s) {
    uint64_t h = 1;
    for (int i=1; i<=n; ++i) h = h*0x9e3779b97f4a7c15ULL + s.a[i];
    return h;
}
void check(Route s) {
    auto old = s;
    s.measure();
    if (old.cost != s.cost || old.quality != s.quality || old.risk != s.risk || s.cost > budget) abort();
    bool used[N]{};
    for (int i=1; i<=n; ++i) {
        int x=s.a[i];
        if (used[x] || lo[x]>i || hi[x]<i) abort();
        for (int y:pred[x]) if (!used[y]) abort();
        used[x]=true;
    }
}
void init() {
    timeLimit = INF;
    readInput();
    prepare();
    for (int m=0; m<5; ++m) for (bool rev:{false,true}) construct(rev,m);
    if (best.cost>budget && n<=20) minimumCost();
    if (best.cost>budget) bandDP(cheapest,5,true);
    for (int pass=0; best.cost>budget && pass<16; ++pass) {
        cur=cheapest;
        refresh(1,n);
        for (int it=0; it<4096 && best.cost>budget; ++it) {
            double t=(pass%2 ? 9 : 2)*costScale*exp(-3.7*it/4096.);
            for (int j=0; j<256 && best.cost>budget; ++j) propose(t,0,true);
        }
        if (best.cost>budget) bandDP(cheapest,6,true);
    }
    if (best.cost>budget) abort();
    globalSearch::priceArcs();
    chainPath::solve(false,76,INF);
    chainPath::solve(true,76,INF);
    check(best);
}
struct Entry {
    int at=0, len=0, first=-1;
    ll excess=0;
    double lambda=0, offset=0;
};
void reportHead() {
    cout << "mode,n,budget,initHash,cheapHash,initP,initCost,cheapCost,bind,rounds,"
         << "p1,p2,sa,saCost,saQ,saR,P,cost,Q,R,sa_ms,post_ms,hard,hardStill,hardStuck,over,repairs,"
         << "moves,softMoves,meanLambda,maxLambda,meanOffset,lastOffset,peakExcess,hardEntries";
    for (int k=0; k<3; ++k)
        for (string s:{"at","len","first","excess","lambda","offset"}) cout << ',' << s << k;
    cout << ",meanPenalty,peakPenalty,forest_ms,afterForest,trigger,route\n" << setprecision(14);
}
map<string,vector<double>> temperatures;
void experiment(string mode, int rounds, int nc, int nr, uint64_t startSeed) {
    const Route init=best, cheap=cheapest;
    const bool tight=(best.cost>0.984*budget || cheapest.cost>0.96*budget);
    const char kind=mode[0]=='P' ? (tight ? 'E' : 'A') :
                    string("FTR").find(mode[0])!=string::npos ? 'E' : mode[0];
    const bool useForest=mode[0]=='F';
    const bool feedback=mode.find('0')==string::npos;
    auto &schedule=temperatures[mode];
    schedule.reserve(rounds);
    const auto *replay=mode.size()>=3 && mode[1]=='@' ? &temperatures.at(mode.substr(2)) : nullptr;
    const double open=clamp((double(globalSearch::numArcs)/n/(n-1)-0.40)/0.54,0.,1.);
    const double end=0.69-open*0.11;
    const int quota[]={0,int(rounds*(0.34-open*0.06)/end),int(rounds*(0.56-open*0.09)/end),rounds};
    const int freq=3+min(11,globalSearch::numArcs/(n*30));
    const double initial=clamp(0.08*budget/max(1LL,budget-cheapest.cost),1.,128.);
    multiplierCost=(kind=='D' || kind=='E') ? initial : 1.;
    double offset=0, sumOffset=0, sumLambda=0, maxLambda=1, ps[3]{};
    double pressure=8, sumPenalty=0, peakPenalty=0, accumulatedLog=0;
    int estimated=0;
    int consecutive=0, activation=-1;
    int samples=0, nHard=0, nStill=0, nStuck=0, nOver=0, repairs=0, moves=0, softMoves=0;
    Entry hard[3]{};
    int nh=0;
    bool wasHard=false;
    ll peak=0;
    moved=0;
    seed=startSeed;
    double start=elapsed();
    cur=best;
    pool.clear();
    double nextSave=.24;
    if(useForest) {pool.push_back(cheapest);pool.push_back(best);}
    for(int phase=0; phase<3; ++phase) {
      refresh(1,n);
      for(int tick=quota[phase]; tick<quota[phase+1]; ++tick) {
        const double t0=double(tick)/rounds;
        double progress=double(tick-quota[phase])/(quota[phase+1]-quota[phase]);
        double penalty = (progress > 0.86 || phase == 2) ? -1 : 8 + 12 * phase;
        if (samples>=12288) {
            double target=0.055*exp(-4.4*t0);
            double measured=(moved+1.0)/samples;
            double step=clamp(0.14*log(target/measured),-0.11,0.11);
            offset=feedback ? clamp(offset*0.965+step,-0.60,0.69) : 0;
            samples=moved=0;
        }
        if (replay) offset=replay->at(tick);
        schedule.push_back(offset);
        if (useForest && t0>=nextSave && pool.size()<10) {
            pool.push_back(cur);nextSave+=.085;
        }
        if (kind=='H') penalty=-1;
        if (kind=='C') penalty=t0>=.84 ? -1 : (phase==0 ? 8 : 20);
        if (kind=='D' || kind=='E') {
            if (t0<.84) {
                if (kind=='E' && (tick&3)==0) {
                    if (mode[0]=='T' && t0>=.25 && estimated)
                        multiplierCost=exp(accumulatedLog/estimated);
                    else {
                        double distance=(cur.cost-budget)/double(max(1LL,budget-cheapest.cost));
                        multiplierCost=clamp(multiplierCost*exp(clamp(0.42*distance,-0.12,0.12)),1.,512.);
                        if (mode[0]=='T' && t0>=.15) {
                            accumulatedLog+=log(multiplierCost);
                            ++estimated;
                        }
                    }
                }
                penalty=.35*multiplierCost;
            } else {
                penalty=-1;
                multiplierCost=1;
            }
        }
        // Hinge-only controller, no modification to any inner loop of V5.
        if (kind=='J' || kind=='K' || kind=='L' || kind=='M') {
            if (kind=='K' || kind=='M') penalty=t0>=.84 ? -1 : (phase==0 ? 8 : 20);
            if (penalty>0) {
                if ((tick&3)==0) {
                    if (kind=='J' || kind=='K')
                        pressure=clamp(pressure*(cur.cost>budget ? 1.12 : .97),8.,1024.);
                    else
                        pressure=clamp(pressure*(cur.cost>budget ? 1.06 : .94),1.,1024.);
                }
                penalty=kind=='J' || kind=='K' ? max(pressure,penalty) : pressure;
            }
        }
        // V6 multiplier limited to soft epochs on the original V5 schedule.
        if (kind=='V') {
            if (penalty>0) {
                if (!tick) pressure=initial;
                if ((tick&3)==0) {
                    double distance=(cur.cost-budget)/double(max(1LL,budget-cheapest.cost));
                    pressure=clamp(pressure*exp(clamp(0.42*distance,-0.12,0.12)),1.,512.);
                }
                multiplierCost=pressure;
                penalty=.35*pressure;
            } else multiplierCost=1.;
        }
        // Trigger on repeated overdraft rather than slack in cheapest (often an upper bound near B).
        if (kind=='X' || kind=='Y' || kind=='Z') {
            consecutive=cur.cost>budget ? consecutive+1 : 0;
            if (activation<0 && consecutive>=12 && t0<.80 && penalty>0) {
                activation=tick;
                pressure=8;
            }
            if (activation>=0) {
                if (t0<.84) {
                    if ((tick&3)==0) {
                        if (kind=='X') {
                            double distance=(cur.cost-budget)/double(max(1LL,budget-cheapest.cost));
                            pressure=clamp(pressure*exp(clamp(0.42*distance,-0.12,0.12)),1.,512.);
                        } else pressure=clamp(pressure*(cur.cost>budget ? 1.12 : .90),1.,512.);
                    }
                    if (kind!='Z') {
                        multiplierCost=pressure;
                        penalty=.35*pressure;
                    } else penalty=pressure;
                } else {multiplierCost=1.; penalty=-1;}
            }
        }
        bool h=penalty<0;
        if (h && !wasHard) {
            if (nh>=3) abort();
            hard[nh++]={tick,0,-1,cur.cost-budget,multiplierCost,offset};
            if (kind!='A' && mode[0]!='R' && cur.cost>budget) {
                cur=best; refresh(1,n); ++repairs;
            }
        }
        wasHard=h;
        sumPenalty+=max(penalty,0.);
        peakPenalty=max(peakPenalty,penalty);
        samples+=256;
        sumOffset+=offset;
        maxLambda=max(maxLambda,multiplierCost);
        sumLambda+=multiplierCost;
        double temp=edgeScale*0.52*exp(offset-1.65*t0-3.8*max(0.,t0-0.89));
        int prev=moved;
        // KERNEL
        int hit=moved-prev;
        moves+=hit;
        if (h) {
            auto &e=hard[nh-1];
            if (hit && e.first<0) e.first=e.len;
            ++e.len;
            ++nHard;
            nStill+=!hit;
            nStuck+=cur.cost>budget;
        } else softMoves+=hit;
        nOver+=cur.cost>budget;
        peak=max(peak,cur.cost-budget);
      }
      if (phase<2) {
          Route trajectory=cur;
          bandDP(best,5,false);
          cur=trajectory;
      }
      ps[phase]=points(best);
    }
    multiplierCost=1;
    double stop=elapsed();
    Route sa=best;
    if (useForest) {
        pool.push_back(best);
        forest::combine(best,pool,100,INF);
        for(int i=int(pool.size())-2; i>=0; i-=2) forest::combine(pool[i],pool,64,INF);
    }
    double afterForest=elapsed(), forestScore=points(best);
    // Common post-SA RNG stream independent of the number of infeasible candidates.
    seed=startSeed^0x6ee1de38e8a32fecULL;
    circuits::search(nc);
    seed=startSeed^0x670172e168bb195aULL;
    relink::search(nr);
    double post=elapsed();
    check(sa);check(best);
    cout << mode << ',' << n << ',' << budget << ',' << hashRoute(init) << ',' << hashRoute(cheap)
         << ',' << points(init) << ',' << init.cost << ',' << cheap.cost << ',' << tight << ',' << rounds
         << ',' << ps[0] << ',' << ps[1] << ',' << ps[2] << ',' << sa.cost << ',' << sa.quality << ',' << sa.risk
         << ',' << points(best) << ',' << best.cost << ',' << best.quality << ',' << best.risk
         << ',' << (stop-start)*1000 << ',' << (post-afterForest)*1000
         << ',' << nHard << ',' << nStill << ',' << nStuck << ',' << nOver << ',' << repairs
         << ',' << moves << ',' << softMoves << ',' << sumLambda/rounds << ',' << maxLambda
         << ',' << sumOffset/rounds << ',' << offset << ',' << peak << ',' << nh;
    for (auto &e:hard) cout << ',' << e.at << ',' << e.len << ',' << e.first << ',' << e.excess
                            << ',' << e.lambda << ',' << e.offset;
    cout << ',' << sumPenalty/max(1,rounds-nHard) << ',' << peakPenalty << ',' << (afterForest-stop)*1000
         << ',' << forestScore << ',' << activation << ',';
    for (int i=1;i<=n;++i) cout << best.a[i] << (i==n?'\n':' ');
    best=init;cheapest=cheap;bestValue=best.value();
}
}
int main(int argc,char **argv) {
    trial::init();
    trial::reportHead();
    uint64_t s=seed^(0x9e3779b97f4a7c15ULL*atoi(argv[2]));
    for (int i=5;i<argc;++i) trial::experiment(argv[i],atoi(argv[1]),atoi(argv[3]),atoi(argv[4]),s);
}
