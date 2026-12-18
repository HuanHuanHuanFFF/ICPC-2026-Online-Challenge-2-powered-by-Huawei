from pathlib import Path
p=Path('src')
a=(p/'PinCrossIdeal-live.cpp').read_text()
z=a.index('int main(){');a=a[:z]+(p/'nested_ideal.inc').read_text()+a[z:]
old='''if(n>=42)OrthogonalIdeal::run(min(LIMIT-.72,now+min(.69,(LIMIT-now)*.16)));
else anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'''
assert a.count(old)==1
a=a.replace(old,r'''if(n>=70){
 double until=min(LIMIT-.74,now+min(.72,(LIMIT-now)*.167));
 Plan base=best,alt;int p=0,q=0;
 if(NestedIdeal::generate(alt,base,cheap,min(until-.045,now+.074),p,q)){
   ++NestedIdeal::promoted;
   double t=cpu();anneal(t,t+(until-t)*.47,false);Plan guard=best;
   cur=best=alt;bestVal=alt.value();reset();
   anneal(cpu(),until,false);
   if(bestVal<guard.value()){best=guard;bestVal=guard.value();}
   else NestedIdeal::lift=max(NestedIdeal::lift,bestVal-guard.value());
   cur=best;reset();
 }else OrthogonalIdeal::run(until);
}else if(n>=42)OrthogonalIdeal::run(min(LIMIT-.72,now+min(.69,(LIMIT-now)*.16)));
else anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);''')
stat=r'''
fprintf(stderr,"NESTED calls %d model %d tested %d shapes %d valid %d full %d caps %d fail %d states %d adopted %d lift %.8f cpu %.8f\n",NestedIdeal::calls,NestedIdeal::built,NestedIdeal::hints,NestedIdeal::plans,NestedIdeal::valid,NestedIdeal::full,NestedIdeal::skips,NestedIdeal::earlyNone,NestedIdeal::steps,NestedIdeal::promoted,NestedIdeal::lift,NestedIdeal::total);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
(p/'NestedIdeal-live.cpp').write_text(a)
b=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,b;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();int p=0,q=0;
 const int mode=Input::read();bool ok;
 if(mode==0)ok=NestedIdeal::generate(b,a,a,cpu()+.35,p,q);
 else{p=Input::read();q=Input::read();NestedIdeal::B l,h;for(int i=0;i<p;++i)l.set(Input::read());for(int i=0;i<q;++i)h.set(Input::read());ok=NestedIdeal::decode(b,a,l,h,p,q,cpu()+.6);}
 if(!ok)b=a;
'''+stat+r'''
 fprintf(stderr,"NESTSELECT %d %d %d\n",ok,p,q);
 for(int i=1;i<=n;++i)printf("%d%c",b.a[i]," \n"[i==n]);
}
'''
(p/'NestedIdeal-replay.cpp').write_text(b)
