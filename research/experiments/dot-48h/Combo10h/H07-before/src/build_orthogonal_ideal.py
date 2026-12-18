from pathlib import Path
p=Path('src')
a=(p/'CycleWeirFlex-live.cpp').read_text()
z=a.index('int main(){')
q=(p/'cycle_quotient.inc').read_text()
x=q.index('bool build(');y=q.index('bool run(',x)
a=a[:z]+(p/'teeter_root.inc').read_text()+q[:x]+(p/'quotient_fast.inc').read_text()+q[y:]+(p/'orthogonal_ideal.inc').read_text()+a[z:]
old='initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'
assert a.count(old)==1
a=a.replace(old,r'''initSpan();double now=cpu();if(n>=42)OrthogonalIdeal::run(min(LIMIT-.72,now+min(.69,(LIMIT-now)*.16)));
else anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);''')
stat=r'''
fprintf(stderr,"ORTHOGONAL scans %d tries %d viable %d fresh %d fail %d branches %d lower %d retainedUnseen %d maxMembership %d combined %d warm %.8f gain %.8f cpu %.8f\n",OrthogonalIdeal::scans,OrthogonalIdeal::tested,OrthogonalIdeal::corridors,OrthogonalIdeal::strict,OrthogonalIdeal::gateFails,OrthogonalIdeal::branches,OrthogonalIdeal::lower,OrthogonalIdeal::unseenAfter,OrthogonalIdeal::bestShift,OrthogonalIdeal::combined,OrthogonalIdeal::peakWarm,OrthogonalIdeal::peak,OrthogonalIdeal::paid);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
(p/'OrthogonalIdeal-live.cpp').write_text(a)
r=a.split('int main(){',1)[0]+r'''
int main(){
 read();Plan a,b,c,q;for(int i=1;i<=n;++i)a.a[i]=Input::read();for(int i=1;i<=n;++i)b.a[i]=Input::read();for(int i=1;i<=n;++i)c.a[i]=Input::read();
 int policy=Input::read();a.assess();b.assess();c.assess();OrthogonalIdeal::Seed r;
 if(OrthogonalIdeal::draw(r,a,b,c,cpu()+.2,policy))q=r.p;else q=a;
'''+stat+r'''
 fprintf(stderr,"ORTHOSeed %d %d %d\n",r.slot,r.task,r.shift);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
}
'''
(p/'OrthogonalIdeal-replay.cpp').write_text(r)
