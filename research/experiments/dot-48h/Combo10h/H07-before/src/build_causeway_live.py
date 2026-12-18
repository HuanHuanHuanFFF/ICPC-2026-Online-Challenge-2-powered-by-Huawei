from pathlib import Path
import re

p=Path('src')
s=p.joinpath('GalleryQuay-SP-control.cpp').read_text()
eng=p.joinpath('block_cut.inc').read_text().split('struct CutEdge',1)[0]+'}\n'
i=s.index('int main(){')
s=s[:i]+eng+p.joinpath('causeway.inc').read_text()+s[i:]
a='initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'
assert s.count(a)==1
s=s.replace(a,r'''initSpan();double now=cpu(),mid=now+(LIMIT-now)*fr;
if(n>=30&&mid-now>.31){
   const double prep=now+.067;anneal(now,prep,false);cur=best;reset();
#ifndef CAUSEWAY_NO
   Plan out;double cutEnd=min(mid-.164,cpu()+.112);
   if(Causeway::run(out,best,7,33,1,cutEnd)){
     cur=out;retain();reset();
   }
#ifndef CAUSEWAY_ONLY
   else if(Causeway::topMoved>0&&Causeway::branchDiversity>=3&&mid-cpu()>.149){
     cur=Causeway::bridge;retain();reset(); double z=cpu();anneal(z,min(z+.104,mid-.034),false);
     cur=best;reset();
   }
#endif
#endif
   anneal(cpu(),mid,false);
}else anneal(now,mid,false);
chained(LIMIT);''')
a='auto& res=feasible?best:cheap;'
assert s.count(a)==1
s=s.replace(a,a+r'''
#ifdef TRACE_CAUSEWAY
fprintf(stderr,"CAUSEWAY prepped %d attempts %d flows %d unions %d candidate %d sideChange %d feas %d local %d alt %.9f paid %.7f\n",
 Causeway::prepared,Causeway::attempted,Causeway::flows,Causeway::unions,Causeway::candidate,Causeway::branchDiversity,Causeway::feasibleEnds,Causeway::adopted,Causeway::topMoved,Causeway::paid);
#endif
''')
s=s.replace('#include <bitset>','#include <bitset>\n#include <tuple>')
assert len(re.findall(r'\bspan\(',s))==3
s=re.sub(r'\bspan\(','drawSpan(',s)
p.joinpath('Causeway-live.cpp').write_text(s)
