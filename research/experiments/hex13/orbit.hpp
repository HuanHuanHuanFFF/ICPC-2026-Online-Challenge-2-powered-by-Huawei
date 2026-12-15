namespace hx {
struct Project {
    Word raw;
    History packed;
    Route most;
    double zero;
    vector<Route> snapshots;
    int accepts;
    void reset(){
        snapshots.clear();accepts=0;
    }
    void snapshot(double t){
        if(t<.42)return;
        if((accepts++%5)==0)snapshots.push_back(cur);
    }
    void init(){
        most=best;zero=pts(start);
    }
    double track(const string &tag,const Route&r){
        double score=r.cost<=budget?pts(r):0;
        s[tag+"Top"]=max(s[tag+"Top"],score-zero);
        if(score>pts(most)+eps)most=r;
        return score;
    }
    double test(const Route &a,const Route &b,int cap){
        double explicitBest=track("orbit",best);
        double initial=pts(a),old=0,flipped=0;
        int length=0,changes=0;
        for(int i=0;i<3;++i){
            auto label=to_string(i);
            build.reduce(a,b,raw,i);
            if(i==0){length=int(raw.size());s["swaps"]+=length;}
            else assert(int(raw.size())==length);
            Replay plain,rp;
            explicitBest=max(explicitBest,track("walk",plain.run(a,raw)));
            pack(raw,packed);
            explicitBest=max(explicitBest,track("walk",rp.run(a,packed.word)));
            assert(plain.r.a==b.a&&rp.r.a==b.a);
            s["marks"+label]+=packed.marks;
            graph.build(a,packed.word,0);
            Route u=graph.solve(a.quality);
            graph.build(a,packed.word,4);
            Route f=graph.solve(a.quality);
            assert(phi(f,a.quality)+eps>=phi(u,a.quality));
            double pu=track("base"+label,u),pf=track("flip"+label,f);
            s["phi"+label]+=phi(f,a.quality)>phi(u,a.quality)+eps;
            s["better"+label]+=pf>pu+eps;
            s["beat"+label]+=pf>max(pu,explicitBest)+eps;
            s["cut"+label]+=pu>explicitBest+eps;
            old=max(old,pu);
            if(pf>flipped)flipped=pf,changes=diff(a,f);
        }
        s["oldWin"]+=old>explicitBest+eps;
        s["flipWin"]+=flipped>max(explicitBest,old)+eps;
        if(flipped>max(explicitBest,old)+eps){
            s["flipExtra"]+=flipped-max(explicitBest,old);
            s["flipBig"]+=changes>=10;
        }
        double top=max({explicitBest,old,flipped});
        s["lineTop"]=max(s["lineTop"],top-zero);
        s["blockD"]+=diff(a,b);
        if(interval.setup(a,b,cap)){
            ++s["covered"];
            Route r=interval.solve(a,a.quality);
            s["vertices"]+=interval.nv;s["arcs"]+=interval.ne;
            double score=track("int",r);
            s["intRoot"]+=score>initial+eps;
            s["intSeen"]+=score>explicitBest+eps;
            if(score>top+eps){
                if(dumpCertificates)certificate(a,b,r,top,int(s["rounds"]));
                ++s["intWin"];
                s["intBig"]+=diff(a,r)>=10;
                s["intExtra"]+=score-top;
                s["intMax"]=max(s["intMax"],score-top);
            }
            top=max(top,score);
        }
        if(whole.setup(a,b,cap,true)){
            ++s["full"];
            Route r=whole.solve(a,a.quality);
            double score=track("whole",r);
            if(score>top+eps){
                ++s["fullWin"];
                s["fullExtra"]+=score-top;
            }
            s["fullV"]+=whole.nv;s["fullE"]+=whole.ne;
            top=max(top,score);
        }
        return top;
    }
    // Replay extra endpoints on the very same attack. The rolling
    // incumbent is local, so these comparisons never affect the walk.
    void checkSnaps(const Route &a,int cap,double previous){
        double visible=previous,plain=previous,compressed=previous,rolling=previous;
        Route bank=a;
        for(auto &b:snapshots){
            ++s["sample"];
            build.reduce(a,b,raw,0);
            Replay run;
            visible=max(visible,track("snapWalk",run.run(a,raw)));
            graph.build(a,raw,0);
            plain=max(plain,track("snapCut",graph.solve(a.quality)));
            if(interval.setup(a,b,cap)){
                ++s["sampleOK"];
                Route r=interval.solve(a,a.quality);
                compressed=max(compressed,track("snapAtom",r));
            }
            if(interval.setup(bank,b,cap)){
                Route r=interval.solve(bank,bank.quality);
                if(r.cost<=budget&&r.value()>bank.value()+eps)bank=r;
                rolling=max(rolling,track("snapRoll",r));
            }
        }
        s["snapVisible"]+=visible>previous+eps;
        s["snapLine"]+=plain>visible+eps;
        s["snapInt"]+=compressed>max(visible,plain)+eps;
        s["snapRoll"]+=rolling>max({visible,plain,compressed})+eps;
        s["snapIntExtra"]+=max(0.,compressed-max(visible,plain));
        s["snapRollExtra"]+=max(0.,rolling-max({visible,plain,compressed}));
    }
    void randomWords(const Route &a,const Route &b,double previous){
        auto saved=seed;
        seed^=0x615dc6faa54a086dULL;
        double explicitBest=previous,cutBest=previous;
        for(int t=0;t<8;++t){
            build.adjacent(a,b,raw);
            Replay replay;
            explicitBest=max(explicitBest,track("randomWalk",replay.run(a,raw)));
            assert(replay.r.a==b.a);
            graph.build(a,raw,0);
            cutBest=max(cutBest,track("randomCut",graph.solve(a.quality)));
            ++s["randomHistories"];
        }
        s["randomExplicit"]+=explicitBest>previous+eps;
        s["randomStrict"]+=cutBest>explicitBest+eps;
        s["randomExtra"]+=max(0.,cutBest-explicitBest);
        seed=saved;
    }
    void useSnaps(const Route &a,const Route &b,int cap,const string &mode){
        Route anchor=a;
        if(mode=="og")anchor=best;
        if(snapshots.empty()||snapshots.back().a!=b.a)snapshots.push_back(b);
        for(auto &r:snapshots){
            ++s["sample"];
            Route z;
            if(mode=="os"){
                build.reduce(a,r,raw,0);
                graph.build(a,raw,0);
                z=graph.solve(a.quality);
            }else{
                if(!interval.setup(anchor,r,cap))continue;
                ++s["sampleOK"];
                s["idealBound"]+=interval.boundV;
                z=interval.solve(anchor,anchor.quality);
                if(mode!="om"&&z.cost<=budget&&z.value()>anchor.value()+eps)anchor=z;
            }
            update(z);
        }
    }
    void timed(const Route &a,const Route &b,int cap,const string &mode){
        if(mode=="on")return;
        if(mode=="ow"){
            if(whole.setup(a,b,cap,true)){
                ++s["full"];update(whole.solve(a,a.quality));
            }
            return;
        }
        if(mode=="oi"||mode=="oh"){
            if(interval.setup(a,b,cap)){
                ++s["covered"];auto r=interval.solve(a,a.quality);
                s["vertices"]+=interval.nv;s["arcs"]+=interval.ne;
                update(r);
            }
            if(mode=="oi")return;
        }
        build.reduce(a,b,raw,mode=="oh"?0:mode.back()-'0');
        if(mode[1]=='f'){
            pack(raw,packed);graph.build(a,packed.word,4);
            s["marks"]+=packed.marks;
        }else graph.build(a,raw,0);
        s["moves"]+=raw.size();
        update(graph.solve(a.quality));
    }
} project;

// v14::defect::orbit, same RNG and kernel. Fixed-count audit never feeds
// projections back to the trajectory. Timed modes do feed real records.
void orbitRun(const string &mode,double work,int target,int cap){
    using namespace defect;
    dumpCertificates=mode=="oc";
    bool audit=mode=="oa"||mode=="ox"||mode=="oy"||dumpCertificates;
    bool snaps=mode=="ox"||mode=="om"||mode=="or"||mode=="og"||mode=="os";
    double until=elapsed()+work;
    priceEdges(best.quality);
    tree[0].edit={};
    int old[N],changed[N];
    defect::Arc backup[N];
    project.init();
    for(int pass=0;audit?pass<work:elapsed()<until;++pass){
        cur=best;refresh(1,n);
        project.reset();
        Route base=best;
        int pivot=choose(0,n),num=0;
        for(int i=0;i<=n;++i){
            int x=cur.a[i];
            old[x]=cur.a[i+1];
            backup[x]=tab[x][old[x]];
        }
        int duration=min(1152,target*15);
        auto findRoot=[&](double time){
            if(!num)return pivot;
            if(rnd(6)==0&&time<.48)return choose(0,n);
            int h=changed[rnd(num)];
            if(!rnd(3))return h;
            int d=2+rnd(time>.6?8:18);
            return choose(max(0,h-d),min(n,h+d));
        };
        double integral=.05;
        for(int i=0;i<duration;i+=6){
            if(!audit&&elapsed()>=until)break;
            double t=double(i)/duration;
            double zone=0.59;
            double error=(target-num)/double(target);
            integral=clamp(integral+.045*error,-.17,.42);
            double force=t<zone?clamp(integral+.18*error,-.19,.60):0.;
            for(int x=0;x<=n;++x)
                tab[x][old[x]]={float(backup[x].value-force),max(0.f,float(backup[x].credit+force))};
            double temp=t<zone?0.2:.21*exp(-2.2*(t-zone)/(1.-zone));
            for(int j=0;j<6;++j){
                int h=findRoot(t);
                int p=rnd(12),r=p==0?43:p<6?18:10;
                if(!width&&p<4)r=-1-rnd(5);
                if(!descend<true>(h,int(7+14*t),r,.70+.03*rnd(11),.035+.15*temp,temp,width))continue;
                if(snaps)project.snapshot(t);
                num=0;
                for(int q=0;q<=n;++q)
                    if(old[cur.a[q]]!=cur.a[q+1])changed[num++]=q;
            }
            if(!num&&t>zone)break;
        }
        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];
        ++s["rounds"];
        if(!num){
            ++s["idle"];
            if(audit)project.track("orbit",best);
            if(!snaps||project.snapshots.empty())continue;
        }
        double sub=elapsed();
        if(audit){
            auto top=project.test(base,cur,cap);
            if(mode=="oy")project.randomWords(base,cur,top);
            if(snaps)project.checkSnaps(base,cap,top);
        }
        else if(snaps)project.useSnaps(base,cur,cap,mode);
        else project.timed(base,cur,cap,mode);
        s["projection"]+=elapsed()-sub;
    }
    if(audit)update(project.most);
}
}
