from pathlib import Path
import re

p=Path('src');core=p.joinpath('dimer_engine.inc').read_text()
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+core
p.joinpath('Dimer-replay.cpp').write_text(s+r'''
int main(){read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int off=Input::read(),width=Input::read(),mode=Input::read(),ms=Input::read();
 lists(Q+n*85000.);for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
 Plan q;if(!DimerEngine::solve(q,a,off,width,mode,cpu()+.001*ms))q=a;
 fprintf(stderr,"DIMER tries %d legal %d accepted %d records %d full %d best %.9f time %.8f\n",DimerEngine::checked,DimerEngine::legal,
    DimerEngine::adopted,DimerEngine::increases,DimerEngine::full,DimerEngine::peak,DimerEngine::elapsed);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);}
''')
p.joinpath('Dimer-scope.cpp').write_text(s+r'''
int main(){read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int off=Input::read(),w=Input::read();
 DimerEngine::Bowl f{};if(!DimerEngine::setup(f,a,off,w))return 2;DimerEngine::rebuild(f,1,f.t);
 for(int i=0;i<f.t-1;++i)for(int j=i+1;j<f.t;++j)for(int k=j;k<f.t;++k)for(int l=k+1;l<=f.t;++l){
   DimerEngine::Patch q{i,j,k,l};bool ok=DimerEngine::permits(f,q);printf("%d %d %d %d %d",i,j,k,l,ok);
   if(ok){DimerEngine::evaluate(f,q);auto z=f;DimerEngine::apply(z,q);printf(" %lld %d %d",z.C,z.G,z.R);}
   puts("");
 }
}
''')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text();i=s.index('void chained(double end){');s=s[:i]+core+s[i:]
a='double progress=(now-start)/(end-start);Flux::capture(progress);';assert s.count(a)==1
s=s.replace(a,r'''double progress=(now-start)/(end-start);
static bool gapMove=false;
if(!gapMove&&n>=43&&progress>.42&&end-now>.37){
 gapMove=true;Plan q;
 int width=2;
#ifdef DIMER_UNIT
 width=1;
#endif
 const double t0=cpu();
 if(DimerEngine::solve(q,best,0,width,3,min(end-.081,t0+.093))&&q.value()>bestVal+1.e-13){cur=q;retain();reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}
 if(cpu()+.025<t0+.177&&DimerEngine::solve(q,best,1,width,3,min(end-.081,t0+.177))&&q.value()>bestVal+1.e-13){cur=q;retain();reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}
 now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
}
Flux::capture(progress);''')
a='auto& res=feasible?best:cheap;';s=s.replace(a,a+r'''
#ifdef TRACE_DIMER
fprintf(stderr,"DIMER tries %d legal %d accepted %d records %d full %d best %.9f time %.8f\n",DimerEngine::checked,DimerEngine::legal,
    DimerEngine::adopted,DimerEngine::increases,DimerEngine::full,DimerEngine::peak,DimerEngine::elapsed);
#endif
''')
s=s.replace('#include <memory>\n','').replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n')
assert len(re.findall(r'\bspan\(',s))==3;s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('Dimer-live.cpp').write_text(s)
