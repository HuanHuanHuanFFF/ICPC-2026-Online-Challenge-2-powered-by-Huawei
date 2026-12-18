"""Broad-graph continuation: exact small corridor with a few long travelers selected from geometry."""
from pathlib import Path
import re
p=Path('src');a=(p/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end)');a=a[:i]+(p/'sliding_fee_lattice.inc').read_text()+'\n'+(p/'shadow_frontier.inc').read_text()+'\n'+a[i:]
s=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(s)==1
a=a.replace(s,r''' static bool gate=false;
 if(!gate&&progress>.53&&n>=33&&end-now>.38){
    gate=true;Plan q;
    Plan parked=best;Plan scout=cur;
    bool got=ShadowFrontier::run(q,parked,scout,min(end-.24,now+.135),false);
#ifndef SHADOW_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++ShadowFrontier::taken;reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+s)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"SHADOW calls %d travelOffered %d finish %d taken %d actual %d max %d proposals %d cert %d states %d H %lld gain %.9f cpu %.8f\n",
 ShadowFrontier::tested,ShadowFrontier::eligible,ShadowFrontier::complete,ShadowFrontier::taken,ShadowFrontier::travels,
 ShadowFrontier::longest,ShadowFrontier::ranked,SlidingFees::anchored,SlidingFees::states,SlidingFees::budgetUnits,
 ShadowFrontier::lifted,ShadowFrontier::paid);''')
(p/'ShadowFrontier-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'ShadowFrontier-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,scout,q;for(int i=1;i<=n;++i){
 int x=Input::read();a.a[i]=x?x:i;
}a.assess();scout=a;
 for(int i=1;i<=n;++i){int x=Input::read();if(x)scout.a[i]=x;}
 scout.assess();bool got=ShadowFrontier::run(q,a,scout,cpu()+.56,false);
 if(!got)q=a;
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 fprintf(stderr,"SHADOWCASE %d %d %d %d %d %d %d %d %d %lld %.9f %.8f\n",got,ShadowFrontier::eligible,
 ShadowFrontier::complete,ShadowFrontier::travels,ShadowFrontier::longest,ShadowFrontier::ranked,
 SlidingFees::width,SlidingFees::anchored,SlidingFees::states,SlidingFees::budgetUnits,ShadowFrontier::lifted,ShadowFrontier::paid);
}
'''
(p/'ShadowFrontier-replay.cpp').write_text(r)
