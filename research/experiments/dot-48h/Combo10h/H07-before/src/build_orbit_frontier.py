from pathlib import Path
p=Path('src')
a=(p/'OrbitSplinter-live.cpp').read_text();x=a.index('namespace QuotientRack {')
a=a[:x]+(p/'cycle_frontier.inc').read_text()+a[x:]
r='    if(CycleQuotient::run(q,a,arc[i].p,min(end,cpu()+.027))'
assert a.count(r)==1
a=a.replace(r,'    int completion=CycleQuotient::full;\n'+r)
b='''    if(j<2&&cpu()+.0045<end&&OrbitSplinter::run(q,a,arc[i].p,min(end,cpu()+.016),false)&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }
#endif'''
assert a.count(b)==1
a=a.replace(b,b+r'''
    if(j<2&&CycleQuotient::full==completion&&cpu()+.006<end&&CycleFrontier::run(q,a,arc[i].p,min(end,cpu()+.016))&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }
''')
stats=r'''
fprintf(stderr,"ORBITFRONTIER calls %d maxGroups %d maxWidth %d exact %d trimmed %d wins %d bound %.8f cpu %.8f\n",CycleFrontier::calls,CycleFrontier::groups,CycleFrontier::widths,CycleFrontier::complete,CycleFrontier::dropped,CycleFrontier::wins,CycleFrontier::gained,CycleFrontier::paid);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stats)
(p/'OrbitFrontier-live.cpp').write_text(a)
