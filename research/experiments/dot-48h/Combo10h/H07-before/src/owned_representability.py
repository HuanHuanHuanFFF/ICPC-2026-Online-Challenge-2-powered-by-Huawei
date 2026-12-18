"""Representability bounds of fixed-slot / fixed-dimer families on held owned endpoints.
No online data; target words are used here for diagnostic counting only.
"""
from pathlib import Path
import json,sys,hashlib,statistics,itertools
sys.path.insert(0,'bench_evidence')
from judge import Instance
base=Path('batches/owned-teachers-resumed')
p=Path('evidence/owned-representability-v3');p.mkdir(exist_ok=True)
source=json.loads(Path('bench_evidence/freeze2.json').read_text());idx={x['file']:i for i,x in enumerate(source)}
known={}
for k in map(json.loads,(base/'runs.jsonl').read_text().splitlines()):
 name=k['input']['file']
 if name not in known or k['teacher_score']>known[name]['teacher_score']:known[name]=k
def parse(p):return list(map(int,p.read_bytes().split()))
def physical(a):return ' '.join(map(str,a)).encode()
all_rows=[]
for name,row in sorted(known.items()):
 if row['own_teacher_delta']<=1.e-10:continue
 i=idx[name]; graph=Path('bench_evidence/frozen2')/name;assert hashlib.sha256(graph.read_bytes()).hexdigest()==row['input']['sha256'];I=Instance(graph)
 A=parse(base/f'{i}.root');T=parse(base/f'{i}-{row["teacher_limit"]}.teacher')
 old=I.judge(physical(A));finish=I.judge(physical(T));assert old['valid']and finish['valid']and finish['score']>old['score']
 n=len(A);tar={x:j for j,x in enumerate(T)};ori={x:j for j,x in enumerate(A)};disp=sum(x!=y for x,y in zip(A,T))
 dx=[0]*(n+1);cycles=[];used=set()
 for i in range(n):
    if i in used:continue
    j=i;c=[]
    while j not in used:used.add(j);c.append(j);j=tar[A[j]]
    assert j==i
    if len(c)>1:cycles.append(c)
 for i in range(n):
    if tar[A[i]]!=i:
       l,r=sorted((i,tar[A[i]]));dx[l]+=1;dx[r+1]-=1
 peak=full_width=cur=0
 for t0,c in enumerate(dx[:-1]):
    cur+=c;peak=max(peak,cur);full_width=max(full_width,cur+(A[t0]==T[t0]))
 ref_width=max(sum(min(i,tar[x])<=r<=max(i,tar[x]) for i,x in enumerate(A))for r in range(n))
 assert full_width==ref_width,(name,full_width,ref_width)
 lens=[0]*n
 for t0,x in enumerate(A):lens[t0]=abs(t0-tar[x])
 from bisect import bisect_left
 lis=[]
 for x in A:
    pos=tar[x];k0=bisect_left(lis,pos)
    if k0==len(lis):lis.append(pos)
    else:lis[k0]=pos
 # Maximum number (minimum number broken for a fixed parity tiling). For the reversible
 # case require only consecutive paired tasks at correct parity, plus same frozen ends.
 dimer=[]
 for off in range(2):
    size=(n-off)//2;direct=flip=0
    for j in range(off,off+2*size,2):
       u,v=tar[A[j]],tar[A[j+1]]
       if abs(u-v)==1 and (min(u,v)-off)%2==0 and off<=min(u,v)<off+2*size:
          flip+=1;direct+=u<v
    ends=all(A[j]==T[j]for j in (*range(off),*range(off+size*2,n)))
    dimer.append({'off':off,'groups':size,'must_break_ordered':size-direct,'must_break_reversible':size-flip,
                  'fixed_ends_match':ends,'ordered_possible':ends and size==direct,'reversible_possible':ends and size==flip})
 book=[c for c in cycles if len(c)<=10];best=old['score'];reached=records=single=gates=0;what=0
 for k in (1,2):
    for c in itertools.combinations(book,k):
       positions=[i for q in c for i in q]
       if len(positions)>10:continue
       full=A[:]
       for j in positions:full[j]=T[j]
       r=I.judge(physical(full));gates+=1
       if not r['valid']:continue
       reached+=1
       if r['score']>old['score']+1.e-10:
          single+=k==1;records+=1
          if r['score']>best:best=r['score'];what=len(positions)
 # Greedy segmentation is exact for the maximum count of disjoint adjacent pairs that
 # are still adjacent ignoring orientation anywhere in T. This relaxes both aligned slots and fixed ends.
 maxdom=0;i=0
 while i+1<n:
    if abs(tar[A[i]]-tar[A[i+1]])==1:maxdom+=1;i+=2
    else:i+=1
 z=dict(name=name,n=n,delta=finish['score']-old['score'],changed=disp,peak_active=peak,
        support_width_with_fixed=full_width,max_displacement=max(lens),driver_move_lb=n-len(lis),dimer=dimer,relaxed_max_pairs=maxdom,lengths=sorted(map(len,cycles)),
        closed_tiny_tried=gates,valid=reached,improved=records,single=single,which_size=what,closed_tiny_gain=best-old['score'])
 all_rows.append(z)
f=lambda key:statistics.median(a[key]for a in all_rows)
z=dict(corpus=len(all_rows),changed_median=f('changed'),peak_active_median=f('peak_active'),full_width_median=f('support_width_with_fixed'),max_displacement_median=f('max_displacement'),driver_move_lb_median=f('driver_move_lb'),
       aligned_ordered_representable=sum(any(q['ordered_possible']for q in a['dimer'])for a in all_rows),
       aligned_reversible_representable=sum(any(q['reversible_possible']for q in a['dimer'])for a in all_rows),
       best_required_dimer_break_median=statistics.median(min(q['must_break_reversible']for q in a['dimer'])for a in all_rows),
       relaxed_pair_retained_median=statistics.median(a['relaxed_max_pairs']/(a['n']//2)for a in all_rows),
       full_parent_slot_width_le11=sum(a['support_width_with_fixed']<=11 for a in all_rows),
       genuine_small_oracle_union_candidates=sum(a['closed_tiny_tried']for a in all_rows),
       legal_small_oracle_unions=sum(a['valid']for a in all_rows),winning_small_oracle_unions=sum(a['improved']for a in all_rows),
       graphs_with_winner=sum(a['improved']>0 for a in all_rows),graphs_with_single_winner=sum(a['single']>0 for a in all_rows),
       captures=max(a['closed_tiny_gain']/a['delta']for a in all_rows),
       explain="For any complete target respecting original equal tiling (even if every dimer may reverse) invariance requires each actual pair remain adjacent at the correct parity and freezing exterior endpoints. These are representation results, not a local basin or global score bound.")
(p/'summary.json').write_text(json.dumps(z,indent=2)+'\n');(p/'details.jsonl').write_text('\n'.join(map(json.dumps,all_rows))+'\n');print(json.dumps(z))
