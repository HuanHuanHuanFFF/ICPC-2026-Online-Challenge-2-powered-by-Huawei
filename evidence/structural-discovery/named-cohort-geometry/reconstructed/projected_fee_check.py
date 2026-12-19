from itertools import permutations
from random import Random
from json import dumps
from ordered_blocks import OrderedBlocks
from ordered_check import direct_ok
from projected_fee import FeeGate,raw_full
def small_checks():
    r=Random(20261219);models=220;perm=queries=attain=stronger=nonexact=0;duals_beating_zero=0;witness=None;dcount=0
    for rep in range(models):
        n=4+rep%4;g=1+rep%min(3,n-1);a=list(range(n));r.shuffle(a);blocks=[[j] for j in sorted(r.sample(range(n),g))]
        if rep%7==0 and blocks[-1][-1]+1<n and blocks[-1][-1]+1 not in sum(blocks,[]):blocks[-1].append(blocks[-1][-1]+1)
        wid=[(r.randrange(i+1),r.randrange(i,n)) if rep%3 else (0,n-1) for i in range(n)]
        edges=[(i,j) for i in range(n) for j in range(i+1,n) if r.random()<.13]
        S=OrderedBlocks(wid,edges,blocks)
        if not S.valid:continue
        O=[r.randrange(5) for _ in range(n)];p=[r.randrange(1,6) for _ in range(n)];q=[r.randrange(1,4) for _ in range(n)];L0=r.randrange(1,6)
        gate=FeeGate(S,O,p,q,L0);zero=gate.solve();best=None;unconstrained=None;truth=set()
        for w in permutations(range(n)):
            perm+=1
            baseline=direct_ok(w,wid,edges,())
            if baseline is None:continue
            v=raw_full(w,O,p,q,L0);unconstrained=v if unconstrained is None else min(v,unconstrained)
            z=direct_ok(w,wid,edges,blocks)
            if z is not None:truth.add(z);best=v if best is None else min(v,best)
        assert best is not None and all(set(d)=={z[b]-S.T[b] for z in truth} for b,d in enumerate(gate.dom));dcount+=len(gate.dom)
        for t in range(4):
            alpha=[[r.randrange(7) for _ in range(g-1)] for _ in S.Ext] if t else None
            result=gate.solve(alpha)
            assert result["individual_minima"]<=result["lower"]<=best<=result["raw_witness_cost"];queries+=1
            if result["structural_exact_at_every_arrangement"]:assert result["lower"]==best
            if result["primal_equals_lower"]:assert result["lower"]==best
            attain+=result["lower"]==best;stronger+=result["lower"]>result["individual_minima"];nonexact+=result["lower"]<best
            if t and result['lower']>zero['lower']:duals_beating_zero+=1
        if witness is None and zero['individual_minima']<zero['lower'] and unconstrained<zero['lower'] and len({(O[v],p[v]) for v in S.Ext})>=2:
            witness=dict(n=n,w=wid,edges=edges,blocks=blocks,O=O,p=p,q=q,L0=L0,global_min=unconstrained,motif_true_min=best,
                         proposed_B=zero['lower']-1,zero_price_gate=zero)
    return dict(models=models,original_full_permutations=perm,exact_individual_domain_comparisons=dcount,nonnegative_price_queries=queries,
                lower_equals_true_restricted_min=attain,lower_strictly_below_truth=nonexact,
                coupled_lower_strictly_above_individual_minima=stronger,ad_hoc_nonzero_prices_strictly_above_zero=duals_beating_zero,
                first_heterogeneous_true_budget_rejection_over_independent=witness)

def planted():
    # Validate the original promise on an alternate, native legal placement.
    n=500;c=496;low=c//2;high=c-low;M=10000
    wts=[1]*low+[M]*high;B=[[0,1],[2,3]];O=[0,0,2,2]+wts;p=[1]*4+wts;q=[1]*n;L0=1
    win=[(0,n-1)]*n;target=win[:]
    target[:4]=[(170,180),(171,181),(292,302),(293,303)] # x_A=170..180, x_B=290..300.
    S=OrderedBlocks(target,[],B);gate=FeeGate(S,O,p,q,L0)
    assert gate.dom==[tuple(range(170,181)),tuple(range(290,301))]
    zero=gate.solve();pr=gate.solve([[2*(M-v)] for v in wts])
    ext=list(range(4,n));global_w=tuple(B[0]+ext+B[1]);original=raw_full(global_w,O,p,q,L0)
    assert direct_ok(global_w,win,[],B) is not None
    # Explicit primal: all 130 middle tasks are weight M, so their multipliers vanish.
    all_light=ext[:low];all_heavy=ext[low:];middle=all_heavy[:130]
    before=all_light[:170];after=all_light[170:]+all_heavy[130:]
    target_w=tuple(before+B[0]+middle+B[1]+after)
    assert direct_ok(target_w,target,[],B)==(170,302)
    real=raw_full(target_w,O,p,q,L0);budget=real-1
    assert original<=budget and zero['lower']<=budget<pr['lower']==real
    # Check analytic minimum for every one of 121 projected start combinations.
    for xa in gate.dom[0]:
        for xb in gate.dom[1]:
            h=xb-xa;mid=all_heavy[:h];w=tuple(all_light[:xa]+B[0]+mid+B[1]+all_light[xa:]+all_heavy[h:])
            assert direct_ok(w,target,[],B)==(xa,xb+2)
            assert raw_full(w,O,p,q,L0)==real+(130-h)*2*M
    return dict(n=n,c=c,actual_blocks=B,external_types={"O=p=1":low,"O=p=10000":high},
                target_x_ranges=[[170,180],[290,300]],geometric_start_pairs=121,
                B=budget,native_unconditional_witness=original,
                independent_identity_min_lower=zero["lower"],nested_identity_price_lower=pr["lower"],
                explicit_primal_with_heavy_middle=real,lower_improvement=pr["lower"]-zero["lower"],
                arbitrary_EDF_witness_at_dual_start=pr["raw_witness_cost"],
                scope="All 121 original geometric placements of the selected region fail B; other original placements satisfy B. This is a constructed proof, not ordinary-graph score evidence.")
def main():print(dumps({"scope":"new self-generated tests only","small":small_checks(),"synthetic_500":planted()},indent=2))
if __name__=="__main__":main()
