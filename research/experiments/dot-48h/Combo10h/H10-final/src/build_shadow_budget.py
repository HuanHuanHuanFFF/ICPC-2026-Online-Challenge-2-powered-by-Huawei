"""When true budget lattice is too wide, keep an exact-priced corridor with actual budget and dual certificate."""
from pathlib import Path
import re
p=Path('src')
def run(a):
 def rep(x,y):
    nonlocal a
    assert a.count(x)==1,x
    a=a.replace(x,y)
 rep('int tried,solved,width,anchored,passed,states,bandsMade,loose;','int tried,solved,width,anchored,passed,states,bandsMade,loose,prices,safe,over,duals,pure;')
 rep('   if(h>52)return false;','   // Wide fee lattices use the exact relaxed price solve, never a clipped cost layer.')
 rep('__int128 priced(const Node& x,int w){return __int128(B)*x.value-__int128(500000LL)*w*x.paid;}','''__int128 priced(const Node& x,int w,int mu){
   return __int128(16)*B*x.value-__int128(500000LL)*w*x.paid*(mu>0?mu:16);
 }''')
 rep('bool step(Plan&out,const Frame&A,int w,double until,__int128&bound){','''bool step(Plan&out,const Frame&A,int w,double until,__int128&bound,int mu=0){
 const bool compact=A.easy||mu!=0;
 auto prefer=[&](const Node& q,const Node& o){
    if(mu<0&&q.paid!=o.paid)return q.paid<o.paid;
    if(!compact)return q.value>o.value;
    const __int128 a=priced(q,w,mu),b=priced(o,w,mu);
    return a>b||(a==b&&q.paid<o.paid);
 };''')
 rep('if(real>B-A.floor)continue;','if(!mu&&real>B-A.floor)continue;')
 rep('(A.easy?0:unsigned(real/A.unit))','(compact?0:unsigned(real/A.unit))')
 rep('if(A.easy?priced(q,w)>priced(o,w):q.value>o.value)o=q;','if(prefer(q,o))o=q;')
 rep('''    const __int128 p=priced(v,w)-__int128(500000LL)*w*A.floor;
    if(k<0||p>bound)bound=p,k=i;''','''    const __int128 p=priced(v,w,mu)-__int128(500000LL)*w*A.floor*(mu>0?mu:16);
    if(k<0||(mu<0?prefer(v,table[n][k]):(p>bound||(p==bound&&v.paid<table[n][k].paid))))
       bound=p,k=i;''')
 rep('if(v.c!=cost||v.c>B)return false;','if(v.c!=cost||(!mu&&v.c>B))return false;')
 rep(' if(!F->prepare(min(stop,now+.065)))return false;',''' if(!F->prepare(min(stop,now+.065)))return false;
 if(F->h>52){
    Plan top;if(seed)top=*seed;
    int w=max(1,seed?seed->g:Q+n*85000),lo=0,hi=0,mu=16;
    bool got=false;
    for(int r=0;r<6&&cpu()+.0015<stop;++r){
       if(mu==0||(hi&&hi-lo<=1))break;
       if(!seed&&!got&&r==3&&!hi)mu=-1;
       Plan q;__int128 bound;
       if(!step(q,*F,w,stop,bound,mu))break;
       if(mu<0)++pure;else ++prices;
       if(q.c<=B){
          ++safe;
          if((!seed&&!got)||q.value()>top.value())top=q;
          got=true;
          if(mu>=16&&q.g==w&&(mu==16||q.c==B)){top=q;++duals;break;}
          if(mu<0)break;
          if(mu==16){
             if(w==top.g)break;
             w=max(1,top.g);lo=hi=0;mu=16;continue;
          }
          hi=mu;
       }else{
          ++over;if(mu<0)break;
          lo=mu;
       }
       mu=hi?(hi+lo)/2:min(1048576,mu*(r<2?4:8));
    }
    duration+=cpu()-now;
    if(!got)return false;
    if(seed)lift=max(lift,top.value()-seed->value());
    ++solved;out=top;return true;
 }''')
 rep('''__int128(B)*(500000LL*(top.g-Q)-ll(w)*top.e)-__int128(500000LL)*w*top.c==bound''',
     '''(16*__int128(B)*(500000LL*(top.g-Q)-ll(w)*top.e)-__int128(8000000LL)*w*top.c)==bound''')
 return a
for kind in ('live','replay'):
 a=run((p/('ShadowPairs-'+kind+'.cpp')).read_text())
 if kind=='live':a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"BUDGET_DUAL price %d within %d over %d cert %d pure %d\n",
   SlidingFees::prices,SlidingFees::safe,SlidingFees::over,SlidingFees::duals,SlidingFees::pure);''')
 else:
    k=a.rindex('\n}')
    a=a[:k]+r'''
 fprintf(stderr,"SHADOWPRICE %d %d %d %d %d\n",SlidingFees::prices,SlidingFees::safe,SlidingFees::over,SlidingFees::duals,SlidingFees::pure);
'''+a[k:]
 (p/('ShadowBudget-'+kind+'.cpp')).write_text(a)
 if kind=='live':
    b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
    (p/'ShadowBudget-clean.cpp').write_text(b)
