from pathlib import Path
import re

p=Path('src');a=p.joinpath('slot_trellis.inc').read_text().replace('W=13,H=4','W=13,H=9')
i=a.index('bool addSource(');j=a.index('bool dominates(',i);a=a[:i]+a[j:]
i=a.index('bool run(Plan&out,const Plan&base,');j=a.index(' int alternatives=',i)
a=a[:i]+'''bool solve(Plan&out,const Plan&base,Fixture& f,int w,int cap,double end){
 const double arrival=cpu();if(w<2||w>W||end-arrival<.0036||n<3)return false;
 int side[N]={},slot[N]={},closing[N]={},lives[N]={};vector<int> opens[N],closes[N];
'''+a[j:]
a=a.replace('max({base.value(),b.value(),c.value()})','base.value()').replace('max({base.g,b.g,c.g})','base.g')
core='\n#define SLOT_CORRIDOR 1\n'+a+p.joinpath('budget_scc.inc').read_text()+p.joinpath('window_trellis.inc').read_text()
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+core
p.joinpath('WindowTrellis-replay.cpp').write_text(s+r'''
int main(){
 read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();int w=Input::read(),cap=Input::read(),ms=Input::read(),policy=int(Input::read())-4;
 Plan q;if(!WindowTrellis::run(q,a,w,cap,policy,cpu()+.001*ms))q=a;
 fprintf(stderr,"SCC SCCsmall %d packed %d skipped %d assigned %d extra %d kept %d all %d largest %d prep %.8f dp %.8f states %d dlabel %d\n",
 WindowTrellis::validSmall,WindowTrellis::packed,WindowTrellis::skipped,WindowTrellis::covered,WindowTrellis::spaceCount,
 WindowTrellis::certKept,WindowTrellis::certWindows,WindowTrellis::compMax,WindowTrellis::prepPaid,WindowTrellis::findPaid,SlotTrellis::contexts,SlotTrellis::extraDrop);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);}
''')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text();i=s.index('int main(){');s=s[:i]+core+s[i:]
a='initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'
assert s.count(a)==1
s=s.replace(a,r'''initSpan();double now=cpu(),mid=now+(LIMIT-now)*fr;
if(n>=50&&mid-now>.17){
    double h=0.;for(int x=1;x<=n;++x)h+=V[x].r-V[x].l;
    if(best.c>0.947*B||h/n<min(40.,n*.14)){
        Plan v;if(WindowTrellis::run(v,best,10,10,1,min(mid-.050,now+.114))&&v.value()>bestVal+1.e-13){cur=v;retain();reset();}
    }
}
anneal(cpu(),mid,false);chained(LIMIT);''')
a='auto& res=feasible?best:cheap;'
s=s.replace(a,a+r'''
#ifdef TRACE_WTSCC
fprintf(stderr,"SCC SCCsmall %d packed %d skipped %d assigned %d extra %d kept %d all %d largest %d prep %.8f dp %.8f states %d dlabel %d\n",
 WindowTrellis::validSmall,WindowTrellis::packed,WindowTrellis::skipped,WindowTrellis::covered,WindowTrellis::spaceCount,
 WindowTrellis::certKept,WindowTrellis::certWindows,WindowTrellis::compMax,WindowTrellis::prepPaid,WindowTrellis::findPaid,SlotTrellis::contexts,SlotTrellis::extraDrop);
#endif
''')
s=s.replace('#include <memory>\n','').replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n')
assert len(re.findall(r'\bspan\(',s))==3;s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('WindowTrellis-live.cpp').write_text(s)

s=p.joinpath('GalleryQuay-SP-control.cpp').read_text();i=s.index('void chained(double end){');s=s[:i]+core+s[i:]
a='double progress=(now-start)/(end-start);Flux::capture(progress);';assert s.count(a)==1
s=s.replace(a,r'''double progress=(now-start)/(end-start);
static bool used=false;
if(!used&&n>=35&&progress>.55&&end-now>.40){
 used=true;Plan v;
 const double deadline=min(end-.079,cpu()+.124);
 if(WindowTrellis::run(v,best,7,8,-3,deadline)&&v.value()>bestVal+1.e-13){cur=v;retain();reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}
 now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
}
Flux::capture(progress);''')
a='auto& res=feasible?best:cheap;';s=s.replace(a,a+r'''
#ifdef TRACE_WTSCC
fprintf(stderr,"BAND validEnds %d contexts %d improvement %d dlabel %d arena %d collect %d time %.7f\n",SlotTrellis::completed,SlotTrellis::contexts,WindowTrellis::improvement,SlotTrellis::extraDrop,SlotTrellis::arenaMax,SlotTrellis::arenaCollect,WindowTrellis::findPaid);
#endif
''')
s=s.replace('#include <memory>\n','').replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n')
assert len(re.findall(r'\bspan\(',s))==3;s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('BandTrellis-live.cpp').write_text(s)
