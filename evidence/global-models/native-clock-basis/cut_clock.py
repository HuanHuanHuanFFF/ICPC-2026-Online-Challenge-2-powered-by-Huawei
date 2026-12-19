"""Reduce the existing exact ordered-word implication closure to unforced nodes;
one min cut optimizes chosen real separable clock prices, optional prescribed rank."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[2]));from ordered_blocks import OrderedBlocks,integer_cut
class ClockCut:
 def __init__(self,W,E,blocks,ledger,offset):
  K=self.K=OrderedBlocks(W,E,blocks);self.ok=K.valid;self.off=offset;self.blocks=blocks
  if not self.ok:return
  c=K.c;g=K.g;self.base=sum(0 for x in ())
  # Maximize minus exact native conditional T. Block b begins at K.T[b]+x.
  a=[[-sum(ledger[u][K.T[b]+x+h]for h,u in enumerate(words)if u in ledger)for x in range(c+1)]for b,words in enumerate(blocks)]
  weights={K.node(i,b+1):row[i]-row[i+1]for b,row in enumerate(a)for i in range(c)}
  forced=K.forced;forbid=K.forbidden;self.free=free=sorted(set(range(len(K.G)))-forced-forbid);self.at=at={v:j+2 for j,v in enumerate(free)}
  self.base=sum(row[-1]for row in a)+sum(z for v,z in weights.items()if v in forced)+sum(max(0,weights[v])for v in free)
  self.M=M=1+sum(abs(weights[v])for v in free);ed=[(at[v],at[w],M)for v in free for w in K.G[v]if w in at]
  for v in free:
   k=weights[v]
   if k>0:ed.append((0,at[v],k))
   if k<0:ed.append((at[v],1,-k))
  self.ed=ed
 def solve(self,ib=None,start=None):
  K=self.K
  if not self.ok:return None
  ed=list(self.ed);forced1=[];forced0=[]
  if ib is not None:
   x=start-K.T[ib];c=K.c
   if not 0<=x<=c:return None
   forced1=[K.node(x,ib+1)];forced0=[K.node(x-1,ib+1)]
   for p in forced1:
    if p in K.forbidden:return None
    if p in self.at:ed.append((0,self.at[p],self.M))
   for p in forced0:
    if p in K.forced:return None
    if p in self.at:ed.append((self.at[p],1,self.M))
  f,S=integer_cut(2+len(self.free),ed)
  if f>=self.M:return None
  yes=K.forced|{v for v,k in self.at.items()if k in S};assert all(all(w in yes for w in K.G[v])for v in yes);assert set(forced1)<=yes and not set(forced0)&yes
  loc=K.from_closed(yes);assert K.accepts(loc);pi=K.witness(loc);assert pi is not None
  return self.off-self.base+f,loc,pi
