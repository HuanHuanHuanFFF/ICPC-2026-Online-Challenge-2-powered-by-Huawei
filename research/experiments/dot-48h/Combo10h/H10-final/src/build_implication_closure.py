"""Conditional order implications can force an arbitrary-size joint switch."""
from pathlib import Path
import re
s=Path('src')
a=(s/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end)');a=a[:i]+(s/'implication_closure.inc').read_text()+'\n'+a[i:]
q=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(q)==1
a=a.replace(q,r''' static bool implicationOnce=false;
 if(!implicationOnce&&progress>.53&&n>=40&&m>0&&end-now>.29){
    implicationOnce=true;Plan q;bool got=ImplicationClosure::run(q,best,min(end-.18,now+.072));
#ifndef IMPL_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++ImplicationClosure::applied;reset();
       for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+q)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"IMPLCLOSURE offered %d complete %d closure %d cycle %d pair %d firstWin %d pairWin %d adopt %d flip %d blocked %d examined %d gain %.9f cpu %.8f\n",
 ImplicationClosure::offered,ImplicationClosure::complete,ImplicationClosure::closures,ImplicationClosure::cycle,
 ImplicationClosure::paired,ImplicationClosure::confirmed,ImplicationClosure::pairConfirmed,ImplicationClosure::applied,
 ImplicationClosure::maxFlip,ImplicationClosure::refused,ImplicationClosure::examined,ImplicationClosure::gain,ImplicationClosure::used);''')
(s/'ImplicationClosure-live.cpp').write_text(a)
c,k=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert k==1
(s/'ImplicationClosure-clean.cpp').write_text(c)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,q;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int l=Input::read(),r=Input::read(),k=Input::read(),m=Input::read(),audit=Input::read();
 bool ok;
 if(l){
    if(k<1||m<1||m>250||r<l+k*m||r+k*m-1>n)return 2;
    ImplicationClosure::Logic z(a,{l,r,k,m,0.});
    if(audit&&m<=12&&z.prepare(cpu()+.45)){
       for(unsigned i=0;i<(1u<<m);++i){
          ImplicationClosure::Bits f(i);bool yes=z.permitted(f);
          for(int j=0;j<m;++j)if(f.test(j)&&(z.force[j]&~f).any())yes=false;
          printf("%d",yes);
       }
       puts("");
    }
    ImplicationClosure::Logic s(a,{l,r,k,m,0.});ok=s.search(q,cpu()+.5);
 }else ok=ImplicationClosure::run(q,a,cpu()+.32);
 if(!ok)q=a;
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 fprintf(stderr,"IMPLCASE %d %d %d %d %d %d %d %d %d %d %d %.9f %.8f\n",
 ok,ImplicationClosure::offered,ImplicationClosure::complete,ImplicationClosure::closures,ImplicationClosure::cycle,
 ImplicationClosure::paired,ImplicationClosure::confirmed,ImplicationClosure::pairConfirmed,ImplicationClosure::maxFlip,
 ImplicationClosure::refused,ImplicationClosure::examined,ImplicationClosure::gain,ImplicationClosure::used);
}
'''
(s/'ImplicationClosure-replay.cpp').write_text(r)
