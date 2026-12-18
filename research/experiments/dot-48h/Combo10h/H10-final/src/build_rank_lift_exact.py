"""Turn a wide original window problem into an equivalent narrow one using necessary paid-rank inequalities."""
from pathlib import Path
import re
p=Path('src')
a=(p/'ExactLogOnly-live.cpp').read_text()
i=a.index('int main(){');a=a[:i]+(p/'rank_lift.inc').read_text()+'\n'+a[i:]
q='    if(TrueFrontier::solve(trueBest,exact,min(end-.050,cpu()+.127))){'
assert a.count(q)==1
a=a.replace(q,r'''    bool got=TrueFrontier::solve(trueBest,exact,min(end-.050,cpu()+.116));
    if(!got)got=RankLift::run(trueBest,exact,min(end+.012,cpu()+.155));
    if(got){''')
a=a.replace('          fprintf(stderr,"TRUE_SKYLINE full',r'''          fprintf(stderr,"RANK_LIFT try %d ready %d proof %d unique %d oldwidth %d new %d slack %lld min %lld\n",
                  RankLift::tried,RankLift::narrowed,RankLift::exact,RankLift::atMost,RankLift::fromWidth,RankLift::toWidth,RankLift::unused,RankLift::lower);
          fprintf(stderr,"TRUE_SKYLINE full''')
(p/'RankLiftExact-live.cpp').write_text(a)
s,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==2
(p/'RankLiftExact-clean.cpp').write_text(s)
b=a.split('int main(){',1)[0]+r'''
int main(){
 read();Plan q;bool proof=false;bool ok=RankLift::run(q,proof,cpu()+.55);
 if(ok)for(int t=1;t<=n;++t)printf("%d%c",q.a[t]," \n"[t==n]);
 fprintf(stderr,"RANKEQUIV %d %d %d %d %d %lld %lld %d %.8f\n",ok,proof,RankLift::atMost,
 RankLift::fromWidth,RankLift::toWidth,RankLift::lower,RankLift::unused,TrueFrontier::maxLayer,RankLift::paid);
}
'''
(p/'RankLiftExact-replay.cpp').write_text(b)
