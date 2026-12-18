"""Compose a fresh aligned range of macroscopic binary choices by exact pair fee and adjacency terms."""
from pathlib import Path
import re
p=Path('src');a=(p/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end)');a=a[:i]+(p/'band_switch.inc').read_text()+'\n'+a[i:]
s=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(s)==1
a=a.replace(s,r''' static bool banded=false;
 if(!banded&&progress>.58&&n>=49&&end-now>.30){
    banded=true;Plan q;bool got=BandSwitch::run(q,best,min(end-.19,now+.141));
#ifndef BAND_SWITCH_HOLD
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++BandSwitch::applied;reset();
       for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+s)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"BAND_SWITCH scopes %d exact %d wins %d taken %d switches %d slots %d aloneWin %d full %d visits %lld overspend %lld invalid %lld gain %.10f cpu %.8f\n",
 BandSwitch::offered,BandSwitch::complete,BandSwitch::found,BandSwitch::applied,BandSwitch::big,BandSwitch::changed,
 BandSwitch::positive,BandSwitch::monolithic,BandSwitch::visited,BandSwitch::badFee,BandSwitch::badPre,BandSwitch::lift,BandSwitch::paid);''')
(p/'BandSwitch-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'BandSwitch-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,q;for(int t=1;t<=n;++t){int x=Input::read();a.a[t]=x?x:t;}
 a.assess();bool okay=false;
 int l=Input::read(),r=Input::read(),k=Input::read(),m=Input::read();
 if(l){
    if(r<l+k*m||r+k*m-1>n||k<1||m<1||m>BandSwitch::K)return 2;
    BandSwitch::Model S(a,{l,r,k,m,0.});okay=S.solve(q,cpu()+.59);
 }
 else okay=BandSwitch::run(q,a,cpu()+.26);
 if(!okay)q=a;
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 fprintf(stderr,"BANDCASES %d %d %d %d %d %d %lld %lld %lld %.10f %.8f\n",okay,BandSwitch::offered,BandSwitch::complete,BandSwitch::big,
 BandSwitch::positive,BandSwitch::monolithic,BandSwitch::visited,BandSwitch::badFee,BandSwitch::badPre,q.value()-a.value(),BandSwitch::paid);
}
'''
(p/'BandSwitch-replay.cpp').write_text(r)
