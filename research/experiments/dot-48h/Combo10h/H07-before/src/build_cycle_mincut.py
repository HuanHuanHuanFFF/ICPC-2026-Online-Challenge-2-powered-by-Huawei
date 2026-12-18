from pathlib import Path
p=Path('src')
a=(p/'CycleFrontier-live.cpp').read_text()
z=a.index('namespace QuotientRack {')
a=a[:z]+(p/'cycle_mincut.inc').read_text()+a[z:]
needle='''    if(j<2&&was==CycleQuotient::full&&cpu()+.006<end&&CycleFrontier::run(q,a,arc[i].p,min(end,cpu()+.018))&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }'''
assert a.count(needle)==1
a=a.replace(needle,needle+'''
    if(j<2&&was==CycleQuotient::full&&cpu()+.007<end&&CycleMincut::run(q,a,arc[i].p,min(end,cpu()+.026))&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }
''')
stat=r'''
fprintf(stderr,"CYCLECUT calls %d built %d balanced %d contradiction %d λprojections %d over %d scalarWins %d flow %d promoted %d maxVariables %d peak %.8f cpu %.8f\n",CycleMincut::calls,CycleMincut::built,CycleMincut::clean,CycleMincut::bad,CycleMincut::rounds,CycleMincut::over,CycleMincut::up,CycleMincut::flowSteps,CycleMincut::hook,CycleMincut::maxCells,CycleMincut::top,CycleMincut::paid);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
(p/'CycleCut-live.cpp').write_text(a)
b=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,b,q;
 for(int i=1;i<=n;++i)a.a[i]=Input::read();for(int i=1;i<=n;++i)b.a[i]=Input::read();
 int mode=Input::read();a.assess();b.assess();bool accept=false;
 if(mode==3)accept=CycleMincut::run(q,a,b,cpu()+.85);
 else{
    CycleFrontier::Graph g{};accept=CycleFrontier::form(g,a,b,cpu()+.2)&&CycleMincut::one(q,a,b,g,mode?mode:1,1,max(1,max(a.g,b.g)),cpu()+.3,mode==0);
 }
 if(!accept)q=a.value()>=b.value()?a:b;
'''+stat+r'''
 fprintf(stderr,"CYCLECUT exactScalar %d receipt %lld\n",accept,q.c);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
}
'''
(p/'CycleCut-replay.cpp').write_text(b)
