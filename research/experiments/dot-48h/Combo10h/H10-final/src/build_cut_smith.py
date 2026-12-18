"""Use the exact minimum fee at a fixed prefix member set, not a matched-template lower bound."""
from pathlib import Path
import re
p=Path('src');a=(p/'ClosureBank-live.cpp').read_text()
law=(p/'smith_fence.inc').read_text()
i=law.index('bool run(double end,bool apply,bool windows)')
law=law[:i]+'}\n'
law=law.replace('bool init(double deadline){','bool init(double deadline,const Bits* S=nullptr,int cut=0){')
law=law.replace('''    for(int x:smith)bigO=max(bigO,V[x].o),bigP=max(bigP,V[x].p);
    sort(smith.begin(),smith.end(),[](int a,int b){''',r'''    for(int x:smith){
       bigO=max(bigO,V[x].o);bigP=max(bigP,V[x].p);
       l[x]=V[x].l;r[x]=V[x].r;
       if(S){if((*S)[x])r[x]=min(r[x],cut);else l[x]=max(l[x],cut+1);}
       if(l[x]>r[x])return false;
    }
    sort(smith.begin(),smith.end(),[&](int a,int b){
       if(S&&(*S)[a]!=(*S)[b])return bool((*S)[a]);''')
law=law.replace('if(anc[x][y]||V[y].r<V[x].l)need+=','if(S&&(*S)[x]!=(*S)[y])continue;\n          if(anc[x][y]||r[y]<l[x])need+=')
law=law.replace('l[x]=V[x].l;r[x]=V[x].r;for(int y:V[x].pre)arc(y,x);','for(int y:V[x].pre)arc(y,x);')
law=law.replace('int y=smith[j];ll d=','int y=smith[j];if(S&&(*S)[x]!=(*S)[y])continue;ll d=')
law=law.replace('V[y].r>=V[x].l','r[y]>=l[x]')
i=a.index('namespace ClosureBank {')
pen=r'''
namespace CutSmith {
int attempted,got,exact,directMiss,knownBound,skip,scoreLand;
struct Ratio{
 vector<int>w;
 Ratio(){
    w.resize(n);iota(w.begin(),w.end(),1);
    sort(w.begin(),w.end(),[](int x,int y){
       const ll a=ll(V[x].o)*V[y].p,b=ll(V[y].o)*V[x].p;return a==b?x<y:a<b;
    });
 }
 ll minAt(const bitset<N>& s)const{
    ll left=0,right=0,c=Cbase;
    for(size_t i=s._Find_first();i<=size_t(n);i=s._Find_next(i))right+=V[i].o;
    for(int x:w)if(s[x]){c+=left*V[x].p;left+=V[x].o;}
                 else{c+=right*V[x].p;right+=V[x].o;}
    return c;
 }
};
bool solve(Plan&out,const bitset<N>& s,int p,double stop){
 if(cpu()+.0009>=stop)return false;
 ++attempted;SmithFence::Law scope;
 if(!scope.init(stop,&s,p))return false;
 bool ok=false;double best=-1e90;
 for(int k=0;k<3&&cpu()+.00042<stop;++k){
    Plan v;if(!scope.edf(v,k,stop)||!AffineLease::validate(v))continue;
    bitset<N> pfx;for(int i=1;i<=p;++i)pfx.set(v.a[i]);
    if(pfx!=s)continue;
    if(v.value()>best){best=v.value();out=v;ok=true;}
 }
 if(ok){++got;exact+=scope.same;}
 return ok;
}
}
'''
a=a[:i]+law+'\n'+pen+a[i:]
a=a.replace('vector<pair<int,Bits>> seen;int spent[N]={};int use=0;double score=-1e90;', 'CutSmith::Ratio order;vector<pair<int,Bits>> seen;int spent[N]={};int use=0;double score=-1e90;')
orig='''    Plan w;
    if(!IdealInterleave::run(w,a,c.set,c.p,min(stop,cpu()+.0095)))continue;
    if(!AffineLease::validate(w)||prefix(w,c.p)!=c.set)continue;'''
assert a.count(orig)==1
a=a.replace(orig,r'''    const ll lower=order.minAt(c.set);++CutSmith::knownBound;
    if(lower>B){++CutSmith::skip;continue;}
    Plan w;
    bool raw=IdealInterleave::run(w,a,c.set,c.p,min(stop,cpu()+.0064));
    bool final=raw;
    if(cpu()+.0014<stop&&(!raw||B==lower)){
       Plan v;
       bool spill=CutSmith::solve(v,c.set,c.p,min(stop,cpu()+.0069));
       CutSmith::directMiss+=spill&&!raw;
#ifndef CUT_SMITH_HOLD
       if(spill&&(!raw||v.value()>w.value()+1.e-13)){w=v;final=true;++CutSmith::scoreLand;}
#endif
    }
    if(!final||!AffineLease::validate(w)||prefix(w,c.p)!=c.set)continue;''')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"CUT_SMITH lowerCalls %d shownImpossible %d attempted %d valid %d exact %d missingTwoTrack %d retained %d\n",
 CutSmith::knownBound,CutSmith::skip,CutSmith::attempted,CutSmith::got,CutSmith::exact,CutSmith::directMiss,CutSmith::scoreLand);''')
(p/'CutSmith-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
i=b.index('constexpr int WIDE=34;');j=b.index('bool validate(const Plan&q){',i);b=b[:i]+b[j:]
i=b.index('struct Problem {');j=b.index('namespace IdealInterleave {',i);b=b[:i]+'}\n'+b[j:]
(p/'CutSmith-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,out,q;
for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
int p=Input::read();bitset<N>s;for(int i=0;i<p;++i)s.set(Input::read());
CutSmith::Ratio check;
bool allowed=IdealInterleave::run(q,a,s,p,cpu()+.125);
bool yes=CutSmith::solve(out,s,p,cpu()+.22);
const auto&z=yes?out:a;
for(int i=1;i<=n;++i)printf("%d%c",z.a[i]," \n"[i==n]);
fprintf(stderr,"CUTSMITHCASE %d %d %d %lld %lld\n",yes,allowed,CutSmith::exact,check.minAt(s),B);
}
'''
(p/'CutSmith-replay.cpp').write_text(r)
