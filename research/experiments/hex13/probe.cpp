#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef far
#undef near
#endif
#define main v14_entry
#include "../../solvers/CF2291A-Relay-Search-Astra-V14.cpp"
#undef main
#include "cut.hpp"
#include "active.hpp"
#include "interval.hpp"
#include "certificate.hpp"
namespace hx {
double cpu(){
#ifdef _WIN32
    FILETIME a,b,c,d;
    GetProcessTimes(GetCurrentProcess(),&a,&b,&c,&d);
    auto to=[](FILETIME t){return t.dwLowDateTime+(double)t.dwHighDateTime*4294967296.;};
    return (to(c)+to(d))*1.e-7;
#else
    return clock()/double(CLOCKS_PER_SEC);
#endif
}
using Stats=map<string,double>;
Stats s;
void update(const Route &r){
    if(r.cost<=budget&&r.value()>bestValue+eps){
        ++s["wins"];s["big"]+=diff(best,r)>=10;record(r);
    }
}
void compare(const Route &root,History &h,bool deep){
    ++s["rounds"];s["moves"]+=h.total;s["marks"]+=h.marks;
    Replay rep;Route seen=rep.run(root,h.word);
    assert(rep.r.a==h.end.a);
    if(seen.value()>root.value()+eps)++s["seen"];
    s["seenTop"]=max(s["seenTop"],pts(seen)-pts(root));
    double other=pts(seen),base=pts(root),basePhi=phi(root,root.quality),peak=pts(root);
    vector<int> old;
    for(int mode=0;mode<=4;++mode){
        string pre="d"+to_string(mode);
        graph.build(root,h.word,mode);
        for(int i=1;i<=n;++i)assert(graph.a[i]==h.end.a[i]);
        Route r=graph.solve(root.quality);
        s[pre+"links"]+=graph.links;
        double pred=phi(r,root.quality);
        bool valid=r.cost<=budget;
        double score=valid?max(pts(root),pts(r)):pts(root);
        s[pre+"top"]=max(s[pre+"top"],score-pts(root));
        s[pre+"wins"]+=score>pts(root)+eps;
        s[pre+"mixed"]+=score>pts(seen)+eps;
        s[pre+"pos"]+=pred>phi(root,root.quality)+eps;
        s[pre+"drop"]+=!valid;
        if(mode==0){base=score;basePhi=pred;old=graph.compatible(h.ask);}
        if(mode<4){other=max(score,other);peak=max(score,peak);}
        if(mode==4){
            assert(pred+eps>=basePhi);
            s["strictPhi"]+=pred>basePhi+eps;
            s["strictBase"]+=score>base+eps;
            s["strictSeen"]+=score>max(base,pts(seen))+eps;
            s["strictAll"]+=score>other+eps;
            if(score>other+eps){
                s["extra"]+=score-other;s["maxExtra"]=max(s["maxExtra"],score-other);
                s["major"]+=diff(root,r)>=10;
            }
            s["otherTop"]=max(s["otherTop"],other-pts(root));
            s["peakTop"]=max(s["peakTop"],peak-pts(root));
            auto now=graph.compatible(h.ask);
            for(int t=0;t<(int)old.size();++t){
                assert((old[t]&now[t])==old[t]);
                s["contact"]+=old[t]==3;s["reqBase"]+=old[t]==7;
                s["reqBoth"]+=now[t]==7;
                s["contactOpen"]+=old[t]==3&&now[t]==7;
            }
            if(deep){
                auto can=support(root,h),legal=graph.compatible(h.probe);
                for(int t=0;t<(int)can.size();++t){
                    ++s["probes"];s["missing"]+=!can[t];s["probeOpen"]+=legal[t]==7;
                    assert(can[t]||legal[t]!=7);
                }
            }
        }
        update(r);
    }
}
void testActive(const Route &root,double work,int count,int span,const string &mode){
    bool audit=mode[0]=='a';
    bool force=mode[1]!='q',fresh=mode[1]=='u';
    double end=elapsed()+work;
    defect::priceEdges(best.quality);
    History h;
    for(int k=0;audit?k<work:elapsed()<end;++k){
        if(audit){
            build.active(root,h,count,span,force,true,fresh);
            compare(root,h,true);
        }else{
            build.active(best,h,count,span,force,false,fresh);
            ++s["rounds"];s["moves"]+=h.total;s["marks"]+=h.marks;
            graph.build(best,h.word,mode.back()-'0');
            Route r=graph.solve(best.quality);
            s["links"]+=graph.links;
            update(r);
        }
    }
}
Route start;
int width;
void init(const string &path){
    readInput();prepare();
    ifstream f(path);for(int i=1;i<=n;++i)f>>start.a[i];
    start.measure();assert(f&&rescue13::valid(start)&&start.cost<=budget);
    record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    width=defect::schedule().bridgeWidth;
    defect::lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
}
}
#include "orbit.hpp"
namespace hx {
void one(string mode,int sid,double work,int count,int span){
    s.clear();
    cur=cheapest=best=start;bestValue=start.value();
    seed=0x9afee3aad11781acULL+sid*0x9e3779b97f4a7c15ULL;
    double t0=elapsed(),c0=cpu();
    if(mode=="v14")defect::orbit(elapsed()+work,width);
    else if(mode[0]=='o')orbitRun(mode,work,count,span);
    else testActive(start,work,count,span,mode);
    s["cpu"]=cpu()-c0;s["wall"]=elapsed()-t0;
    Route q=best;q.measure();
    assert(rescue13::valid(q)&&q.cost<=budget&&q.risk==best.risk&&q.quality==best.quality&&q.cost==best.cost);
    s["delta"]=pts(q)-pts(start);s["base"]=pts(start);s["dist"]=diff(q,start);
    cerr<<mode<<setprecision(12);
    for(auto &[k,v]:s)cerr<<' '<<k<<'='<<v;
    cerr<<'\n';
    for(int j=1;j<=n;++j)cout<<q.a[j]<<(j==n?'\n':' ');
}
}
int main(int argc,char **argv){
    if(argc<7)return 2;
    hx::init(argv[1]);
    for(int i=6;i<argc;++i)hx::one(argv[i],atoi(argv[2]),atof(argv[3]),atoi(argv[4]),atoi(argv[5]));
    return 0;
}
