from pathlib import Path
import re

p=Path('src');core=p.joinpath('dimer_engine.inc').read_text()+p.joinpath('switchyard.inc').read_text()
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+core
p.joinpath('Switchyard-scope.cpp').write_text(s+r'''
int main(){read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();int style=Input::read();
 Switchyard::Yard y{};if(!Switchyard::setup(y,a,style)){puts("NO");return 0;}int m=y.f.t;
 for(int i=1;i<=m;++i)printf("%d ",y.start[i]);puts("");Switchyard::rebuild(y,1,m);
 for(int a=0;a<m-1;++a)for(int b=a+1;b<m;++b)for(int c=b;c<m;++c)for(int d=c+1;d<=m;++d){
    DimerEngine::Patch q{a,b,c,d};bool ok=DimerEngine::permits(y.f,q);printf("%d %d %d %d %d",a,b,c,d,ok);
    if(ok){int tmp[N];Switchyard::delta(y,q,tmp);printf(" %lld %d %d",y.f.C+q.cost,y.f.G+q.delta.g,y.f.R+q.delta.e);}puts("");
 }
}
''')
p.joinpath('Switchyard-replay.cpp').write_text(s+r'''
int main(){read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();int sty=Input::read(),ms=Input::read();
 lists(Q+n*85000.);for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);Plan q;
 if(!Switchyard::run(q,a,sty,cpu()+.001*ms))q=a;
 fprintf(stderr,"SWITCH group %d gaps %d tried %d ok %d legal %d kept %d record %d gain %.8f paid %.8f\n",Switchyard::slots,Switchyard::holes,
 Switchyard::seen,Switchyard::wetted,Switchyard::joined,Switchyard::selected,Switchyard::dozens,Switchyard::peak,Switchyard::paid);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);}
''')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text();i=s.index('void chained(double end){');s=s[:i]+core+s[i:]
a='double progress=(now-start)/(end-start);Flux::capture(progress);';assert s.count(a)==1
s=s.replace(a,r'''double progress=(now-start)/(end-start);
 static bool nowSwitch=false;
 if(!nowSwitch&&progress>.45&&n>=39&&end-now>.35){
    nowSwitch=true;const double t=cpu();
    for(int i=0;i<2&&cpu()+.022<t+.168;++i){Plan q;
       if(Switchyard::run(q,best,i,min(end-.070,t+.086*(i+1)))&&q.value()>bestVal+1.e-13){cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];}
    }
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);''')
a='auto& res=feasible?best:cheap;';s=s.replace(a,a+r'''
#ifdef TRACE_SWT
fprintf(stderr,"SWITCH group %d gaps %d tried %d ok %d legal %d kept %d record %d gain %.8f paid %.8f\n",Switchyard::slots,Switchyard::holes,
 Switchyard::seen,Switchyard::wetted,Switchyard::joined,Switchyard::selected,Switchyard::dozens,Switchyard::peak,Switchyard::paid);
#endif
''')
s=s.replace('#include <memory>\n','').replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n')
assert len(re.findall(r'\bspan\(',s))==3;s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('Switchyard-live.cpp').write_text(s)
