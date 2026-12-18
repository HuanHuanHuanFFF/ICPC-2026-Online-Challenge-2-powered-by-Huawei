from pathlib import Path
p=Path('src')
a=(p/'CycleGauge-live.cpp').read_text()
i=a.index('namespace QuotientRack {')
a=a[:i]+(p/'gauge_envelope.inc').read_text()+a[i:]
s='''if(j<2&&was==CycleQuotient::full&&cpu()+.007<end&&CycleMincut::run(q,a,arc[i].p,min(end,cpu()+.026))&&q.value()>best+1.e-13)'''
assert a.count(s)==1
a=a.replace(s,s.replace('CycleMincut::run','GaugeEnvelope::solve'))
z=r'''
fprintf(stderr,"GAUGEENVELOPE exactProj %d closed %d advances %d over %d failed %d gap %.12Lf cpu %.8f\n",GaugeEnvelope::bounds,GaugeEnvelope::closed,GaugeEnvelope::changes,GaugeEnvelope::over,GaugeEnvelope::skipped,GaugeEnvelope::gap,GaugeEnvelope::paid);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+z)
(p/'GaugeEnvelope-live.cpp').write_text(a)
q=a.split('int main(){',1)[0]+r'''
int main(){
 read();Plan a,b,q;for(int i=1;i<=n;++i)a.a[i]=Input::read();for(int i=1;i<=n;++i)b.a[i]=Input::read();a.assess();b.assess();
 q=a.value()>b.value()?a:b;bool cert=false;
 GaugeEnvelope::solve(q,a,b,cpu()+.70,&cert);
'''+z+r'''
 fprintf(stderr,"GAUGEENVELOPE certificate %d\n",cert);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
}
'''
(p/'GaugeEnvelope-replay.cpp').write_text(q)
