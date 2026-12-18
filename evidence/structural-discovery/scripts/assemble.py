import sys
from pathlib import Path
r=Path(__file__).resolve().parents[1];out=r/'src'
src=(out/'BaseOwned.cpp').read_text()
def rpl(old,new):
 global src
 assert src.count(old)==1,(old,src.count(old));src=src.replace(old,new)
diag='''#if !defined(PF_RELEASE)
if(const char* e=getenv("CF_SEED"))seed=strtoull(e,nullptr,10);
if(const char* e=getenv("CF_LIMIT"))LIMIT=max(.01,min(4.70,atof(e)));
#endif
'''
kind=sys.argv[1] if len(sys.argv)>1 else 'tree'
if kind=='base':
 rpl('int main(){read();','int main(){\n'+diag+'read();')
 (out/'BaseBench.cpp').write_text(src);sys.exit()
h=(out/'PortTree.hpp').read_text().replace('#pragma once','')+'\n'+(out/'PortWitness.hpp').read_text().replace('#pragma once','').replace('#include "PortTree.hpp"','')+'\n'+(out/'ForestBridge.inc').read_text()
rpl('void chained(double end){',h+'\nvoid chained(double end){')
rpl('double progress=(now-start)/(end-start);static bool weave=false;', '''double progress=(now-start)/(end-start);
 if(ForestBridge::action&&ForestBridge::station<6&&n>=7){
  static const double marks[]={.13,.26,.415,.535,.68,.795};
  const int h=ForestBridge::station;
  if(progress>=marks[h]&&end-now>.10){
    using namespace ForestBridge;++station;
    const Plan from=(h&1)?cur:best;Plan next;double was=bestVal;
    bool got=run(next,from,min(end-.06,now+.0155+.003*(h%3)),h*29);
    if(action==2&&got){cur=next;retain();reset();
      for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
      ++st.adopts;st.lowAdopts+=next.value()<from.value()-1e-13;
      grace=cpu()+min(.19,max(.008,(end-start)*.045));
    }now=cpu();if(printLog)fprintf(stderr,"PFACT %d %.8f %.12f %.12f %.12f %d\\n",h,now,from.value(),got?next.value():from.value(),was,int(got));
    if(now>=end)return;progress=(now-start)/(end-start);
  }
 }
 static bool weave=false;''')
rpl('book.undo();if(Learn::count)','''book.undo();
 if(ForestBridge::action&&ForestBridge::historyMode&&changed&&kbest<record-1e-13&&((chains&7)==0))ForestBridge::observe(keep);
 if(Learn::count)''')
rpl('if((ctrl&8)&&cur.value()<bestVal-24.*T/price)', 'if((ctrl&8)&&now>=ForestBridge::grace&&cur.value()<bestVal-24.*T/price)')
settings='''#if !defined(PF_RELEASE)
using namespace ForestBridge;
if(const char* e=getenv("PF_MODE"))action=atoi(e);
if(const char* e=getenv("PF_ADAPT"))adaptive=atoi(e)!=0;
if(const char* e=getenv("PF_LAYERS"))layers=atoi(e);
if(const char* e=getenv("PF_HIST"))historyMode=atoi(e)!=0;
if(const char* e=getenv("PF_PRINT"))printLog=atoi(e)!=0;
if(const char* e=getenv("PF_TRIALS"))trialLimit=atoi(e);
if(const char* e=getenv("PF_GEN_SEED"))rs=strtoull(e,nullptr,10);
#endif
'''
stats='''#if !defined(PF_RELEASE)
if(ForestBridge::printLog){auto&s=ForestBridge::st;
fprintf(stderr,"PFSTAT calls=%lld epochs=%lld pools=%lld nodes=%lld noTree=%lld mst=%lld ringSum=%lld legal=%lld unique=%lld lower=%lld winCert=%lld dagCert=%lld fee=%lld deadClause=%lld expands=%lld expandOut=%lld missing=%lld direct=%lld adopts=%lld lowAdopts=%lld seedsRaw=%lld seedsHist=%lld paid=%.7f\\n",s.calls,s.epochs,s.pools,s.nodes,s.noTree,s.mst,s.ringSum,s.legal,s.unique,s.lower,s.witnessW,s.witnessD,s.fee,s.noBit,s.expands,s.liveExpand,s.outNovel,s.rootWins,s.adopts,s.lowAdopts,s.invent,s.history,s.paid);}
#endif
'''
probe='''#if !defined(PF_RELEASE)
if(const char* path=getenv("PF_ROOT")){
 FILE*f=fopen(path,"r");if(!f)return 2;Plan root;for(int i=1;i<=n;i++)if(fscanf(f,"%d",&root.a[i])!=1)return 3;fclose(f);root.assess();
 if(const char* path2=getenv("PF_BANK")){FILE*g=fopen(path2,"r");if(!g)return 4;Plan row;int cnt=0;
 while(cnt<200&&fscanf(g,"%d",&row.a[1])==1){for(int i=2;i<=n;i++)if(fscanf(g,"%d",&row.a[i])!=1)return 5;row.assess();observe(row);++cnt;}fclose(g);}
 printLog=true;int cc=12;if(const char*e=getenv("PF_CALLS"))cc=atoi(e);double air=.0185;if(const char*e=getenv("PF_AIR"))air=atof(e);
 Plan result=root,any;bool has=false;for(int t=0;t<cc;++t){Plan q;if(run(q,root,cpu()+air,t*29)){if(!has||q.value()>any.value())any=q;has=true;}}
 if(has)result=any;
 for(int i=1;i<=n;i++)printf("%d%c",result.a[i]," \\n"[i==n]);
 '''+stats+'''
 return 0;}
#endif
'''
rpl('int main(){read();','int main(){\n'+diag+settings+'read();\n'+probe)
rpl('for(int i=1;i<=n;++i)printf("%d%c",res.a[i]," \\n"[i==n]);}',stats+'\nfor(int i=1;i<=n;++i)printf("%d%c",res.a[i]," \\n"[i==n]);}')
(out/'ForestBridge.cpp').write_text(src)
