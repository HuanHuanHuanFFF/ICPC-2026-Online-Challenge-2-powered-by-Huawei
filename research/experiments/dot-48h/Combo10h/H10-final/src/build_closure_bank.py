from pathlib import Path
import re
p=Path('src');a=(p/'AffineLease-live.cpp').read_text()
i=a.index('int main(){')
b=(p/'ideal_interleave.inc').read_text()
needle='CycleQuotient::measure({c,g,r})';assert b.count(needle)==1
a=a[:i]+b.replace(needle,'(g==0&&n>1?-60.:log(double(max(1,g))))-c*invB-.000002*r')+(p/'cut_closure_bank.inc').read_text()+a[i:]
needle='''Plan lease;if(AffineLease::run(lease,best,min(LIMIT-.45,cpu()+.033))){
#ifndef LEASE_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);'''
assert a.count(needle)==1
a=a.replace(needle,'ClosureBank::launch(cpu());chained(LIMIT);')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"CLOSURE_BANK cuts %d matches %d tried %d decoded %d paired %d pairedWon %d sameCross %d depth %d packs %d newFinal %d below %d won %d init %.8f payoff %.8f time %.8f\n",
 ClosureBank::band,ClosureBank::matches,ClosureBank::tried,ClosureBank::decoded,ClosureBank::paired,ClosureBank::pairedWon,
 ClosureBank::netZero,ClosureBank::chosenSize,ClosureBank::chosenParts,ClosureBank::newAnchor,ClosureBank::lower,ClosureBank::win,
 ClosureBank::loss,ClosureBank::gain,ClosureBank::timeCost);''')
(p/'ClosureBank-live.cpp').write_text(a)
s,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
i=s.index('constexpr int WIDE=34;');j=s.index('bool validate(const Plan&q){',i);s=s[:i]+s[j:]
i=s.index('struct Problem {');j=s.index('namespace IdealInterleave {',i);s=s[:i]+'}\n'+s[j:]
(p/'ClosureBank-clean.cpp').write_text(s)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,out;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
int fixed=Input::read(),c=0,k=0,t=0;
const bool ok=ClosureBank::draw(out,a,cpu()+.21,c,k,t,fixed);
const auto&q=ok?out:a;for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
fprintf(stderr,"CLOSURECASE %d %d %d %d %d %d\n",ok,c,k,t,ClosureBank::netZero,ClosureBank::paired);
}
'''
(p/'ClosureBank-replay.cpp').write_text(r)
