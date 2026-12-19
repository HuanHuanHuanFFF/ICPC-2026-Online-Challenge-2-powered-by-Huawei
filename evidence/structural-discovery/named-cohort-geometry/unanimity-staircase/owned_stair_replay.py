"""Independent tiny audit: enumerate decreasing-subsequence maxima first, then recurrence by LAST removal.
Does not use NativeHull, its native calendar gate, or its frontier.price routine.
"""
from pathlib import Path
from hashlib import sha256
import sys,json
root=Path(__file__).resolve().parents[2];sys.path.insert(0,str(root));sys.path.insert(0,str(root/'after-0925'/'adjacent-gap-frontier'))
from owned_field import parse
from gap_language import source_seed
def bits(m):
 while m:
  b=m&-m;yield b.bit_length()-1;m-=b
def case(source,record):
 n,L0,B,O,p,q,Q,S,R,E,w,sha=parse(root/'field-owned'/'raw'/source['file']);assert sha==record['native_sha256'];pi=source_seed(w,E,O,p);tau=source['winner'];rk={u:t for t,u in enumerate(tau)};rx={u:t for t,u in enumerate(pi)};d={u:sum(1<<v for v in pi[:t+1]if rk[v]<=rk[u])for t,u in enumerate(pi)};out={}
 def rec(start,bound,I,MX):
  assert I not in out;out[I]=tuple(MX)
  for j in range(start,n):
   u=pi[j]
   if rk[u]<bound:rec(j+1,rk[u],I|d[u],MX+(u,))
 rec(0,n,0,());assert len(out)==record['ideal_upper_no_raw_dates'];ids=sorted(out,key=int.bit_count);full=(1<<n)-1;raw=[]
 for G in record['domains']:
  WW=w if G['domain']=='raw_native_dates_only'else [(max(a,min(rk[u],rx[u])),min(b,max(rk[u],rx[u])))for u,(a,b)in enumerate(w)]
  word=tuple(G['winner']);a,b,c=G['true_winner_tr'];H=Q+b;ac,ag,ar=500000*H,-500000*B,B*H;P={(0,-1):(1,0,0,0)};rows={};counts=0
  for I in ids[1:]:
   t=I.bit_count()-1
   for u in out[I]:
    if not WW[u][0]<=t<=WW[u][1]:continue
    J=I^(1<<u);C=(L0+sum(O[v]for v in bits(J)))*p[u]+q[u]*O[u];dp=[]
    for last in out[J] or (-1,):
     k=J,last
     if k not in P:continue
     z,cost,minC,maxC=P[k];g=0 if last<0 else S[last][u];r=0 if last<0 else R[last][u];e=ac*C+ag*g+ar*r;dp.append((z,cost+e,minC+C,maxC+C));rows.setdefault(k,[]).append(((I,u),e));counts+=1
    if dp:P[I,u]=sum(x[0]for x in dp),min(x[1]for x in dp),min(x[2]for x in dp),max(x[3]for x in dp)
  ends=[(full,u)for u in out[full] if (full,u)in P];count=sum(P[s][0]for s in ends);cmin=min(P[s][2]for s in ends);cmax=max(P[s][3]for s in ends);price=min(P[s][1] for s in ends);assert cmin==G['true_C_min'] and cmax==G['true_C_max'] and count==int(G['native_full_schedule_count'])
  assert price==ac*a+ag*b+ar*c and cmax<=B
  tail={s:0 for s in ends};arc={}
  for k in sorted(P,key=lambda x:-x[0].bit_count()):
   I,last=k
   for j,e in rows.get(k,()):
    if j not in tail:continue
    v=tail[j]+e;tail[k]=min(tail.get(k,v),v);ed=last,j[1]
    if last>=0:arc[ed]=min(arc.get(ed,P[k][1]+v),P[k][1]+v)
  assert tail[0,-1]==price and {e for e,z in arc.items()if z==price}==set(zip(word,word[1:]))
  pos={u:i for i,u in enumerate(word)};outs=[u for u in pi if not min(rx[u],rk[u])<=pos[u]<=max(rx[u],rk[u])]
  raw.append(dict(domain=G['domain'],number_of_replayed_witness_labels=n,native_word_count=str(count),exact_unscaled_tangent_price=price,conditional_directed_minimum_price_edges_equal_winner=True,outside_two_parent_coordinate_hulls=len(outs),previously_parent_fixed_seats_moved=sum(rx[u]==rk[u] for u in outs),maximum_overshoot_in_physical_slots=max([0]+[max(min(rx[u],rk[u])-pos[u],pos[u]-max(rx[u],rk[u])) for u in outs])))
 return dict(file=source['file'],canonical_independent_ext_antichains=len(out),cases=raw)
if __name__=='__main__':
 ss=json.loads((root/'after-0925/adjacent-gap-frontier/native-owned-gap.json').read_text());rr=json.loads((Path(__file__).resolve().parent/'native-owned-stairs.json').read_text());print(json.dumps([case(a,b)for a,b in zip(ss,rr)],indent=2))
