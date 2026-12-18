from pathlib import Path
import re

p=Path('src');core=p.joinpath('matchbook.inc').read_text();dimer=p.joinpath('dimer_engine.inc').read_text()
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+core
p.joinpath('Matchbook-scope.cpp').write_text(s+r'''
int main(){read();Plan root;for(int i=1;i<=n;++i)root.a[i]=Input::read();root.assess();int off=Input::read(),style=Input::read();
 Matchbook::Rates f;if(!Matchbook::matrix(f,root,off,style,cpu()+.28))return 2;int a[N]={};if(!Matchbook::hungarian(f,a,cpu()+.30))return 3;
 printf("%d\n",f.m);for(int i=1;i<=f.m;++i){for(int j=1;j<=f.m;++j)printf("%lld ",f.w[i][j]);puts("");}
 for(int i=1;i<=f.m;++i)printf("%d ",a[i]);puts("");
 Matchbook::Field d{};Plan q;bool z=Matchbook::setup(d,f,root,a,cpu()+.2)&&Matchbook::schedule(q,d,f,root,1,cpu()+.23)&&Matchbook::verify(q);
 if(z)for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);else puts("0");}
''')
p.joinpath('Matchbook-replay.cpp').write_text(s+dimer+r'''
int main(){read();Plan root;for(int i=1;i<=n;++i)root.a[i]=Input::read();root.assess();
 int off=Input::read(),mode=Input::read(),ms=Input::read(),again=Input::read();Plan q;
 bool good=Matchbook::run(q,root,off,mode,cpu()+.001*ms);if(!good)q=root;
 if(again&&(good||Matchbook::higher>0)){
    Plan a=good?q:Matchbook::alternate,v;
    for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
    if(DimerEngine::solve(v,a,off,2,3,cpu()+.001*again)&&v.value()>q.value())q=v;
 }
 fprintf(stderr,"BOOK edges %d assign %d cycles %d cyUsed %d proposal %d geometry %d feasible %d wins %d localWin %d cpu %.8f\n",
 Matchbook::priced,Matchbook::auctions,Matchbook::cycles,Matchbook::cycleGroups,Matchbook::proposed,Matchbook::structures,Matchbook::paidValid,Matchbook::direct,DimerEngine::full,Matchbook::spent);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);}
''')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text();i=s.index('int main(){');s=s[:i]+core+dimer+s[i:]
a='initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);';assert s.count(a)==1
s=s.replace(a,r'''initSpan();double now=cpu(),mid=now+(LIMIT-now)*fr;
if(n>=48&&mid-now>.238){
   Plan q,v;int off=0;
   const double stop=min(mid-.092,now+.132);
   bool g=Matchbook::run(q,best,off,0,stop);
   if(g){cur=q;retain();reset();}
   else if(Matchbook::higher>0){q=Matchbook::alternate;}
   if((g||Matchbook::higher>0)&&mid-cpu()>.069){
      if(DimerEngine::solve(v,q,off,2,3,min(mid-.027,cpu()+.074))&&v.value()>bestVal+1.e-13){cur=v;retain();reset();}
   }
   cur=best;reset();
}
anneal(cpu(),mid,false);chained(LIMIT);''')
a='auto& res=feasible?best:cheap;'
s=s.replace(a,a+r'''
#ifdef TRACE_BOOK
fprintf(stderr,"BOOK edges %d assign %d cycles %d cyUsed %d proposal %d geometry %d feasible %d wins %d localWin %d cpu %.8f\n",
 Matchbook::priced,Matchbook::auctions,Matchbook::cycles,Matchbook::cycleGroups,Matchbook::proposed,Matchbook::structures,Matchbook::paidValid,Matchbook::direct,DimerEngine::full,Matchbook::spent);
#endif
''')
s=s.replace('#include <memory>\n','',1).replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n',1)
assert len(re.findall(r'\bspan\(',s))==3;s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('Matchbook-live.cpp').write_text(s)
