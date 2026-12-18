from pathlib import Path
p=Path('src');core=p.joinpath('matchbook.inc').read_text()+p.joinpath('breakwater.inc').read_text()
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+core
s=s.replace('#include <vector>','#include <vector>\n#include <queue>\n#include <set>',1)
p.joinpath('Breakwater-scope.cpp').write_text(s+r'''
int main(){read();Plan root;for(int i=1;i<=n;++i)root.a[i]=Input::read();root.assess();int off=Input::read(),style=Input::read();
 Breakwater::F f;if(!Matchbook::matrix(f,root,off,style,cpu()+.36))return 2;
 const int m=f.m;printf("%d\n",m);for(int i=1;i<=m;++i){for(int j=1;j<=m;++j)printf("%lld ",f.w[i][j]);puts("");}
 long long bound=0;Breakwater::Assignment opt;Plan q;
 if(!Breakwater::explore(q,root,f,131072,0,cpu()+.60,&opt,&bound))return 3;
 printf("%lld %d %d %d %d\n",bound,Breakwater::cycles,Breakwater::hall,Breakwater::cutsS,Breakwater::layers);
 for(int i=1;i<=m;++i)printf("%d%c",opt[i]," \n"[i==m]);}
''')
s=p.joinpath('Matchbook-live.cpp').read_text();pos=s.index('namespace DimerEngine {');s=s[:pos]+p.joinpath('breakwater.inc').read_text()+s[pos:]
if '#include <queue>' not in s:
 assert '#include ' in s
 s='#include <queue>\n#include <set>\n'+s
q='bool g=Matchbook::run(q,best,off,0,stop);';assert s.count(q)==1
s=s.replace(q,'''bool g=Breakwater::run(q,best,off,0,stop);
   if(!g&&Matchbook::higher<0&&cpu()+.042<mid){Plan y;if(Matchbook::run(y,best,off,0,min(mid-.027,cpu()+.041)))g=true,q=y;}''')
q='#ifdef TRACE_BOOK';assert s.count(q)==1
s=s.replace(q,q+r'''
fprintf(stderr,"BREAK auctions %d cuts %d cycles %d Hall %d uncertain %d solved %d depth %d gain %.8f cpu %.8f\n",Breakwater::auctions,Breakwater::cutsS,Breakwater::cycles,Breakwater::hall,Breakwater::uncertain,Breakwater::solved,Breakwater::layers,Breakwater::peak,Breakwater::paid);
''')
p.joinpath('Breakwater-live.cpp').write_text(s)
