from pathlib import Path
import re
p=Path('src')
part=p.joinpath('pair_island_dp.inc').read_text()
part=part.split('vector<int> pickscope',1)[0]+'}\n'
part=part.replace('const vector<int>&places){','const vector<int>&places,int span){',1)
part=part.replace('if(t<1||t>=n||(i&&places[i-1]+2>t))','if(t<1||t+span-1>n||(i&&places[i-1]+span>t))')
part=part.replace('int x=a.a[t],y=a.a[t+1];','int x=a.a[t],y=a.a[t+span-1];')
part=part.replace('V[x].o+V[y].o,V[x].p+V[y].p,t,max(V[x].l,V[y].l-1),min(V[x].r,V[y].r-1)',
                  'V[x].o+(span>1?V[y].o:0),V[x].p+(span>1?V[y].p:0),t,max(V[x].l,V[y].l-span+1),min(V[x].r,V[y].r-span+1)')
part=part.replace('places[i-1]+2==t','places[i-1]+span==t').replace('rank[z]-2','rank[z]-span')
part=part.replace('prefP[t+1]','prefP[t+span-1]').replace('a.a[t+2]','a.a[t+span]')
part=part.replace('places,double end,int cap){','places,double end,int cap,int span=2){').replace('shape(d,a,places)','shape(d,a,places,span)')
part=part.replace('out.a[places[i]+1]=q.b;', 'if(span>1)out.a[places[i]+1]=q.b;')
d=p.joinpath('dimer_engine.inc').read_text()
util='namespace DimerEngine {\nusing Bits=bitset<N>;\n'+d[d.index('double value('):d.index('bool coarseSeed')]+ '}\n'
code=util+part+p.joinpath('cycle_weir_flex.inc').read_text()
status=r'''fprintf(stderr,"WEIR flows %d nonempty %d paths %d cycle %d newSet %d paidSet %d win %d completed %d arcs %d gain %.8f paid %.8f\n",CycleWeir::calls,CycleWeir::readiness,CycleWeir::expanded,CycleWeir::cycles,CycleWeir::newSets,CycleWeir::tried,CycleWeir::adopted,PairIsland::finished,PairIsland::trans,CycleWeir::peak,CycleWeir::paid);'''
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+code
p.joinpath('CycleWeirFlex-replay.cpp').write_text(s+r'''
int main(){read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int flavor=Input::read(),ms=Input::read(),size=Input::read();vector<int> p;
 for(int i=0;i<size;++i)p.push_back(Input::read());Plan out;
 bool ok=size?PairIsland::solve(out,a,p,cpu()+.001*ms,0,1):CycleWeir::run(out,a,flavor,cpu()+.001*ms);
 if(!ok)out=a;'''+status+r'''
 for(int i=1;i<=n;++i)printf("%d%c",out.a[i]," \n"[i==n]);}
''')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text();i=s.index('void chained(double end){');s=s[:i]+code+s[i:]
k='double progress=(now-start)/(end-start);Flux::capture(progress);';assert s.count(k)==1
s=s.replace(k,r'''double progress=(now-start)/(end-start);static bool weave=false;
 if(!weave&&progress>.38&&n>=39&&end-now>.27){
   weave=true;Plan q;
   if(CycleWeir::run(q,best,0,min(end-.084,now+.164))&&q.value()>bestVal+1.e-13){
     cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
   }
   now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);''')
k='auto& res=feasible?best:cheap;';s=s.replace(k,k+'\n#ifdef TRACE_CWEIR\n'+status+'\n#endif\n')
s=s.replace('#include <memory>\n','',1).replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n',1)
assert len(re.findall(r'\bspan\(',s))==3;s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('CycleWeirFlex-live.cpp').write_text(s)
