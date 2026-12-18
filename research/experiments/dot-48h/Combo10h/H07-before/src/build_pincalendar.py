from pathlib import Path
import re

p=Path('src');core=p.joinpath('pin_calendar.inc').read_text()
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+core
p.joinpath('PinCalendar-scope.cpp').write_text(s+r'''
int main(){
 read();Plan root;for(int i=1;i<=n;++i)root.a[i]=Input::read();root.assess();
 int t=Input::read();vector<PinCalendar::Lock> f;
 for(int i=0;i<t;++i){int p=Input::read(),x=Input::read();f.push_back({p,x});}
 PinCalendar::Calendar d;
 if(!PinCalendar::windows(d,f)){puts("NO");return 0;}
 for(int m=0;m<4;++m){Plan q;bool ok=PinCalendar::materialize(q,d,root,m,cpu()+.5);printf("%d ",ok);
 if(ok)for(int i=1;i<=n;++i)printf("%d ",q.a[i]);puts("");}
}
''')
p.joinpath('PinCalendar-auto.cpp').write_text(s+r'''
int main(){
 read();Plan root;for(int i=1;i<=n;++i)root.a[i]=Input::read();root.assess();
 int k=Input::read(),mode=Input::read(),ms=Input::read();
 Plan out;if(!PinCalendar::run(out,root,k,mode,cpu()+.001*ms)&&PinCalendar::alternateV>-1.e70)out=PinCalendar::alternate;
 fprintf(stderr,"PIN CAL tried %d pins %d windows %d legal %d fee %d wins %d maxPins %d cpu %.8f\n",PinCalendar::cuts,PinCalendar::proposed,PinCalendar::windowsAlive,PinCalendar::schedules,
 PinCalendar::feeValid,PinCalendar::groupWin,PinCalendar::maxPins,PinCalendar::paid);
 if(out.a[1])for(int i=1;i<=n;++i)printf("%d%c",out.a[i]," \n"[i==n]);
}
''')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text();i=s.index('int main(){');s=s[:i]+core+s[i:]
a='initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'
assert s.count(a)==1
s=s.replace(a,r'''initSpan();double now=cpu(),mid=now+(LIMIT-now)*fr;
if(n>=30&&mid-now>.29){
 const double t0=now+.069;anneal(now,t0,false);cur=best;reset();
#ifndef PIN_NO
 Plan q;double end=min(mid-.143,cpu()+.104);
 int mode=3;
#ifdef PIN_ONE
 mode=1;
#endif
 if(PinCalendar::run(q,best,6,mode,end)){cur=q;retain();reset();}
 else if(PinCalendar::alternateV>-1.e70&&mid-cpu()>.14){cur=PinCalendar::alternate;retain();reset();
   double t=cpu();anneal(t,min(mid-.033,t+.109),false);cur=best;reset();}
#endif
 anneal(cpu(),mid,false);
}else anneal(now,mid,false);
chained(LIMIT);''')
a='auto& res=feasible?best:cheap;'
assert s.count(a)==1
s=s.replace(a,a+r'''
#ifdef TRACE_PINCAL
fprintf(stderr,"PIN CAL tried %d pins %d windows %d legal %d fee %d wins %d maxPins %d cpu %.8f\n",PinCalendar::cuts,PinCalendar::proposed,PinCalendar::windowsAlive,PinCalendar::schedules,PinCalendar::feeValid,PinCalendar::groupWin,PinCalendar::maxPins,PinCalendar::paid);
#endif
''')
s=s.replace('#include <memory>\n','').replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n')
assert len(re.findall(r'\bspan\(',s))==3
s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('PinCalendar-live.cpp').write_text(s)
