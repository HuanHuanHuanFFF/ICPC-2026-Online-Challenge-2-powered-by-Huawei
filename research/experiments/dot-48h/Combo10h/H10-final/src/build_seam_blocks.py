"""Multi-scale exact cost and adjacency interactions of simultaneous block corridors."""
from pathlib import Path
import re
p=Path('src');a=(p/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end)')
a=a[:i]+(p/'seam_blocks.inc').read_text()+'\n'+a[i:]
q=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(q)==1
a=a.replace(q,r''' static bool paired=false;
 if(!paired&&progress>.60&&n>=31&&end-now>.29){
    paired=true;Plan q;bool got=SeamBlocks::run(q,best,min(end-.14,now+.107));
#ifndef SEAM_BLOCKS_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++SeamBlocks::taken;reset();
       for(int k=0;k<=n;++k)oldW[cur.a[k]]=W[cur.a[k]][cur.a[k+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+q)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"SEAM_BLOCKS start %d raw %lld links %lld finish %d wins %d adoption %d twoBad %d loan %d size %d moved %d gain %.9f time %.8f\n",
 SeamBlocks::polls,SeamBlocks::tried,SeamBlocks::links,SeamBlocks::finished,SeamBlocks::winners,SeamBlocks::taken,
 SeamBlocks::proofPairs,SeamBlocks::overPair,SeamBlocks::peak,SeamBlocks::moved,SeamBlocks::gain,SeamBlocks::paid);''')
(p/'SeamBlocks-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'SeamBlocks-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,q;
 for(int i=1;i<=n;++i){int x=Input::read();a.a[i]=x?x:i;}
 a.assess();bool ok=SeamBlocks::run(q,a,cpu()+.22);if(!ok)q=a;
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
 fprintf(stderr,"SEAMBLOCKCASE %d %lld %lld %d %d %d %d %d %.9f %.8f\n",ok,SeamBlocks::tried,SeamBlocks::links,SeamBlocks::proofPairs,
   SeamBlocks::overPair,SeamBlocks::peak,SeamBlocks::moved,SeamBlocks::winners,SeamBlocks::gain,SeamBlocks::paid);
}
'''
(p/'SeamBlocks-replay.cpp').write_text(r)
