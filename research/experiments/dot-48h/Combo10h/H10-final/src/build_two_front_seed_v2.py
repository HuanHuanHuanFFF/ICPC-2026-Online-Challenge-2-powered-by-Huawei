"""Independent mirrored physical construction from both available ends; not an incumbent patch."""
from pathlib import Path
import re
p=Path('src');a=(p/'CycleWeirFlex-live.cpp').read_text()
i=a.index('int main(){');a=a[:i]+(p/'two_front_seed_v2.inc').read_text()+'\n'+a[i:]
q='anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'
assert a.count(q)==1;a=a.replace(q,'anneal(now,now+(LIMIT-now)*fr,false);TwoFrontSeed::offer(LIMIT);chained(LIMIT);')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"TWO_FRONT attempts %d feasible %d distinct %d down %d paidWin %d laid %d scan %lld feeReject %lld hallReject %lld floor %lld loss %.9f gain %.9f cpu %.8f\n",
 TwoFrontSeed::rounds,TwoFrontSeed::legal,TwoFrontSeed::novel,TwoFrontSeed::lowerSeed,TwoFrontSeed::beats,TwoFrontSeed::laid,
 TwoFrontSeed::scans,TwoFrontSeed::blockedFee,TwoFrontSeed::blockedTime,TwoFrontSeed::minFloor,TwoFrontSeed::initialDelta,
 TwoFrontSeed::meanGain,TwoFrontSeed::paid);''')
(p/'TwoFrontSeedV2-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'TwoFrontSeedV2-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,q;
 for(int i=1;i<=n;++i){int x=Input::read();a.a[i]=x?x:i;}
 a.assess();
 bool ok=TwoFrontSeed::roots(q,a,cpu()+.4);
 if(!ok)q=a;
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 fprintf(stderr,"TWOROOT %d %d %d %d %d %lld %lld %lld %.9f\n",ok,TwoFrontSeed::rounds,TwoFrontSeed::legal,
 TwoFrontSeed::novel,TwoFrontSeed::laid,TwoFrontSeed::scans,TwoFrontSeed::blockedFee,TwoFrontSeed::blockedTime,q.value()-a.value());
}
'''
(p/'TwoFrontSeedV2-replay.cpp').write_text(r)
