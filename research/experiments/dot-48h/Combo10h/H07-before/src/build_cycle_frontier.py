from pathlib import Path
p=Path('src')
a=(p/'QuotientSolo-live.cpp').read_text()
z=a.index('namespace QuotientRack {')
a=a[:z]+(p/'cycle_frontier.inc').read_text()+a[z:]
r='''    if(CycleQuotient::run(q,a,arc[i].p,min(end,cpu()+.027))&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }'''
assert a.count(r)==1
a=a.replace(r,r'''    int was=CycleQuotient::full;
    if(CycleQuotient::run(q,a,arc[i].p,min(end,cpu()+.011))&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }
    if(j<2&&was==CycleQuotient::full&&cpu()+.006<end&&CycleFrontier::run(q,a,arc[i].p,min(end,cpu()+.018))&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }''')
stat=r'''
fprintf(stderr,"CYCLEFRONTIER calls %d maxGroups %d maxWidth %d states %d added %d pruned %d exact %d wins %d rejectedWidth %d hardCuts %d maxPareto %d gain %.8f cpu %.8f\n",CycleFrontier::calls,CycleFrontier::groups,CycleFrontier::widths,CycleFrontier::states,CycleFrontier::added,CycleFrontier::dropped,CycleFrontier::complete,CycleFrontier::wins,CycleFrontier::abortWidth,CycleFrontier::hardCuts,CycleFrontier::peaks,CycleFrontier::gained,CycleFrontier::paid);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
(p/'CycleFrontier-live.cpp').write_text(a)
f=a.split('int main(){',1)[0]+r'''
int main(){
 read();Plan a,b,q;for(int i=1;i<=n;++i)a.a[i]=Input::read();for(int i=1;i<=n;++i)b.a[i]=Input::read();
 int cap=Input::read();a.assess();b.assess();
 if(!CycleFrontier::run(q,a,b,cpu()+1.25,cap))q=a.value()>b.value()?a:b;
'''+stat+r'''
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
}
'''
(p/'CycleFrontier-replay.cpp').write_text(f)
