#!/usr/bin/env python3
"""Verify only the explicitly listed mathematical witnesses; no solver or search."""
import json
from pathlib import Path

if not __debug__:
    raise RuntimeError("asserts required")
cases=json.loads(Path(__file__).with_name("witnesses.json").read_text())

def supersucc(w):
    z="^"+w+"$"
    return dict(zip(z,z[1:]+z[:1]))

def relative(start,w):
    inv={v:k for k,v in supersucc(start).items()}
    return {k:inv[v] for k,v in supersucc(w).items()}

def cycles(p):
    unseen=set(p); result=[]
    while unseen:
        x=min(unseen); u=x; got=[]
        while u in unseen:
            got.append(u); unseen.remove(u); u=p[u]
        assert u==x
        result.append(got)
    return result

def bounds(p,q):
    cs=cycles(relative(p,q))
    nz=[len(c) for c in cs if len(c)>1]
    b=sum(nz); o=sum(i%2 for i in nz)
    assert (b-o)%2==0
    return b,(b-o)//2,cs

def audit_word(f,w):
    n=len(f["labels"])
    assert sorted(w)==sorted(f["labels"]) and len(set(w))==n<=500
    O={x:f.get("O",{}).get(x,0) for x in w}
    d=1;cost=0  # p_i=q_i=L0=1 in every witness.
    for x in w:
        cost+=d+O[x]; d+=O[x]
    assert cost==n+sum(O.values())+sum(O[x]*(n-i-1) for i,x in enumerate(w))
    window_valid=all((a:=f.get("windows",{}).get(x,[1,n]))[0]<=j<=a[1] for j,x in enumerate(w,1))
    win=window_valid and cost<=f["B"]
    G=sum((a+b in f.get("reward_one_edges",[])) for a,b in zip(w,w[1:]))
    return dict(fee=cost,window_valid=window_valid,budget_valid=cost<=f["B"],legal=win,G=G)

def audit_given_path(f,row):
    ww=row["words"]; assert len(ww)==len(set(ww))==len(row["cuts"])+1
    p,q=ww[0],ww[-1]; rr=[audit_word(f,w) for w in ww]; assert all(z["legal"] for z in rr)
    b,L,dc=bounds(p,q); t=len(ww)-1
    assert (b,L)==(row["b"],row["L"])
    ep,eQ=supersucc(p),supersucc(q); common={x for x in ep if ep[x]==eQ[x]};h=set()
    odd_moves=[]; current=relative(p,p)
    for u,v,(a,beta,c) in zip(ww[:-1],ww[1:],row["cuts"],strict=True):
        assert 0<=a<beta<c<=len(p) and v==u[:a]+u[beta:c]+u[a:beta]+u[c:]
        pu,pv=supersucc(u),supersucc(v)
        change={x for x in pu if pu[x]!=pv[x]}
        assert len(change)==3
        h|=change&common
        other=relative(p,v)
        odd_change=sum(len(x)%2 for x in cycles(other))-sum(len(x)%2 for x in cycles(current))
        new_fixed=sum(current[x]!=x and other[x]==x for x in current)
        assert odd_change in (-2,0,2) and new_fixed<={-2:0,0:1,2:3}[odd_change]
        odd_moves.append([odd_change,new_fixed]);current=other
    assert len(h)==row["h"] and len(h)<=3*(t-L)//2
    return dict(b_plus=b,L=L,steps=t,endpoint_cycles=dc,broken_common_tails=sorted(h),
                odd_changes_and_new_fixed=odd_moves,fees=[z["fee"] for z in rr])

out={}
for name,f in cases.items():
    z={}
    fixed=f.get("fixed_words",{})
    if fixed:
        all_checked={}
        for w,expect in fixed.items():
            z0=audit_word(f,w);assert [z0["fee"],z0["legal"]]==expect
            all_checked[w]=z0
        z["fixed_rejudge"]=all_checked
    if "X" in f:
        X,Y,Z=(f[b] for b in "XYZ");start=X+Y+Z;end=Z+Y+X
        assert start in fixed and end in fixed and bounds(start,end)[:2]==(4,2)
        assert all_checked[start]["legal"] and all_checked[end]["legal"]
        all_mid=[Y+X+Z,Y+Z+X,X+Z+Y,Z+X+Y]
        assert len(set(all_mid + [start,end])) == 6
        assert set(all_mid).issubset(fixed)
        if len(start)==3:
            assert len(fixed)==6  # explicitly supplied all 3! words, no generation.
        O=lambda w:sum(f["O"][x] for x in w)
        D=lambda a,b:O(b)*len(a)-O(a)*len(b) # every p_i=1
        C=all_checked[start]["fee"]
        fees=[C+D(X,Y),C+D(X,Y)+D(X,Z),C+D(Y,Z),C+D(Y,Z)+D(X,Z)]
        assert fees==[all_checked[w]["fee"] for w in all_mid]
        assert fees[0]+fees[3]==fees[1]+fees[2]==C+all_checked[end]["fee"]
        yn=[all_checked[w]["window_valid"] for w in all_mid]
        assert yn==[f["allowed_Y_first_last"][0]]*2+[f["allowed_Y_first_last"][1]]*2
        m=min(v for v,ok in zip(fees,yn) if ok)
        z["two_step_required_budget"]=max(m,C,all_checked[end]["fee"]);assert z["two_step_required_budget"]==f["B_2"]
        assert not any(all_checked[w]["legal"] for w in all_mid)
    if "forbidden_first_cycles" in f:
        p=f["declared_paths"][0]["words"][0];q=f["declared_paths"][0]["words"][-1]
        cc=f["forbidden_first_cycles"]
        actual=relative(p,q);sup={x for x,y in actual.items() if x!=y}
        assert {a:b for c in cc for a,b in zip(c,c[1:]+c[:1])}=={x:actual[x] for x in sup}
        originals=supersucc(p); lens=[]
        for cyc in cc:
            after=originals.copy()
            for a,b in zip(cyc,cyc[1:]+cyc[:1]):after[a]=originals[b]
            sizes=sorted(map(len,cycles(after)));assert len(sizes)==3;lens.append(sizes)
        z["isolated_first_cycle_sizes"]=lens
    if "given_target" in f:
        a,b,q=(f[k] for k in ("given_parent_A","given_parent_B","given_target"))
        edges=lambda w:set(zip(w,w[1:]))
        assert not edges(q)-(edges(a)|edges(b))
        scores=[audit_word(f,w) for w in (a,b,q)];assert len({v["fee"] for v in scores})==1
        assert [o["G"] for o in scores]==[2,2,4]
        z["target_union_new_edges"]=0;z["A_B_T_adjacency_reward"]=[2,2,4]
    z["declared_path_checks"]=[audit_given_path(f,row) for row in f.get("declared_paths",[])]
    out[name]=z
print(json.dumps(out,ensure_ascii=False,indent=2,sort_keys=True))
