import hashlib,json,sys,tarfile
from pathlib import Path
p=Path(sys.argv[1]); h=lambda b:hashlib.sha256(b).hexdigest()
assert h(p.read_bytes())=='15715c1b9606c838362992143ec547bc051084550445187978d8de9792e6f4ea'
with tarfile.open(p,'r:gz') as t:q=json.load(t.extractfile('current-60311/CURRENT-CHECKED.json'))
W=[]; ids=[]
for w in q['iY_fixed_given_word_gates']:
    r=next(x['trace'] for x in w['fixed_arithmetic_replays'] if x['direction']=='reverse')
    assert len(r)==500 and {x[0] for x in r}==set(range(1,501)) and {x[1] for x in r}==set(range(1,501))
    t={row[1]:501-row[0] for row in r}
    binding=' '.join(str(x) for x in sorted(t,key=t.get))+'\n'
    assert h(binding.encode())==w['word_sha256']; ids.append(w['word_sha256']); W.append(t)
G={}
END={}
for x in range(1,501):
    a,b=sorted([w[x] for w in W])
    assert a in range(1,251) and b in range(251,501)
    G.setdefault(a,[]).append(x)
    assert a not in END or END[a]==b
    END[a]=b
assert set(G)==set(range(1,251)) and all(len(p)==2 for p in G.values()) and set(END.values())==set(range(251,501))
Bad=[{a for a,v in G.items() if w[max(v)]==a} for w in W]
assert Bad[0].isdisjoint(Bad[1]) and Bad[0]|Bad[1]==set(G)
K=q['independent_orig_stdout']['arc_count']+q['static_rescue']['i1_upper_bound_having_DAG_incoming_for_matching']
delta={k:len(set(range(1,k+1))^{a for a,r in END.items() if r>500-k}) for k in range(1,250)}
assert all(delta.values())
r1=[sorted(D0)[K] for D0 in Bad]
assert list(map(len,Bad))==[126,124] and r1==[227,240]
joint=sum(len(s) for s in Bad)-K
print(json.dumps(dict(word_sha=ids,partition_sizes=list(map(len,Bad)),pollution_bound=K,
 isolated_bad_groups_per_word=[len(D0)-K for D0 in Bad],never_later_than=r1,
 max_delay_of_earliest_across_two_using_count_only=K+1,
 total_isolated_bad_groups_lower=joint,at_least_one_word_at_least=(joint+1)//2,
 equal_margin_splits_tested=len(delta),max_candidate_full_block=500,
 smallest_symmetric_difference=min(delta.values()),
 equal_margin_min_all_at=[k for k,d in delta.items() if d==min(delta.values())],
 sources_pred_free=500-q['static_rescue']['i1_upper_bound_having_DAG_incoming_for_matching']),indent=2))
