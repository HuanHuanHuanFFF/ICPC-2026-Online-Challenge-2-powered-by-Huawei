namespace hx {
// Diagnostic only. Given an independent atom-DP solution r, construct
// a shortest word whose *cut*, but no chronological prefix, realizes r.
// This is an existence certificate, not a second search algorithm.
bool dumpCertificates=false;
void certificate(const Route &a,const Route &b,const Route &r,double old,int round){
    auto emit=[](const string &label,const Route &q){
        cout<<label;
        for(int i=1;i<=n;++i)cout<<' '<<q.a[i];
        cout<<'\n';
    };
    auto word=[](const string &label,const Word &w){
        cout<<label;
        for(auto m:w){assert(!m.dir);cout<<' '<<m.i;}
        cout<<'\n';
    };
    cout<<"round "<<round<<' '<<setprecision(15)<<old<<'\n';
    emit("A",a);emit("B",b);emit("R",r);emit("walk",best);
    int pa[N],pb[N];
    for(int i=1;i<=n;++i)pa[a.a[i]]=pb[b.a[i]]=i;
    int length=0;
    for(int j=0;j<3;++j){
        Word w;build.reduce(a,b,w,j);
        length=(int)w.size();
        word("h"+to_string(j),w);
        History h;pack(w,h);
        Replay p;
        emit("chron"+to_string(j),p.run(a,w));
        emit("repeat"+to_string(j),p.run(a,h.word));
        graph.build(a,w,0);emit("base"+to_string(j),graph.solve(a.quality));
        graph.build(a,h.word,4);emit("flip"+to_string(j),graph.solve(a.quality));
    }
    // In r, choose a last inversion wrt A, and a first inversion wrt
    // B, on disjoint columns. Reverse their chronology to skip r.
    for(int i=1;i<n;++i)if(pa[r.a[i]]>pa[r.a[i+1]]){
        for(int j=1;j<n;++j)if(abs(i-j)>1&&pb[r.a[j]]>pb[r.a[j+1]]){
            Route left=r,right=r;
            swap(left.a[i],left.a[i+1]);swap(right.a[j],right.a[j+1]);
            Word w,t;
            build.reduce(a,left,w,0);build.reduce(right,b,t,0);
            w.push_back({j});w.push_back({i});
            w.insert(w.end(),t.begin(),t.end());
            assert(int(w.size())==length);
            Replay p;auto seen=p.run(a,w);
            assert(p.r.a==b.a);
            if(pts(seen)>old+eps)continue;
            graph.build(a,w,0);auto candidate=graph.solve(a.quality);
            if(candidate.cost>budget||pts(candidate)<=old+eps)continue;
            word("hnew",w);
            emit("chronnew",seen);emit("projected",candidate);
            return;
        }
    }
}
}
