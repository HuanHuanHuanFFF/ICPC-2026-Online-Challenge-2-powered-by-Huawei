#!/usr/bin/env python3
"""Exact arithmetic for the explicitly specified 2- and 3-move fixtures.

No production solver, generated-instance search, clock run or network access.
Print the result as JSON to compare with witnesses.json.
"""
from fractions import Fraction
from itertools import permutations, product
import json


def move(p, cycles):
    """Each tuple gives a fixed cycle of zero-based slots; sends i to its successor."""
    out = list(p)
    for cycle in cycles:
        for i, j in zip(cycle, cycle[1:]+cycle[:1]):
            out[j] = p[i]
    return "".join(out)


def make(base, types, budget, *, predecessors=(), risk=(), adjacency=()):
    o_p = {x: tuple(op) for x, op in zip(base, types, strict=True)}
    risk = dict(risk)
    adjacency = dict(adjacency)

    def check(p):
        assert sorted(p) == sorted(base)
        n = len(p)
        original = " ".join(p)
        r = {x:i for i,x in enumerate(p)}
        # L=1, each task q_i=1 and Q_i=1, all original windows [1,n].
        forward, length = 0, 1
        for x in p:
            o, price = o_p[x]
            forward += length*price+o
            length += o
        const = sum(sum(o_p[x]) for x in p)
        by_pairs = const + sum(o_p[x][0]*o_p[y][1]
                               for i,x in enumerate(p) for y in p[i+1:])
        assert by_pairs == forward
        suffix = 0
        by_suffix = 0
        for x in p[::-1]:
            o,price = o_p[x]
            by_suffix += o*(1+suffix)
            suffix += price
        assert by_suffix+suffix == forward
        g=sum(adjacency.get(x+y,0) for x,y in zip(p,p[1:]))
        rm=sum(risk.get(x+y,0) for x,y in zip(p,p[1:]))
        dag=all(r[x]<r[y] for x,y in predecessors)
        exponent = Fraction(by_pairs,budget) + Fraction(rm,500000)
        score_factor = 100*Fraction(n+g,n+100*(n-1))
        return dict(order=original,cost=forward,budget_ok=forward<=budget,
                    geometry_ok=dag,legal=dag and forward<=budget,
                    quality=n+g,risk_milli=rm,exp_penalty=str(exponent),
                    score_multiplier=str(score_factor))

    return check


def report(name, base, types, budget, moves, *, commute=True, **kwargs):
    score=make(base,types,budget,**kwargs)
    costs = {}
    for bits in product(range(2),repeat=len(moves)):
        enabled=[m for bit,m in zip(bits,moves,strict=True) if bit]
        x=y=base
        for m in enabled:
            x=move(x,m)
        for m in reversed(enabled):
            y=move(y,m)
        key="".join(map(str,bits))
        costs[key]=score(x)
        if commute:
            assert x==y
        elif len(enabled) > 1:
            assert x!=y
            costs[key+"_reverse"]=score(y)
    orders=[]
    for order in permutations(range(len(moves))):
        p=base
        rows=[score(p)]
        for k in order:
            p=move(p,moves[k]);rows.append(score(p))
        needed=max(row["cost"] for row in rows) if all(row["geometry_ok"] for row in rows) else None
        orders.append(dict(step_order=[k+1 for k in order], costs=[r["cost"] for r in rows],
                           geometry=[r["geometry_ok"] for r in rows],min_budget=needed,
                           legal=needed is not None and needed<=budget))
    need=[o["min_budget"] for o in orders if o["min_budget"] is not None]
    best=min(need) if need else None
    if commute:
        # Closed forms from the note; confirm against these 2/6 known orderings.
        inf=float("inf")
        z={k:r["cost"] if r["geometry_ok"] else inf for k,r in costs.items()}
        if len(moves)==2:
            m=max(z["00"],z["11"],min(z["10"],z["01"]))
        else:
            m=max(z["000"],z["111"],min(max(z[a],min(z[b],z[c]))
                for a,b,c in [("110","100","010"),("101","100","001"),("011","010","001")]))
        assert best==(None if m==inf else m)
    return dict(name=name,budget=budget,Q_per_task=1,L=1,q_per_task=1,
                slots_1_based={str(i+1):[[k+1 for k in cyc] for cyc in m]
                                for i,m in enumerate(moves)},
                output_length_and_price={x:list(op) for x,op in zip(base,types,strict=True)},
                precedence=kwargs.get("predecessors",()),
                adjacency=kwargs.get("adjacency",()),risk_milli=kwargs.get("risk",()),
                corners=costs,order_paths=orders,minimum_budget_any_fixed_order=best)


def det(u,v):
    return u[0]*v[1]-u[1]*v[0]


def main():
    t12=((0,1),)
    t34=((2,3),)
    t13=((0,2),)
    t24=((1,3),)
    t23=((1,2),)
    examples=[]
    ex=report("adjacent_intervals_one_budget_order","ABCD",[(0,1),(1,1),(1,1),(0,1)],
              9,[t12,t34])
    c=ex["corners"]
    assert [c[k]["cost"] for k in ("00","10","01","11")]==[9,10,8,9]
    assert [c[k]["legal"] for k in ("00","10","01","11")]==[True,False,True,True]
    examples.append(ex)

    ex=report("adjacent_intervals_positive_junction_only","ABCD",[(0,1)]*4,
              4,[t12,t34],adjacency=(("AD",100),))
    c=ex["corners"]
    assert [c[k]["quality"] for k in ("00","10","01","11")]==[4,4,4,104]
    assert {x["exp_penalty"] for x in c.values()}=={"1"}
    assert all(x["legal"] for x in c.values())
    examples.append(ex)

    ex=report("crossed_disjoint_swaps_geometry_both_fail","ABCD",[(0,1)]*4,
              4,[t13,t24],predecessors=(("A","B"),("C","D")))
    c=ex["corners"]
    assert [c[k]["legal"] for k in ("00","10","01","11")]==[True,False,False,True]
    assert all(row["budget_ok"] for row in c.values())
    examples.append(ex)

    ex=report("one_budget_block_and_one_geometry_block","ABCD",[(2,1),(0,1),(0,1),(2,1)],
              14,[t13,t24],predecessors=(("A","B"),))
    c=ex["corners"]
    assert [c[k]["cost"] for k in ("00","10","01","11")]==[14,10,18,14]
    assert [c[k]["geometry_ok"] for k in ("00","10","01","11")]==[True,False,True,True]
    assert not any(p["legal"] for p in ex["order_paths"])
    assert ex["minimum_budget_any_fixed_order"]==18
    examples.append(ex)

    ex=report("crossed_disjoint_swaps_one_fixed_exclusive_gap","AEBCD",
              [(1,3),(2,1),(0,1),(0,1),(1,6)],41,[((0,3),),((2,4),)])
    c=ex["corners"]
    assert [c[k]["cost"] for k in ("00","10","01","11")]==[41,42,43,41]
    assert all(row["geometry_ok"] for row in c.values())
    assert [c[k]["legal"] for k in ("00","10","01","11")]==[True,False,False,True]
    examples.append(ex)

    ex=report("same_interval_distinct_rotations_both_fail","ABCD",[(0,1),(0,1),(1,1),(0,1)],
              6,[((0,3,2,1),),((0,2),(1,3))])
    c=ex["corners"]
    assert [c[k]["cost"] for k in ("00","10","01","11")]==[6,7,8,5]
    assert [c[k]["legal"] for k in ("00","10","01","11")]==[True,False,False,True]
    assert c["11"]["order"]!="A B C D"
    examples.append(ex)

    ex=report("noncommuting_distinct_ends_exact_positive_tie","ABC",[(0,1),(1,1),(1,1)],
              1000,[t12,t23],commute=False,risk=(("AB",500),))
    c=ex["corners"]
    assert [c[k]["cost"] for k in ("00","10","01","11","11_reverse")]==[6,7,6,8,7]
    assert c["11"]["order"]=="B C A" and c["11_reverse"]["order"]=="C A B"
    assert c["11"]["risk_milli"]==0 and c["11_reverse"]["risk_milli"]==500
    assert c["11"]["exp_penalty"]==c["11_reverse"]["exp_penalty"]=="1/125"
    assert c["11"]["score_multiplier"]==c["11_reverse"]["score_multiplier"]=="300/203"
    assert all(row["legal"] for row in c.values())
    examples.append(ex)

    ex=report("noncommuting_both_first_steps_legal_one_end_illegal","ABC",
              [(0,1),(1,1),(1,1)],7,[t12,t23],commute=False)
    c=ex["corners"]
    assert [c[k]["legal"] for k in ("00","10","01","11","11_reverse")]==[True,True,True,False,True]
    examples.append(ex)

    ex=report("three_disjoint_crossed_swaps_sharp_slack4","ABCXEYFZ",
              [(0,2),(0,1),(0,1),(1,3),(12,1),(5,3),(14,1),(4,2)],176,
              [((0,3),),((1,5),),((2,7),)])
    c=ex["corners"]; weights={k:row["cost"] for k,row in c.items()}
    assert weights=={"000":172,"001":176,"010":176,"011":177,
                     "100":176,"101":177,"110":177,"111":175}
    assert all(row["geometry_ok"] for row in c.values())
    u,v,w=(1,1),(5,2),(4,1)
    assert [det(u,v),det(u,w),det(v,w)]==[-3,-3,-3]
    assert weights["111"]==weights["110"]+weights["101"]+weights["011"]-weights["100"]-weights["010"]-weights["001"]+weights["000"]
    examples.append(ex)

    result=dict(scope="Specified moves only, not a solver run. Every fee checked by 3 exact integer forms. A positive legal score is the recorded rational multiplier times exp(-exp_penalty); ignore those algebraic fields on illegal rows.",
                examples=examples)
    print(json.dumps(result,indent=2,sort_keys=True))

if __name__=="__main__":
    main()
