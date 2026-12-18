from pathlib import Path
p=Path('src')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text()
lib=Path('paired_cuts/partition_gen/pincohort131.inc').read_text()
a='void chained(double end){';i=s.index(a);s=s[:i]+lib+'\nnamespace PinCorridor { int probes,shapes,changed,joined; double work,best; }\n'+s[i:]
a='double progress=(now-start)/(end-start);Flux::capture(progress);';assert s.count(a)==1
s=s.replace(a,r'''double progress=(now-start)/(end-start);static bool pinGate=false;
 if(!pinGate&&progress>.32&&n>=17&&end-now>.52){
    pinGate=true;++PinCorridor::probes;
    Plan q;const double st=cpu();
    bool got=PinCohort131::run(best,q,min(end-.32,st+.024));
    PinCorridor::work+=cpu()-st;PinCorridor::shapes+=got;
    if(got){
       auto backup=seed;const double z=cpu(),w=min(end-.21,z+.103);
       PinCorridor::changed=(q.value()<bestVal+1.e-13);
#ifdef PIN_CORRIDOR_CONTROL
       cur=best;
#else
       cur=q;retain();
#endif
       const double v=bestVal;
       reset();anneal(z,w,false);PinCorridor::joined=bestVal>v+1.e-13;PinCorridor::best=bestVal-v;
       seed=backup;cur=best;reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);''')
a='auto& res=feasible?best:cheap;'
s=s.replace(a,a+r'''
#ifdef TRACE_CORRIDOR
fprintf(stderr,"CORRIDOR probes %d shapes %d down %d climbed %d gain %.8f prep %.8f\n",PinCorridor::probes,PinCorridor::shapes,PinCorridor::changed,PinCorridor::joined,PinCorridor::best,PinCorridor::work);
#endif
''')
p.joinpath('PinCorridor-live.cpp').write_text(s)
