from pathlib import Path

p=Path('src');core=p.joinpath('zone_frontier.inc').read_text()
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+core
p.joinpath('ZoneFront-replay.cpp').write_text(s+r'''
int main(){
 read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int k=Input::read(),mode=Input::read(),ms=Input::read();for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
 lists(Q+n*85000.);Plan out;if(!ZoneFront::run(out,a,k,mode,cpu()+.001*ms))out=a;
 fprintf(stderr,"ZONES tried %d kept %d overs %d joins %d coupled %d solved %d gain %.8f ms %.8f\n",ZoneFront::attempts,ZoneFront::kept,
 ZoneFront::overs,ZoneFront::join,ZoneFront::paired,ZoneFront::solved,ZoneFront::maxGain,ZoneFront::time);
 for(int i=1;i<=n;++i)printf("%d%c",out.a[i]," \n"[i==n]);
}
''')
s=p.joinpath('Causeway-live.cpp').read_text();a=s.index('namespace Causeway {');b=s.index('int main(){',a)
s=s[:a]+p.joinpath('causeway.inc').read_text()+core+s[b:]
x='''   if(Causeway::run(out,best,7,33,1,cutEnd)){
     cur=out;retain();reset();
   }
#ifndef CAUSEWAY_ONLY
   else if(Causeway::topMoved>0&&Causeway::branchDiversity>=3&&mid-cpu()>.149){
     cur=Causeway::bridge;retain();reset(); double z=cpu();anneal(z,min(z+.104,mid-.034),false);
     cur=best;reset();
   }
#endif'''
assert s.count(x)==1
s=s.replace(x,r'''   bool direct=Causeway::run(out,best,7,33,1,cutEnd);
   if(direct||(Causeway::topMoved>0&&Causeway::branchDiversity>=3&&mid-cpu()>.169)){
      if(!direct)out=Causeway::bridge;
      int k=direct?Causeway::chosenCut:Causeway::alternateCut;cur=out;retain();reset();
      double z=cpu(),r=min(z+.167,mid-.033);
#ifndef ZONE_OPEN
      int mode=1;
#ifdef ZONE_SOLVENT
      mode=0;
#endif
      Plan plan;if(ZoneFront::run(plan,out,k,mode,min(z+.106,r-.032)))cur=plan;else cur=out;
      retain();reset();
#endif
      anneal(cpu(),r,false);cur=best;reset();
   }''')
s=s.replace('Causeway::topMoved,Causeway::paid);','Causeway::topMoved,Causeway::paid);\nfprintf(stderr,"ZONES tried %d kept %d overs %d joins %d coupled %d solved %d gain %.8f time %.7f\\n",ZoneFront::attempts,ZoneFront::kept,ZoneFront::overs,ZoneFront::join,ZoneFront::paired,ZoneFront::solved,ZoneFront::maxGain,ZoneFront::time);')
p.joinpath('ZoneCauseway-live.cpp').write_text(s)
