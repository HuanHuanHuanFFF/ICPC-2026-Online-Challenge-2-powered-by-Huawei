from pathlib import Path
import re
p=Path('src');a=(p/'ForcedProjection-live.cpp').read_text()
i=a.index('int main(){');a=a[:i]+(p/'macro_draft.inc').read_text()+a[i:]
needle='''Plan lease;if(MacroAffine::run(lease,best,min(LIMIT-.45,cpu()+.066))){
#ifndef MACRO_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);'''
assert a.count(needle)==1
a=a.replace(needle,'MacroDraft::run();chained(LIMIT);')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"MACRO_DRAFT offered %d generated %d entered %d below %d paidTries %d accepted %d warmed %d leftIntact %d won %d novelWins %d moved %d span %d initDrop %.8f preLift %.8f terminal %.8f sec %.8f\n",MacroDraft::offered,MacroDraft::made,MacroDraft::entered,MacroDraft::below,MacroDraft::tries,MacroDraft::accepted,
MacroDraft::polished,MacroDraft::heldShape,MacroDraft::winning,MacroDraft::novelWins,MacroDraft::movedMax,MacroDraft::depthMax,MacroDraft::initialLoss,MacroDraft::preGain,MacroDraft::afterGain,MacroDraft::spent);''')
(p/'MacroDraft-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
i=b.index('vector<int> group(const Plan&a,const Cursor&C,int pass)');j=b.index('namespace MacroAffine {',i);b=b[:i]+'}\n'+b[j:]
i=b.index('bool run(Plan&out,const Plan&a,const MacroAffine::Lease& slot');j=b.index('namespace MacroDraft {',i);b=b[:i]+'}\n'+b[j:]
(p/'MacroDraft-clean.cpp').write_text(b)
