"""Same-sign reference on the frozen colors, with exact principal minors."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from functools import lru_cache
from itertools import permutations,product
from math import prod
from json import loads,dumps

from pieces import HERE,records,split,model
from markers import orbit_lengths,probability
from ports import signbit
from scope import leading
from extended import profiles


def determinant(a):
    if not a:
        return 1
    den=sign=1
    for i in range(len(a)-1):
        pivot=next((j for j in range(i,len(a)) if a[j][i]),None)
        if pivot is None:
            return 0
        if pivot!=i:
            a[i],a[pivot]=a[pivot],a[i]
            sign=-sign
        for u in range(i+1,len(a)):
            for v in range(i+1,len(a)):
                num=a[i][i]*a[u][v]-a[u][i]*a[i][v]
                a[u][v],rem=divmod(num,den)
                assert rem==0
        den=a[i][i]
    return sign*a[-1][-1]


def minor(p,c,selected):
    m=Counter(c[x] for x in p)
    # A node (color,x) represents one retained point or an entire other color.
    nodes={x:(c[x],x if c[x] in selected else -1) for x in p}
    flow=Counter((nodes[x],nodes[y]) for x,y in p.items())
    v=sorted(set(nodes.values()))
    deleted=v.pop()
    denom=(m[deleted[0]] if deleted[1]==-1 else 1)*prod(m[t[0]] for t in v)
    mat=[]
    for a in v:
        i=a[0]
        mult=1 if a[1]==-1 else m[i]
        same=m[i] if a[1]==-1 else 1
        mat.append([same*(b[0]==i)-mult*flow[b,a] for b in v])
    return F((-1)**sum(m[i]-1 for i in selected)*determinant(mat),denom)


def forest(edges,colors,left):
    for side in (True,False):
        reps={i:i for i in colors}
        for i,j in edges:
            if (i in left)==side and (j in left)!=side:
                if reps[i]==reps[j]:
                    return False
                reps={k:reps[i] if v==reps[j] else v for k,v in reps.items()}
    return True


def sign_mass(p,c,small=False):
    colors=sorted({c[x] for x in p})
    sizes=Counter(c[x] for x in p)
    edges=[(c[x],c[y]) for x,y in p.items() if c[x]!=c[y]]
    mass=F(0)
    extra=[]
    for mask in range(1<<(len(colors)-1)):
        left={i for j,i in enumerate(colors) if mask>>j&1}
        other=set(colors)-left
        if not forest(edges,colors,left):
            if small:
                assert not minor(p,c,left) and not minor(p,c,other)
            continue
        if sum(sizes[i] for i in left)*2>len(p):
            left,other=other,left
        coeff=minor(p,c,left)
        if small:
            assert coeff==minor(p,c,other)
        if mask:
            extra.append((sorted(left),str(coeff)))
        mass+=2*coeff
    return mass,extra


def test_small():
    data=loads((HERE.parent/'crosscheck/color_exact.json').read_bytes())['details']
    total=Counter()
    for word,original,_ in data:
        c=list(map(int,word));n=len(c)
        p={x:(x+1)%n for x in range(n)}
        groups=[tuple(x for x,y in enumerate(c) if y==i) for i in range(max(c)+1)]
        good=trials=0
        first=None
        options=[]
        for g in groups:
            options.append([v for v in permutations(g) if signbit(v)==(len(g)-1)%2])
        for vals in product(*options):
            sigma={x:y for g,w in zip(groups,vals) for x,y in zip(g,w)}
            q={x:p[y] for x,y in sigma.items()}
            trials+=1
            if len(list(orbit_lengths(q)))==1:
                good+=1
                if first is None:
                    first=sigma
        mass,extra=sign_mass(p,c,True)
        assert F(good,trials)==mass
        if first is not None:
            pieces,_=split(p,first,c)
            assert prod(sign_mass(q,c,True)[0] for ids,q in pieces)==mass
        assert bool(mass)==bool(F(original))
        total.update(words=1,off_diagonal_terms=len(extra),sign_trials=trials,admitted=good)
    return total


def evaluate(row,profile):
    p,s,c,groups=model(row)
    factors,cuts=split(p,s,c)
    sign=hybrid=F(1)
    low=high=F(1)
    extra=[]
    for (ids,sub),old in zip(factors,profile['parts'],strict=True):
        assert tuple(old['ids'])==ids
        mass,corrections=sign_mass(sub,c)
        assert mass>0
        extra.extend(corrections)
        sign*=mass
        hybrid*=probability(tuple(sorted(orbit_lengths(sub)))) if len(ids)==1 else mass
        if 'mass' in old:
            low*=F(int(old['mass']),int(old['den']))
            high*=F(int(old['mass']),int(old['den']))
        else:
            low*=mass
            high*=mass
            for i in ids:
                m=len(groups[i])
                t=sum(c[sub[x]]==i and x!=sub[x] for x in groups[i])
                if m>2:
                    low*=F(m,m+2)
                    high*=F(m,max(t,2))
    first=leading(row)[1]
    if profile['mass_ratio'] is not None:
        truth=F(profile['mass_ratio'])
        assert truth==low==high
    return dict(first=str(first),sign=str(sign),hybrid=str(hybrid),lo=str(low),hi=str(min(high,1)),
                exact=profile['mass_ratio'],corrections=extra)


def run():
    rows=[evaluate(r,f) for r,f in zip(records(),profiles(),strict=True)]
    summary={}
    for name,group in (('REC',rows[:145]),('H',rows[145::2]),('P',rows[146::2])):
        out={}
        for key in ('first','sign','hybrid'):
            ratios=[F(r['exact'])/F(r[key]) for r in group if r['exact'] is not None]
            out[key]=dict(exact=len(ratios),error_over_20pct=sum(abs(y-1)>y/5 for y in ratios),
                          error_over_factor_two=sum(y>2 or y<F(1,2) for y in ratios),
                          extrema=[float(min(ratios)),float(max(ratios))])
        out['exceptional_rows']=sum(bool(r['corrections']) for r in group)
        out['exact_or_bracketed_within_twice']=sum(F(r['hi'])<=2*F(r['sign']) and F(r['sign'])<=2*F(r['lo']) for r in group)
        summary[name]=out
    return dict(small=test_small(),summary=summary,rows=rows)


if __name__=='__main__':
    print(dumps(run(),separators=(',',':')))
