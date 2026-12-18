from pathlib import Path
p=Path('src')
a=(p/'NewIdealStrip-live.cpp').read_text()
x=a.index('namespace OrthogonalIdeal {')
a=a[:x]+(p/'stable_ideal_exchange.inc').read_text()+a[x:]
old='''    Plan w;bool ok=IdealInterleave::run(w,a,S,p,min(end,cpu()+.0075));
    if(!ok||!wordOK(w)){++gateFails;continue;}'''
assert a.count(old)==1
a=a.replace(old,r'''    Plan w;bool ok=IdealInterleave::run(w,a,S,p,min(end,cpu()+.0075));
    if((!ok||used<=2)&&cpu()+.004<end){
       Plan q;if(StableIdeal::search(q,a,S,p,x,min(end,cpu()+.008))){
          if(!ok||q.value()>w.value()+1.e-13){
             if(!ok)++StableIdeal::hardSaved;
             else StableIdeal::lift=max(StableIdeal::lift,q.value()-w.value());
             w=q;S=prefix(w,p);ok=true;++StableIdeal::repaired;
          }
       }
    }
    if(!ok||!wordOK(w)){++gateFails;continue;}''')
stats=r'''
fprintf(stderr,"STABLEIDEAL tries %d pairs %d priced %d evaluated %d decoded %d new %d hardSaved %d accepted %d lift %.8f paid %.8f\n",StableIdeal::tries,StableIdeal::candidates,StableIdeal::priced,StableIdeal::verification,StableIdeal::geometry,StableIdeal::did,StableIdeal::hardSaved,StableIdeal::repaired,StableIdeal::lift,StableIdeal::paid);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stats)
(p/'StableIdeal-live.cpp').write_text(a)
r=a.split('int main(){',1)[0]+r'''
int main(){
 read();Plan a,q;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int p=Input::read(),x=Input::read(),mode=Input::read();OrthogonalIdeal::Bits s;
 bool ok=OrthogonalIdeal::ideal(a,p,x,0,s);
 if(ok){
   if(mode)ok=StableIdeal::search(q,a,s,p,x,cpu()+.50,mode==2);
   else ok=IdealInterleave::run(q,a,s,p,cpu()+.50);
 }
 if(!ok)q=a;
'''+stats+r'''
 fprintf(stderr,"STABLE preselected %d decoded %d\n",int(s.count()),ok);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
}
'''
(p/'StableIdeal-replay.cpp').write_text(r)
