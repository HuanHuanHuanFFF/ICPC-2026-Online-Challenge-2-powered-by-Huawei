from pathlib import Path
import re
p=Path('src')
d=p.joinpath('dimer_engine.inc').read_text()
d=d[:d.index('bool coarseSeed')]+'}\n';code=d+p.joinpath('swivel_guard.inc').read_text()
a=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+code
s=r'''fprintf(stderr,"SWIVEL scope %d calls %d rel %d walk %d forced %d candidates %d new %d cap %d gain %.8f seconds %.8f\n",
 Swivel::scopes,Swivel::tries,Swivel::abstracts,Swivel::walks,Swivel::forced,
 Swivel::got,Swivel::records,Swivel::discard,Swivel::peak,Swivel::paid);'''
p.joinpath('SwivelGuard-replay.cpp').write_text(a+r'''
int main(){read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int off=Input::read(),mode=Input::read(),ms=Input::read();Plan q;bool hit=false;
 if(mode==1){Swivel::Field f{};if(!Swivel::setup(f,a,off))return 2;
   int a0=Input::read(),b=Input::read(),c=Input::read(),d=Input::read();hit=Swivel::solve(q,a,f,{a0,b,c,d},0,false,false);
 }else hit=Swivel::run(q,a,off,cpu()+.001*ms);
 if(!hit)q=a;printf("%d\n",hit);'''+s+r'''
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);}
''')
y=p.joinpath('GalleryQuay-SP-control.cpp').read_text();i=y.index('void chained(double end){');y=y[:i]+code+y[i:]
a='double progress=(now-start)/(end-start);Flux::capture(progress);';assert y.count(a)==1
y=y.replace(a,r'''double progress=(now-start)/(end-start);static bool turn=false;
 if(!turn&&progress>.44&&n>=38&&end-now>.36){
   turn=true;const double st=cpu();Plan q;
   for(int k=0;k<2&&cpu()<st+.136;++k){
      if(Swivel::run(q,best,k,min(end-.087,st+(k?.139:.073)))&&q.value()>bestVal+1.e-13){
         cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
      }
   }
   now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);''')
a='auto& res=feasible?best:cheap;';y=y.replace(a,a+'\n#ifdef TRACE_SWIVEL\n'+s+'\n#endif\n')
y=y.replace('#include <memory>\n','',1).replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n',1)
assert len(re.findall(r'\bspan\(',y))==3;y=re.sub(r'\bspan\(','drawSpan(',y)
p.joinpath('SwivelGuard-live.cpp').write_text(y)
