from pathlib import Path
import re
p=Path('src');a=(p/'RegionBank-live.cpp').read_text()
needle='struct Mode{ll fee=0;int qual=0,risk=0;vector<pair<int,int>> edit;};'
assert a.count(needle)==1
a=a.replace(needle,'struct Mode{ll fee=0;int qual=0,risk=0,reach=0;vector<pair<int,int>> edit;};')
needle='return a.fee<=b.fee&&a.qual>=b.qual&&a.risk<=b.risk;'
assert a.count(needle)==1
a=a.replace(needle,'return a.fee<=b.fee&&a.qual>=b.qual&&a.risk<=b.risk&&a.reach>=b.reach&&a.edit.size()>=b.edit.size();')
needle='for(int j=0;j<p.nK;++j)if(to[j]!=j)v.edit.emplace_back(p.pos[to[j]],p.job[j]);'
assert a.count(needle)==1
a=a.replace(needle,'for(int j=0;j<p.nK;++j)if(to[j]!=j){v.edit.emplace_back(p.pos[to[j]],p.job[j]);v.reach=max(v.reach,abs(p.pos[to[j]]-p.pos[j]));}')
idx=a.index('int main(){');a=a[:idx]+(p/'region_draft.inc').read_text()+a[idx:]
needle='''Plan lease;if(LeaseBank::run(lease,best,min(LIMIT-.45,cpu()+.051))){
#ifndef REGION_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);'''
assert a.count(needle)==1
a=a.replace(needle,'RegionDraft::paid();chained(LIMIT);')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"REGION_DRAFT offered %d made %d entered %d beganLower %d nSlots %d anchorsIn %d anchorsOut %d anyShape %d won %d wonWithAnchor %d priced %d bands %d init %.8f isolatedLift %.8f confirmedLift %.8f sec %.8f\n",
 RegionDraft::offered,RegionDraft::built,RegionDraft::attempted,RegionDraft::below,RegionDraft::largest,RegionDraft::anchors,
 RegionDraft::anchorsSurvive,RegionDraft::changed,RegionDraft::better,RegionDraft::novelWins,RegionDraft::processed,RegionDraft::setsP,
 RegionDraft::deficit,RegionDraft::isolatedGain,RegionDraft::localGain,RegionDraft::duration);''')
(p/'RegionDraft-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
i=b.index('vector<int> group(const Plan&a,const Cursor&C,int pass)')
j=b.index('namespace LeaseBank {',i);b=b[:i]+'}\n'+b[j:]
i=b.index('struct Pick{\n const Plan& a;')
j=b.index('namespace RegionDraft {',i);b=b[:i]+'''struct Pick{
 static double value(ll c,int g,int r){return (g==0&&n>1?-60.:log(double(max(1,g))))-c*invB-.000002*r;}
};
}
'''+b[j:]
(p/'RegionDraft-clean.cpp').write_text(b)
