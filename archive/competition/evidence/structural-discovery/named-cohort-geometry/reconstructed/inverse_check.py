from itertools import combinations
from collections import defaultdict
from math import factorial
from json import dumps
from inverse_calendar import Inverse

def diagrams(n):
    def rec(l,rows,used):
        if l==n:yield tuple(rows);return
        yield from rec(l+1,rows,used)
        for r in range(l,n):
            if r not in used:
                rows.append((l,r));used.add(r);yield from rec(l+1,rows,used);rows.pop();used.remove(r)
    yield from rec(0,[],set())

def matching(rows,avail):
    owner={}
    def augment(i,seen):
        l,r=rows[i]
        for t in range(l,r+1):
            if (avail>>t)&1 and t not in seen:
                seen.add(t)
                if t not in owner or augment(owner[t],seen):owner[t]=i;return True
        return False
    return all(augment(i,set()) for i in range(len(rows)))

def atoms(rows):
    return tuple((a,b) for a,b in rows if not any((c,d)!=(a,b) and a<=c and d<=b for c,d in rows))
def runs(mask,n):
    out=[]
    for i in range(n):
        if mask>>i&1:
            if out and out[-1][1]+1==i:out[-1]=(out[-1][0],i)
            else:out.append((i,i))
    return out
def main():
    diagrams_count=groups_count=rank_masks=pairdec=interval_extremes=ambiguities=signatures=0
    min_ambiguity=None
    for n in range(1,7):
        groups=defaultdict(list);has_h=defaultdict(set);full=(1<<n)-1
        for D in diagrams(n):
            diagrams_count+=1;A=atoms(D);h=n-len(D);groups[h,A].append(D);has_h[A].add(h)
        for (h,A),ds in groups.items():
            groups_count+=1;I=Inverse(n,h,A);assert I.valid and I.count()==len(ds)
            assert has_h[A]==set(range(I.longest,n-len(A)+1))
            union=0;inter=(1<<(1<<n))-1;local_sig=set()
            for D in ds:
                yes=0
                for S in range(1<<n):
                    rank_masks+=1;yes|=matching(D,full^S)<<S
                union|=yes;inter&=yes;local_sig.add(yes)
            assert len(local_sig)==len(ds);signatures+=len(local_sig)
            for a in range(n):
                for b in range(a,n):
                    optimal=max(sum(a<=l and r<=b for l,r in D) for D in ds);interval_extremes+=1
                    assert optimal==I.mandatory(a,b)+min(I.extra,I.mu(a,b))
            for S in range(1<<n):
                R=runs(S,n);e=I.permits_runs(R,False);u=I.permits_runs(R,True);pairdec+=2
                assert e==bool(union>>S&1) and u==bool(inter>>S&1)
                if e and not u:
                    ambiguities+=1
                    if min_ambiguity is None:min_ambiguity=n
        # Periodic direct omissions are unnecessary; every canonical diagram for n<=6 was included.
    I=Inverse(500,250,[(249,249)]);N=I.count();assert N==factorial(250)
    witness=Inverse(4,2,[(1,1)])
    assert witness.permits_runs([(0,0),(2,2)],False) and not witness.permits_runs([(0,0),(2,2)],True)
    print(dumps({"scope":"new exhaustive all canonical exterior diagrams n=1..6; no old data or solver runs","distinct_diagrams":diagrams_count,"fixed_h_binary_calendar_groups":groups_count,"raw_matching_fragmented_decisions":rank_masks,"universal_and_existential_profile_decisions":pairdec,"sharp_interval_worst_attainment_checks":interval_extremes,"canonical_tables_with_distinct_full_support_within_group":signatures,"ambiguous_subset_cases":ambiguities,"least_n_with_fragmented_ambiguity":min_ambiguity,"n500_249_pin_h250_canonical_tables":str(N),"factorial_decimal_digits":len(str(N))},indent=2))
if __name__=="__main__":main()
