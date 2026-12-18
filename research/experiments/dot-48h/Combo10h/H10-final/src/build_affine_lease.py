from pathlib import Path
import re
p=Path('src')
a=(p/'CycleWeirFlex-live.cpp').read_text()
i=a.index('int main(){')
a=a[:i]+(p/'affine_lease.inc').read_text()+a[i:]
needle='initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);'
assert a.count(needle)==1
a=a.replace(needle,r'''initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);
Plan lease;if(AffineLease::run(lease,best,min(LIMIT-.45,cpu()+.033))){
#ifndef LEASE_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);''')
s=r'''
fprintf(stderr,"AFFINE pool %d groups %d exact %d tested %d legal %d changed %d confirmed %d width %d bound %lld benefit %.8f seconds %.8f\n",
 AffineLease::offered,AffineLease::duals,AffineLease::strict,AffineLease::complete,AffineLease::legal,
 AffineLease::sifted,AffineLease::improved,AffineLease::shape,AffineLease::vtris,AffineLease::gain,AffineLease::seconds);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+s)
a,c=re.subn(r'^#define Ck\(a\) oldW\[p\[a\]\]\n','',a,flags=re.M);assert c==1
a,c=re.subn(r'\bCk\(([-a-z0-9]+)\)',r'oldW[p[\1]]',a);assert c==7
(p/'AffineLease-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'AffineLease-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,out;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
int k=Input::read(),mode=Input::read();bool yes=false;ll L=0,U=0;
if(k>0){
 vector<int> P(k);for(int &p:P)p=Input::read();
 AffineLease::Cursor h(a);AffineLease::Problem aP;int opt[AffineLease::WIDE];
 if(aP.make(a,h,P)){
    L=aP.lower;U=aP.upper;
    if(mode>=0&&mode<5){yes=aP.linear(opt,max(1,a.g),mode,cpu()+.12)&&aP.candidate(out,a,opt,false);}
    else{for(int i=0;i<5;++i){Plan q;if(!aP.linear(opt,max(1,a.g),i,cpu()+.12)||!aP.candidate(q,a,opt))continue;
      if(!yes||q.value()>out.value()){yes=true;out=q;}
    }}
 }
}else yes=AffineLease::run(out,a,cpu()+.12);
const auto&use=yes?out:a;
for(int i=1;i<=n;++i)printf("%d%c",use.a[i]," \n"[i==n]);
fprintf(stderr,"LEASECASE %d %lld %lld %d %d %d\n",yes,L,U,AffineLease::duals,AffineLease::strict,AffineLease::shape);
}
'''
(p/'AffineLease-replay.cpp').write_text(r)
