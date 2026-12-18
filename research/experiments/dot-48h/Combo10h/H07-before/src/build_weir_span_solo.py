from pathlib import Path
import re
p=Path('src');s=p.joinpath('GalleryQuay-SP-control.cpp').read_text()
a=p.joinpath('WeirSpan-live.cpp').read_text()
code=a[a.index('namespace DimerEngine {'):a.index('namespace PairIsland {')]+a[a.index('namespace SparseIsland {'):a.index('void chained(double end){')]
k=s.index('void chained(double end){');s='#include <unordered_map>\n'+s[:k]+code+s[k:]
a='double progress=(now-start)/(end-start);Flux::capture(progress);';assert s.count(a)==1
s=s.replace(a,r'''double progress=(now-start)/(end-start);static bool spanStep=false;
 if(!spanStep&&progress>.38&&n>=39&&end-now>.27){
   spanStep=true;Plan q,root=best;const double stop=min(end-.084,now+.164);
   auto sets=SpanWeir::choose(root,0,min(stop-.014,now+.053));SparseIsland::opened+=sets.size();
   int tries=0;
   for(const auto& [a,_,hint]:sets){
      if(cpu()+.005>=stop||tries>=10)break;++tries;
      if(SparseIsland::run(q,root,a,hint,a.size()<=10?0:6,22,min(stop,cpu()+.028))&&q.value()>bestVal+1.e-13){
         cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
      }
   }
   now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);''')
a='auto& res=feasible?best:cheap;'
s=s.replace(a,a+r'''
#ifdef TRACE_WEIRSPAN
fprintf(stderr,"WEIRSOLO domains %d finished %d states %d arcs %d paths %d cap %d peak %d offered %d wins %d gain %.8f cpu %.8f\n",
SparseIsland::runs,SparseIsland::complete,SparseIsland::visited,SparseIsland::flow,SparseIsland::added,SparseIsland::drop,SparseIsland::top,
SparseIsland::opened,SparseIsland::wins,SparseIsland::largest,SparseIsland::paid);
#endif
''')
s=s.replace('#include <memory>\n','',1).replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n',1)
assert len(re.findall(r'\bspan\(',s))==3;s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('WeirSpanSolo-live.cpp').write_text(s)
