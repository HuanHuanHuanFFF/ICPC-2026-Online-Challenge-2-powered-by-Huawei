from pathlib import Path
import re
p=Path('src');a=(p/'AffineLease-live.cpp').read_text();i=a.index('int main(){')
a=a[:i]+(p/'macro_affine.inc').read_text()+a[i:]
needle='''Plan lease;if(AffineLease::run(lease,best,min(LIMIT-.45,cpu()+.033))){
#ifndef LEASE_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);'''
assert a.count(needle)==1
a=a.replace(needle,r'''Plan lease;if(MacroAffine::run(lease,best,min(LIMIT-.45,cpu()+.048))){
#ifndef MACRO_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);''')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"MACRO_AFFINE calls %d groups %d tested %d accepted %d legal %d changed %d exact %d len %d sites %d moved %d gain %.8f sec %.8f\n",
 MacroAffine::calls,MacroAffine::groups,MacroAffine::shots,MacroAffine::adopted,MacroAffine::checked,
 MacroAffine::changed,MacroAffine::exact,MacroAffine::maxLength,MacroAffine::maxSites,MacroAffine::shifts,MacroAffine::lift,MacroAffine::paid);''')
(p/'MacroAffine-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
i=b.index('vector<int> group(const Plan&a,const Cursor&C,int pass)');j=b.index('namespace MacroAffine {',i);b=b[:i]+'}\n'+b[j:]
(p/'MacroAffine-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,out;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
int k=Input::read(),len=Input::read(),mode=Input::read();bool ok=false;ll L=0,U=0;
if(k){
 vector<int> slots(k);for(int&q:slots)q=Input::read();
 AffineLease::Cursor C(a);auto raw=MacroAffine::extract(a,len,C);vector<MacroAffine::Slab> m;
 for(int q:slots)for(auto&p:raw)if(p.p==q){m.push_back(p);break;}
 MacroAffine::Lease x;int perm[MacroAffine::K];
 if(x.make(a,m)&&int(m.size())==k){L=x.h.lower;U=x.h.upper;
    if(mode<5){ok=x.h.linear(perm,max(1,a.g),mode,cpu()+.15)&&x.dispatch(out,a,perm,false);}
    else for(int i=0;i<5;++i){
       Plan q;if(x.h.linear(perm,max(1,a.g),i,cpu()+.12)&&x.dispatch(q,a,perm)&&(!ok||q.value()>out.value()))ok=true,out=q;
    }
 }
}else ok=MacroAffine::run(out,a,cpu()+.15);
const auto&q=ok?out:a;for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
fprintf(stderr,"MACROCASE %d %lld %lld %d %d %d\n",ok,L,U,MacroAffine::groups,MacroAffine::exact,MacroAffine::shifts);
}
'''
(p/'MacroAffine-replay.cpp').write_text(r)
