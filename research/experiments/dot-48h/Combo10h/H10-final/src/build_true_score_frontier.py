"""Exact non-scalarized skyline continuation with provable log comparisons."""
from pathlib import Path
import re
p=Path('src');a=(p/'TaxedFrontier-live.cpp').read_text()
s='bool prepare(double until){';assert a.count(s)==1
a=a.replace(s,'bool prepare(double until,bool limited=true){')
s='if(h>52)return false;';assert a.count(s)==1
a=a.replace(s,'if(limited&&h>52)return false;')
i=a.index('int main(){');a=a[:i]+(p/'true_score_frontier.inc').read_text()+'\n'+a[i:]
s=' if(n>13){\n    Plan q;if(SlidingFees::compute(q,feasible?&best:nullptr,cpu()+.203)){'
assert a.count(s)==1
a=a.replace(s,r''' if(n>1){
    const double end=cpu()+.206;Plan trueBest;bool exact=false;
    if(TrueFrontier::solve(trueBest,exact,min(end-.050,cpu()+.127))){
#ifndef TRUE_FRONTIER_HOLD
       if(exact){
#ifdef TRACE_CWEIR
          fprintf(stderr,"TRUE_SKYLINE full 1 cert 1 width %d labels %d checks %lld visited %lld cpu %.8f\n",SlidingFees::width,
                 TrueFrontier::maxLayer,TrueFrontier::compared,TrueFrontier::arcs,TrueFrontier::spent);
#endif
          for(int i=1;i<=n;++i)printf("%d%c",trueBest.a[i]," \n"[i==n]);
          return 0;
       }
       cur=trueBest;retain();
#endif
    }
    Plan q;if(n>13&&SlidingFees::compute(q,feasible?&best:nullptr,end)){''')
a=a.replace('#ifdef TRACE_CWEIR\nfprintf(stderr,"WINDOW_TAX',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"TRUE_SKYLINE tried %d complete %d cert %d unresolved %d max %d comparisons %lld cpu %.8f\n",TrueFrontier::tested,TrueFrontier::completed,
 TrueFrontier::issued,TrueFrontier::unknown,TrueFrontier::maxLayer,TrueFrontier::compared,TrueFrontier::spent);
fprintf(stderr,"WINDOW_TAX''')
(p/'TrueScoreFrontier-live.cpp').write_text(a)
# Keep inner preprocessor pairs in the standalone authority; erase only complete reporting guards.
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==2
(p/'TrueScoreFrontier-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan q;bool z=false;
 bool ok=TrueFrontier::solve(q,z,cpu()+.7);
 if(ok)for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 fprintf(stderr,"TRUESKY %d %d %d %d %d %lld %lld %.8f\n",ok,z,TrueFrontier::maxLayer,SlidingFees::width,TrueFrontier::unknown,
 TrueFrontier::compared,TrueFrontier::arcs,TrueFrontier::spent);
}
'''
(p/'TrueScoreFrontier-replay.cpp').write_text(r)
