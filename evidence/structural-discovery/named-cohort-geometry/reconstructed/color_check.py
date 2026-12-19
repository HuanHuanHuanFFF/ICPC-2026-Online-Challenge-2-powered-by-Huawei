from itertools import product, combinations, groupby
from math import comb, prod
from fractions import Fraction
from json import dumps

def rows(c):
    prev={};win=[]
    for t,x in enumerate(c):
        if x<0:win.append((t,t))
        elif x in prev:win.append((prev[x],t))
        if x>=0:prev[x]=t
    return win

def matching(c,hs):
    n=len(c);w=rows(c);occupied={};blocked=set(hs)
    def add(i,seen):
        for s in range(w[i][0],w[i][1]+1):
            if s in blocked or s in seen: continue
            seen.add(s)
            if s not in occupied or add(occupied[s],seen):
                occupied[s]=i;return True
        return False
    return all(add(i,set()) for i in range(len(w)))

def colored(c,S):
    S=set(S)
    return all(sum(i in S for i in range(a,b+1))<=len(set(c[a:b+1])-{-1}) for a in range(len(c)) for b in range(a,len(c)))

def pair_counts(c):
    visible=[x for x in c if x>=0];r=[len(list(z)) for x,z in groupby(visible)]
    return comb(len(visible),2)-sum(comb(x,2) for x in r),visible.count(0)*visible.count(1)

def fan(a):
    c=[];e=[]
    for i,ct in enumerate(a):
        if i:c.append(i);e.append((i,i+1))
        c.extend([0]*ct);e.extend([(0,i+1)]*ct)
    return c,e

def forest(edge,S):
    parent=list(range(max(y for x,y in edge)+1))
    def find(v):
        while parent[v]!=v:v=parent[v]
        return v
    for t in S:
        a,b=edge[t];a,b=find(a),find(b)
        if a==b:return False
        parent[a]=b
    return True

def tree_count(a):
    z=0
    for bits in product(range(2),repeat=len(a)-1):
        groups=[a[0]]
        for x,join in zip(a[1:],bits):
            if join:groups[-1]+=x
            else:groups.append(x)
        z+=prod(groups)
    return z

def test():
    import time
    pair_match=0;words=0;all_pairs=0;fan_sets=0;fan_bases=0;fans=0
    maxima={}
    for n in range(2,9):
        best=Fraction(0)
        for c in product((-1,0,1),repeat=n):
            if 0 not in c or 1 not in c:continue
            words+=1;actual,endpts=pair_counts(c)
            best=max(best,Fraction(actual,endpts))
            if n<=6:
                cnt=0
                for s,t in combinations(range(n),2):
                    pair_match+=1;ok=matching(c,(s,t));cnt+=ok
                    assert ok==(c[s]!=-1 and c[t]!=-1 and len(set(c[s:t+1])-{-1})>=2)
                assert actual==cnt
            all_pairs+=comb(n,2)
        assert best==1+Fraction(((n-1)**2)//4,n-1)
        maxima[n]=str(best)
    for k in range(1,5):
        for a in product((1,2,3),repeat=k):
            if sum(a)+k-1>10:continue
            fans+=1;c,E=fan(a);base=0
            for mask in range(1<<len(c)):
                S=[i for i in range(len(c)) if mask>>i&1];fan_sets+=1
                f=forest(E,S);assert f==matching(c,S)
                if f and len(S)==k:base+=1
            assert base==tree_count(a);fan_bases+=base
    eg={}
    for a in ([249,250],[100,99,99,99,99]):
        assert sum(a)+len(a)-1==500
        eg[str(len(a))]={"spokes":a,"true_sets_exact_integer":tree_count(a),"two_end_only_exact_integer":sum(a)}
    print(dumps({"scope":"new small independent recovery run; synthetic n=500 via proved closed form only","two_color_words":words,"pair_sites_all_words":all_pairs,"individual_pairs_checked_by_raw_matching":pair_match,"enumerated_extreme_ratios":maxima,"fan_models":fans,"all_fan_subsets_compared_matching_vs_forest":fan_sets,"enumerated_spanning_trees":fan_bases,"500_fans":eg},indent=2))
if __name__=="__main__":test()
