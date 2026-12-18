from pathlib import Path
import re
p=Path('src');core=''.join(p.joinpath(x).read_text() for x in ('dimer_engine.inc','switchyard.inc','pair_island_dp.inc'))
base=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]
report=r'''fprintf(stderr,"ISLAND scopes %d complete %d states %d arcs %d dominate %d capped %d best %d gain %.7f time %.8f\n",
 PairIsland::scopes,PairIsland::finished,PairIsland::dpSlots,PairIsland::trans,
 PairIsland::dropped,PairIsland::caps,PairIsland::won,PairIsland::peak,PairIsland::paid);'''
p.joinpath('PairIsland-replay.cpp').write_text(base+core+r'''
int main(){read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int size=Input::read();vector<int> p;for(int j=0;j<size;++j)p.push_back(Input::read());int ms=Input::read();Plan z;
 bool improved=size?PairIsland::solve(z,a,p,cpu()+.001*ms,0):PairIsland::run(z,a,0,cpu()+.001*ms);
 if(!improved)z=a;'''+report+r'''
 for(int i=1;i<=n;++i)printf("%d%c",z.a[i]," \n"[i==n]);}
''')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text();i=s.index('void chained(double end){');s=s[:i]+core+s[i:]
a='double progress=(now-start)/(end-start);Flux::capture(progress);';assert s.count(a)==1
s=s.replace(a,r'''double progress=(now-start)/(end-start);static bool cut=false;
 if(!cut&&progress>.465&&n>=48&&end-now>.32){
   cut=true;Plan q;
   if(PairIsland::run(q,best,0,min(end-.095,now+.127))&&q.value()>bestVal+1.e-13){
      cur=q;retain();reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
   }
   now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);''')
a='auto& res=feasible?best:cheap;';s=s.replace(a,a+'\n#ifdef TRACE_ISLAND\n'+report+'\n#endif\n')
s=s.replace('#include <memory>\n','',1).replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n',1)
assert len(re.findall(r'\bspan\(',s))==3;s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('PairIsland-live.cpp').write_text(s)
