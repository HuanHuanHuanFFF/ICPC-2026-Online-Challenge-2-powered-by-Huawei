#include "kernel.hpp"
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#include <windows.h>
#endif

namespace replay {
double cpu() {
#ifdef _WIN32
    FILETIME a,b,k,u;
    if(!GetThreadTimes(GetCurrentThread(),&a,&b,&k,&u))abort();
    auto val=[](FILETIME x){return (U(x.dwHighDateTime)<<32)|U(x.dwLowDateTime);};
    return (val(k)+val(u))*1e-7;
#else
    return clock()/double(CLOCKS_PER_SEC);
#endif
}
string dest;
U master;
int bankSize, commonSeed;
double p0,threshold;
Origin origin;
Route parent,recordSeed;
Trace hist,other;
Field baseField,fresh;
ofstream table,events;
void output(string name,const Route &r) {
    check(r);
    ofstream out(dest+"."+name+".out");
    for(int i=1;i<=n;++i)out<<r.a[i]<<(i==n?'\n':' ');
    assert(out);
}
void reset(const Route &r) {
    best=cheapest=r;bestValue=r.value();
}
void init(const string &file) {
    readInput();softBudget=double(budget);prepare();
    assert(1<n && n+1<N && !flex);
    ifstream route(file);
    Route s;
    for(int i=1;i<=n;++i) {route>>s.a[i];assert(route);}
    s.measure();check(s);reset(s);
    globalSearch::priceArcs();
    chainPath::reverseOrder=true;
    chainPath::cover();
    double open=clamp((double(globalSearch::numArcs)/n/(n-1)-.40)/.54,0.,1.);
    width=defect::schedule().bridgeWidth;
    lens::style=open>.85&&chainPath::chains.size()>.55*n&&!width;
    tree[0].edit={};
    priceEdges(s.quality);
    origin.start(s);
    p0=points(s);
}
U hashPath(const Route &r) {
    U h=1;
    for(int i=1;i<=n;++i)h=h*0xb4d026cb8c9f86ebULL+r.a[i];
    return mix(h);
}
// Compared to T (strict inequality); O itself is never a new high.
struct Stats {
    string name;
    ll tries=0,slots=0,enough=0,m=0,ok=0,first=0,joined=0,accepted=0;
    ll changed=0,raw=0,stars=0,high=0,large=0,safe=0,all=0;
    double seconds=0,thread=0,bank=0;
    double peak1=p0,peak3=p0;
    Route top=origin.r,terminal=origin.r;
    unordered_set<U> seen;
    set<array<int,N>> wins;
    explicit Stats(string name):name(move(name)){}
    void archive(double t) {
        if(bestValue>top.value())top=best;
        if(t<=1.)peak1=points(top);
        if(t<=3.)peak3=points(top);
    }
    void observe(const Route &s,bool diff,bool join,int id=-1,int t=0,int k=0,
                 int candidates=0,int steps=0,double secs=0) {
        check(s);
        double z=points(s);
        if(!ok || s.value()>terminal.value())terminal=s;
        ++ok;first+=diff;joined+=join;
        accepted+=s.value()>=parent.value();
        bool changedEnd=s.a!=parent.a;
        U key=hashPath(s);
        changed+=changedEnd;
        if(changedEnd)seen.insert(key);
        bool different=changedEnd&&s.a!=origin.r.a;
        if(different&&z>threshold+1e-9) {
            raw+=z>threshold+.005;
            if(wins.insert(s.a).second) {
                ++stars;
                high+=z>threshold+.005;
                large+=z>threshold+.020;
                safe+=z>max(threshold,p0)+.005;
            }
        }
        ++all;
        if(id>=0)events<<name<<','<<id<<','<<t<<','<<k<<','<<candidates<<','<<steps<<','
                         <<diff<<','<<join<<','<<changedEnd<<','<<different<<','
                         <<z<<','<<key<<','<<secs<<'\n';
    }
    void flush() const {
        output(name,top);output(name+".end",terminal);
        table<<name<<','<<n<<','<<lens::style<<','<<width<<','<<double(origin.r.cost)/budget
             <<','<<commonSeed<<','<<bankSize<<','<<p0<<','<<threshold<<','<<points(recordSeed)
             <<','<<tries<<','<<slots<<','<<enough<<','<<m<<','<<ok<<','<<first<<','<<joined
             <<','<<accepted<<','<<changed<<','<<seen.size()<<','<<raw<<','<<stars<<','<<high
             <<','<<large<<','<<safe<<','<<points(terminal)<<','<<points(top)<<','<<peak1<<','<<peak3
             <<','<<seconds<<','<<thread<<','<<bank<<'\n';
        if(high) {
            ofstream h(dest+"."+name+".hits");
            h<<setprecision(15);
            ll written=0;
            for(auto &a:wins) {
                Route s;s.a=a;s.measure();check(s);
                if(points(s)<=threshold+.005)continue;
                h<<points(s);
                for(int i=1;i<=n;++i)h<<' '<<s.a[i];
                h<<'\n';++written;
            }
            assert(written==high&&h);
        }
    }
};

// A full bank from the same O plus one re-integration of its actual best
// terminal to create checkpoints. For timed A/B this really runs inside
// each arm. Neither the archive nor threshold feeds back into the bank.
void seedBank(Stats *st=nullptr,double start=0) {
    baseField.clear(0);
    Route high;
    int which=-1;
    for(int i=0;i<bankSize;++i) {
        baseField.base=slot(master,i);
        Route s=run(origin,baseField).end;
        check(s);
        if(which<0||s.value()>high.value()) high=s,which=i;
        if(st)st->archive(elapsed()-start);
    }
    baseField.base=slot(master,which);
    auto again=run(origin,baseField,0,nullptr,nullptr,nullptr,&hist);
    assert(again.end.a==high.a);
    if(st) {
        assert(which==commonSeed&&parent.a==high.a);
        st->archive(elapsed()-start);st->bank=elapsed()-start;
    } else {
        parent=high;commonSeed=which;threshold=points(high);recordSeed=best;
    }
}

vector<Change> useful(const Trace &tr) {
    vector<Change> res;
    for(int i=0;i<tr.end;++i)
        for(int j=0;j<tr.treeInfo[i].depth;++j) {
            auto [k,omit]=tr.treeInfo[i].used[j];
            res.push_back({i,k,true,omit});
        }
    return res;
}
void splice(Trace &tr,const Trace &src,Result &r,Change change) {
    change.commit(baseField);
    for(int i=change.t;i<r.until;++i) {
        tr.treeInfo[i]=src.treeInfo[i];
        tr.pre[i+1]=src.pre[i+1];
    }
    tr.end=r.last;
    assert(tr.pre[tr.end].r.a==r.end.a);
}
// A grid draw always advances the proposal RNG, including null steps.
Result shot(Stats &s,Change &e,Trace *out) {
    ++s.tries;
    e={uniform(H),uniform(K)};
    if(e.t>=hist.end || e.k>=hist.treeInfo[e.t].nodes)return {};
    ++s.slots;
    Result r=run(origin,baseField,e.t,&hist.pre[e.t],&hist,&e,out);
    assert(e.stage>0);
    if(e.stage>=2)++s.enough,s.m+=e.count;
    return r;
}
void replayCheck(const Trace &tr,int t) {
    auto rr=run(origin,baseField,t,&tr.pre[t],nullptr,nullptr,&other);
    assert(tr.end==rr.last);
    for(int i=t;i<=rr.last;++i) {
        assert(other.pre[i].same(tr.pre[i]));
        if(i<rr.last) {
            const Meta &a=other.treeInfo[i],&b=tr.treeInfo[i];
            assert(a.nodes==b.nodes && a.depth==b.depth);
            assert(equal(a.used,a.used+a.depth,b.used));
        }
    }
}
void smoke() {
    double begin=elapsed();
    for(int i=0;i<4;++i){fresh.base=slot(master,i);check(run(origin,fresh).end);}
    double named=(elapsed()-begin)/4;
    begin=elapsed();
    for(int i=0;i<4;++i)check(ordinary(origin.r));
    double native=(elapsed()-begin)/4;
    reset(origin.r);
    audit=true;
    seedBank();
    replayCheck(hist,0);
    replayCheck(hist,hist.end/2+1);
    replayCheck(hist,hist.end-1);
    auto choices=useful(hist);
    int bans=0;
    for(auto &e:choices) {
        auto r=run(origin,baseField,e.t,&hist.pre[e.t],&hist,&e);
        auto full=run(origin,baseField,e.t,&hist.pre[e.t],nullptr,&e);
        assert(e.stage==3&&full.end.a==r.end.a);
        if(++bans==2)break;
    }
    Stats stats("audit");
    int good=0;
    for(int j=0;j<3000 && good<4;++j) {
        Change e{};
        auto r=shot(stats,e,&other);
        if(e.stage!=3)continue;
        splice(hist,other,r,e);
        replayCheck(hist,e.t);
        ++good;
    }
    audit=false;
    cout<<fixed<<setprecision(6)<<n<<' '<<lens::style<<' '<<width<<" named="<<named
        <<" native="<<native<<" swaps="<<good<<'/'<<stats.tries<<" bans="<<bans<<'\n';
}

void paired(int attempts,int cap) {
    Stats a("a"),b("b"),x("x"),d("d"),y("y"),c("c"),nf("n");
    double start=elapsed(),sched=cpu();
    seedBank();
    double acquisition=elapsed()-start;
    for(Stats *s:{&a,&b,&x,&d,&y,&c,&nf})s->bank=acquisition;
    output("O",origin.r);output("T",parent);output("seed",recordSeed);
    events.open(dest+".events.csv");
    events<<"arm,id,t,k,m,trees,first,join,changed,new,score,hash,wall\n"<<setprecision(15);
    auto save=[&](Stats &s,const Result &r,bool diff,int j,Change e,double cost,int offset) {
        s.seconds+=cost;
        s.archive(10);
        s.observe(r.end,diff,r.joined,j,e.t,e.k,e.count,r.until-e.t-offset,cost);
    };
    auto redraw=[&](Stats &s,int j,Change e,const State &source,bool later,int domain) {
        reset(s.top);++s.tries;
        int i=e.t+later;
        double begin=elapsed();
        fresh.base=slot(slot(master,domain),j);
        auto r=run(origin,fresh,i,&source);
        double cost=elapsed()-begin;
        bool diff=later||!r.first.same(hist.pre[i+1]);
        save(s,r,diff,j,e,cost,later);
    };
    for(int j=0;j<attempts && a.tries<cap;++j) {
        reset(a.top);
        double begin=elapsed();
        Change e{};Result r;
        do {r=shot(a,e,nullptr);} while(e.stage!=3&&a.tries<cap);
        double cost=elapsed()-begin;
        if(e.stage!=3){a.seconds+=cost;break;}
        save(a,r,!r.first.same(hist.pre[e.t+1]),j,e,cost,0);
        redraw(b,j,e,hist.pre[e.t],false,700);
    }
    auto choices=useful(hist);
    shuffle(choices.begin(),choices.end(),proposal);
    for(int j=0;j<min(attempts,int(choices.size()));++j) {
        Change e=choices[j];
        reset(x.top);++x.tries;
        double begin=elapsed();
        auto r=run(origin,baseField,e.t,&hist.pre[e.t],&hist,&e);
        double cost=elapsed()-begin;
        assert(e.stage==3);
        bool diff=!r.first.same(hist.pre[e.t+1]);
        save(x,r,diff,j,e,cost,0);
        redraw(d,j,e,hist.pre[e.t],false,701);
        if(diff) {
            // Continue from *exactly the same* new state. Do not restart
            // an attack which already terminated under the protocol.
            int t=e.t+1;
            if(t==H || (t%6==0&&double(t-6)/H>.59&&r.first.r.a==origin.r.a)) {
                ++y.tries;reset(y.top);Result z=r;z.until=t;z.joined=false;
                save(y,z,true,j,e,0,1);
            } else redraw(y,j,e,r.first,true,702);
        }
    }
    seed=slot(master,703);
    for(int j=0;j<attempts;++j) {
        reset(c.top);++c.tries;
        double begin=elapsed();
        Route s=ordinary(origin.r);
        double cost=elapsed()-begin;
        c.seconds+=cost;c.archive(10);c.observe(s,false,false,j,0,0,0,0,cost);
    }
    for(int j=0;j<attempts;++j) {
        reset(nf.top);++nf.tries;
        double begin=elapsed();
        fresh.base=slot(slot(master,704),j);
        auto r=run(origin,fresh);
        double cost=elapsed()-begin;
        save(nf,r,false,j,{},cost,0);
    }
    double total=elapsed()-start,serial=cpu()-sched;
    for(Stats *s:{&a,&b,&x,&d,&y,&c,&nf}) {
        s->thread=s->seconds*serial/total; // Diagnostic estimate only.
        s->flush();
    }
    cout<<fixed<<setprecision(4)<<"pair "<<total<<"s T-O="<<threshold-p0<<" grid="<<a.tries
        <<" ok="<<a.ok<<" first="<<a.first<<" veto="<<x.ok<<" first="<<x.first
        <<" hits a b x d y c n "<<a.high<<' '<<b.high<<' '<<x.high<<' '<<d.high
        <<' '<<y.high<<' '<<c.high<<' '<<nf.high<<'\n';
}

void race(char kind,double seconds) {
    reset(origin.r);
    Stats s(string(1,kind));
    seed=slot(master,703);
    proposal.seed(slot(master,705));
    double start=elapsed(),sched=cpu();
    priceEdges(best.quality);
    origin.start(best);
    if(kind=='A'||kind=='B') {
        seedBank(&s,start);
        assert(s.bank<seconds);
    }
    while(elapsed()-start<seconds) {
        Result r;
        Change e{};
        bool diff=false;
        if(kind=='A') {
            r=shot(s,e,&other);
            if(e.stage!=3)continue;
            diff=!r.first.same(hist.pre[e.t+1]);
            if(r.end.value()>=parent.value())splice(hist,other,r,e);
        } else if(kind=='B') {
            int t=uniform(hist.end);
            fresh.base=slot(slot(master,706),s.tries++);
            r=run(origin,fresh,t,&hist.pre[t]);
            diff=!r.first.same(hist.pre[t+1]);
        } else {
            ++s.tries;
            assert(kind=='R'||kind=='C');
            r.end=ordinary(kind=='R'?best:origin.r);
        }
        // Conservatively discard one last incomplete-at-deadline result,
        // even if it found a legal record partway through the attack.
        double dur=elapsed()-start;
        if(dur>seconds)break;
        s.archive(dur);s.observe(r.end,diff,r.joined);
    }
    s.seconds=elapsed()-start;s.thread=cpu()-sched;
    s.flush();
    if(kind=='A') {
        replayCheck(hist,0); // covers all accepted overlays and splice joins
        assert(hist.pre[hist.end].r.value()>=parent.value());
    }
    cout<<fixed<<setprecision(4)<<kind<<" "<<s.seconds<<"s CPU="<<s.thread<<" bank="
        <<s.bank<<" done="<<s.ok<<" high="<<s.high<<" gain="<<points(s.top)-p0<<'\n';
}
int main(int argc,char **argv) {
    assert(argc>=6);
    string mode=argv[1];dest=argv[3];master=stoull(argv[4]);bankSize=stoi(argv[5]);
    proposal.seed(slot(master,705));
    init(argv[2]);
    if(mode=="smoke"){smoke();return 0;}
    table.open(dest+".csv");
    table<<"arm,n,ports,width,ratio,seed,M,O,T,seedbest,tries,slots,enough,m,ok,first,joined,"
            "accepted,changed,distinct,raw,tiny,high,large,safe,end,best,at1,at3,wall,cpu,bank\n"
         <<setprecision(15);
    if(mode=="pair") paired(stoi(argv[6]),stoi(argv[7]));
    else {
        assert(mode=="race");
        seedBank();
        output("O",origin.r);output("T",parent);output("seed",recordSeed);
        for(char k:string(argv[6]))race(k,stod(argv[7]));
    }
    assert(table);
    return 0;
}
} // namespace replay
#ifndef REPLAY_CENSUS
int main(int argc,char **argv) {return replay::main(argc,argv);}
#endif
