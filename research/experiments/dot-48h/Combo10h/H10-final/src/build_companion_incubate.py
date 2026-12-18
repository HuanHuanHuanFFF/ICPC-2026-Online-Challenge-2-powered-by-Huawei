"""Give a mathematically new prefix ideal a protected local search before comparing both lanes."""
from pathlib import Path
import re
p=Path('src');a=(p/'CompanionIdeals-live.cpp').read_text()
i=a.index('void chained(double end)')
a=a[:i]+r'''
namespace IdealIncubator {
struct Fence{
 int l[N],r[N];
 Fence(const CompanionIdeals::Deal&g){
    for(int x=1;x<=n;++x){
       l[x]=V[x].l;r[x]=V[x].r;
       if(g.S[x])V[x].r=min(V[x].r,g.cut);
       else V[x].l=max(V[x].l,g.cut+1);
    }
 }
 ~Fence(){for(int x=1;x<=n;++x)V[x].l=l[x],V[x].r=r[x];}
};
int tests,built,behind,retains,won,novel;
double peak,seedLoss,time;
void open(const Plan& root){
 cur=best=root;bestVal=root.value();reset();
}
void next(const Plan& root,const CompanionIdeals::Deal&d,double span,bool lock){
 open(root);double now=cpu();
 if(lock&&span>.032){
    Fence z(d);reset();anneal(now,now+span*.52,false);
 }
 cur=best;reset();anneal(cpu(),now+span,false);
}
void run(double end){
 if(cpu()+.49>=end)return;
 ++tests;double z=cpu();
 Plan p=best,b=cur,q;CompanionIdeals::Deal d;
 if(!CompanionIdeals::tryAll(q,d,p,b,z+.119))return;
 ++built;behind+=q.value()<p.value();
 seedLoss=min(seedLoss,q.value()-p.value());
 double slice=min(.137,.41*(end-cpu()-.14));
 if(slice<.034)return;
 const auto seed0=seed;next(p,d,slice,false);Plan r=best;
 const auto seed1=seed;seed=seed0;
#ifdef COMPANION_INCUBATOR_HOLD
 next(p,d,slice,false);
#else
 next(q,d,slice,true);
#endif
 bool is=CompanionIdeals::actual(best,d);retains+=is;
 double s=bestVal-r.value();
 if(s>1.e-13){++won;novel+=is;peak=max(peak,s);}
 else{best=r;bestVal=r.value();seed=seed1;}
 cur=best;reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
 time+=cpu()-z;
}
}
'''+a[i:]
a=a.replace('if(!gate&&progress>.51&&n>=33&&end-now>.33){','if(!gate&&progress>.49&&n>=33&&end-now>.54){')
a=a.replace('gate=true;CompanionIdeals::take(min(end-.18,now+.153));','gate=true;IdealIncubator::run(end);')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"COMP_INC tests %d built %d behind %d retained %d won %d novel %d loss %.9f gain %.9f cpu %.8f\n",
 IdealIncubator::tests,IdealIncubator::built,IdealIncubator::behind,IdealIncubator::retains,IdealIncubator::won,
 IdealIncubator::novel,IdealIncubator::seedLoss,IdealIncubator::peak,IdealIncubator::time);''')
(p/'CompanionIncubate-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'CompanionIncubate-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){
 read();Plan a,b,q;
 for(int i=1;i<=n;++i){int x=Input::read();a.a[i]=x?x:i;}
 for(int i=1;i<=n;++i){int x=Input::read();b.a[i]=x?x:a.a[i];}
 a.assess();b.assess();CompanionIdeals::Deal d;
 bool got=CompanionIdeals::tryAll(q,d,a,b,cpu()+.42);if(!got)q=a;
 const char*t=getenv("COMPANION_TEST_SECONDS");double span=t?atof(t):.137;
 if(span<.025||span>1.3)return 1;
 for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
 lists(Q+n*85000.);initSpan();
 printf("%d ",got);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 auto stored=seed;IdealIncubator::next(a,d,span,false);Plan regular=best;
 for(int i=1;i<=n;++i)printf("%d%c",best.a[i]," \n"[i==n]);
 seed=stored;IdealIncubator::next(q,d,span,got);
 for(int i=1;i<=n;++i)printf("%d%c",best.a[i]," \n"[i==n]);
 fprintf(stderr,"COMPX %d %d %d %d %d %.9f %.9f %.9f %.9f\n",got,d.cut,d.k,d.shift,got&&CompanionIdeals::actual(best,d),
 a.value(),q.value(),regular.value(),best.value());
}
'''
(p/'CompanionIncubate-replay.cpp').write_text(r)
