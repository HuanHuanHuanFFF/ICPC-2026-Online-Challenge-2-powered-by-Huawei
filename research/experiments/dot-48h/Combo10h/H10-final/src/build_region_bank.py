from pathlib import Path
import re
p=Path('src');a=(p/'AffineLease-live.cpp').read_text();i=a.index('int main(){')
a=a[:i]+(p/'lease_region_bank.inc').read_text()+a[i:]
needle='''Plan lease;if(AffineLease::run(lease,best,min(LIMIT-.45,cpu()+.033))){
#ifndef LEASE_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);'''
assert a.count(needle)==1
a=a.replace(needle,r'''Plan lease;if(LeaseBank::run(lease,best,min(LIMIT-.45,cpu()+.051))){
#ifndef REGION_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);''')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"REGION_BANK floors %d groups %d options %d nodes %d pruned %d finished %d multi %d over %d cheap %d activeRegions %d widest %d gain %.8f sec %.8f\n",
 LeaseBank::setsChecked,LeaseBank::groups,LeaseBank::options,LeaseBank::nodes,LeaseBank::pruned,LeaseBank::feasibleEnd,LeaseBank::combined,
 LeaseBank::overNeeded,LeaseBank::cheapUsed,LeaseBank::usedModes,LeaseBank::maxChanged,LeaseBank::gain,LeaseBank::paid);''')
(p/'RegionBank-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'RegionBank-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,out;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
int count=Input::read();bool ok=false;
if(count>0&&count<=LeaseBank::GMAX){
 vector<vector<LeaseBank::Mode>> groups(count);
 for(auto& group:groups){
    int nMode=Input::read();group.emplace_back();
    for(int i=0;i<nMode;++i){
       int nEdit=Input::read();Plan q=a;LeaseBank::Mode w;
       for(int k=0;k<nEdit;++k){int pos=Input::read(),task=Input::read();q.a[pos]=task;w.edit.emplace_back(pos,task);}
       q.assess();w.fee=q.c-a.c;w.qual=q.g-a.g;w.risk=q.e-a.e;
       LeaseBank::keep(group,move(w));
    }
 }
 LeaseBank::Pick pick(a,groups,cpu()+.4,a.value());ok=pick.run(out);
}else ok=LeaseBank::run(out,a,cpu()+.18);
const auto&q=ok?out:a;
for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
fprintf(stderr,"REGIONCASE %d %d %d %d %d %d\n",ok,LeaseBank::setsChecked,LeaseBank::options,LeaseBank::combined,LeaseBank::overNeeded,LeaseBank::usedModes);
}
'''
(p/'RegionBank-replay.cpp').write_text(r)
