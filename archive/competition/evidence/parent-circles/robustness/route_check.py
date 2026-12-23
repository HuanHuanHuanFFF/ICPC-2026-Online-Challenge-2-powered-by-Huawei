"""Native fees and ranks for a fixed common detour and the single-tail perturbations."""
from collections import Counter
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import json
import sys

from triples import RAW, ROOT, BASE, K, O, P, U, outcome, pair_delta
from regions import inputs, materialize

OTHER = ROOT.parent/"structural-discovery"/"scripts"
assert sha256((OTHER/"judge.py").read_bytes()).hexdigest()=="90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3"
sys.path.insert(0,str(OTHER))
from judge import Instance


def ranks(word):
    rows = [0]*(len(word)+1)
    mask = 0
    for x in reversed(word):
        rows[x] = mask
        mask |= 1 << x
    return rows


def distance(a,b):
    pivots = {}
    for x,y in zip(a,b,strict=True):
        v=x^y
        while v:
            j=v.bit_length()
            if j not in pivots:
                pivots[j]=v
                break
            v ^= pivots[j]
    return len(pivots)


def charge(judge,w):
    result=judge.judge(" ".join(map(str,w)).encode("ascii"))
    assert result.get("cost") is not None
    return result["cost"]-judge.B


def singles(judge):
    hist, viable = Counter(), []
    for i,old in enumerate(BASE):
        fixed=BASE[:i]+BASE[i+1:]
        for x in old:
            modified=(x,500)
            loops,gap=outcome(fixed+[modified])
            if loops!=1:
                hist[f"rings_{loops}"] += 1
            elif gap>0:
                hist["over"] += 1
            else:
                hist["legal"] += 1
                direct=materialize(fixed+[modified])
                assert charge(judge,direct)==gap
                candidates=[e for e in fixed if pair_delta(e,modified) is not None
                            and pair_delta(e,modified)<=0]
                assert candidates
                test=candidates[0]
                cost=charge(judge,materialize([test,modified]))
                assert cost==pair_delta(test,modified)
                viable.append([i+1,x,gap,test,cost])
    return {"hist":hist,"witnesses":viable}


def detour(edges,offset):
    word=list(range(251,251+offset))+list(range(1,251))+list(range(251+offset,501))
    to=dict(zip([0]+word,word+[0]))
    for a,b in edges:
        to[a],to[b]=to[b],to[a]
    word=[]
    v=to[0]
    while v:
        word.append(v)
        v=to[v]
    return word if len(word)==500 else None


def routes(judge):
    old = list(range(1,501))
    start = ranks(old)
    simple = [251]+old[:250]+old[251:]
    assert charge(judge,simple)==-1427392 and distance(start,ranks(simple))==2
    records=[]
    for label,changed,normal,bounds in inputs():
        fixed=sum(normal,[])
        endpoint=materialize(changed+fixed)
        cost=charge(judge,endpoint)
        goal=ranks(endpoint)
        assert distance(start,goal)==250 and cost<0
        report={"label":label,"endpoint_delta":cost}
        if label[1][0]==114:
            cut=normal[0]+normal[2]+normal[3]+changed[2:4]
            w=materialize(cut)
            d=charge(judge,w)
            assert d==-295804 and len(cut)==238
            assert distance(start,ranks(w))==238 and distance(goal,ranks(w))==12
            report["interior"]={"delta":d,"rank_parts":[238,12]}
        else:
            assert distance(ranks(simple),goal)==250
            allowed=[]
            for ell in range(1,250,2):
                if ell in bounds:
                    continue
                parts=[e for e in fixed if e[0]!=ell]+changed[:3]
                first,last=detour([],ell),detour(parts,ell)
                if first and last and max(charge(judge,first),charge(judge,last))<=0:
                    allowed.append(ell)
                if ell==123:
                    report["old_detour_last"]=charge(judge,last)
                    assert report["old_detour_last"]>0
            assert 99 in allowed
            report["both_detour_ends"]=allowed
            held=next(e for e in fixed if e[0]>99)
            normal_path=[e for e in fixed if e[0]!=99 and e!=held]
            order=(0,3,1,2) if label[0]==6 else (0,1,2,3)
            extra=changed[:3]+[held]
            stage=normal_path+[extra[j] for j in order]
            assert len(stage)==248
            prev=start
            expense=[]
            for i in range(0,249,2):
                w=detour(stage[:i],99)
                assert w
                charge0=charge(judge,w)
                assert charge0<=0
                nxt=ranks(w)
                assert distance(prev,nxt)==2
                expense.append(charge0)
                prev=nxt
            assert distance(prev,goal)==2 and len(expense)==125
            report.update(held=held,order=order,first_delta=expense[0],
                          last_delta=expense[-1],maximum_delta=max(expense),rank_two_steps=126)
        records.append(report)
    return records


def universal(judge):
    # One old word and one explicit three-cut word for each labelled pair.
    old=list(range(1,501))
    start=ranks(old)
    failed=[y for y in range(2,501) if O[y] and (y==500 or O[y+1])]
    assert failed==[249]
    tally=Counter()
    for y in range(2,501):
        if y==249:
            continue
        v=y if not O[y] else y+1
        assert not O[v]
        for x in range(y-1):
            change=-P[v]*(U[v-1]-U[x])
            assert change<=0
            tally["pairs"]+=1
            tally["ties"]+=change==0
            if x in (0,y-2):
                word=old[:x]+[v]+old[x:v-1]+old[v:]
                assert charge(judge,word)==change and distance(start,ranks(word))==2
                tally["judged_boundary_pairs"]+=1
    def length(a):
        active=set(range(len(a)))
        count=0
        while active:
            x=next(iter(active))
            count+=1
            while x in active:
                active.remove(x)
                x=a[x]
        return len(a)-count
    for tri in ((1,2,0,3),(2,0,1,3)):
        for match in ((1,0,2,3),(1,0,3,2)):
            relative=[tri.index(match[i]) for i in range(4)]
            assert length(relative)==length(match)
            tally["local_rank_cases"]+=1
    return tally


def run():
    with TemporaryDirectory(dir=Path(__file__).resolve().parent, prefix="witness-") as root:
        path=Path(root)/"fixed.in"
        path.write_bytes(RAW)
        judge=Instance(path)
        return {"single_tail":singles(judge),"triples":routes(judge),
                "all_matchings_local_test":universal(judge)}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
