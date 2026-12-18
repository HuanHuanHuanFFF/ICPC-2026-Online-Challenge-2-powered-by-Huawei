from pathlib import Path
p=Path('src')
q=p.joinpath('orbit_splinter.inc').read_text()
s=p.joinpath('QuotientSolo-live.cpp').read_text()
i=s.index('namespace CycleQuotient {');s=s[:i]+q+s[i:]
a='''    if(CycleQuotient::run(q,a,arc[i].p,min(end,cpu()+.027))&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }'''
assert s.count(a)==1
s=s.replace(a,a+r'''
#ifndef SPLINTER_HOLD
    if(j<2&&cpu()+.0045<end&&OrbitSplinter::run(q,a,arc[i].p,min(end,cpu()+.016),false)&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }
#endif
''')
stat=r'''
fprintf(stderr,"SPLINTER parents %d orbits %d proposals %d checked %d saved %d wins %d maxword %d over %d cutoff %d cpu %.8f peak %.8f\n",OrbitSplinter::paidPairs,OrbitSplinter::orbits,OrbitSplinter::opens,OrbitSplinter::checked,OrbitSplinter::accepted,OrbitSplinter::won,OrbitSplinter::spans,OrbitSplinter::over,OrbitSplinter::cap,OrbitSplinter::spent,OrbitSplinter::peak);
'''
s=s.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
p.joinpath('OrbitSplinter-live.cpp').write_text(s)
r=s.split('int main(){',1)[0]+r'''
int main(){read();Plan a,b,q;
 for(int i=1;i<=n;++i)a.a[i]=Input::read();
 for(int i=1;i<=n;++i)b.a[i]=Input::read();
 a.assess();b.assess();bool ok=OrbitSplinter::run(q,a,b,cpu()+.32);
 if(!ok)q=(b.c<=B&&b.value()>a.value())?b:a;
'''+stat+r'''
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
}
'''
p.joinpath('OrbitSplinter-replay.cpp').write_text(r)
