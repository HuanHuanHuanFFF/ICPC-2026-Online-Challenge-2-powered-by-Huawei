"""Two frozen 17-row menus. Independent physical witness and finite two-cell stress proof."""
from collections import Counter,defaultdict
from itertools import pairwise,product,combinations_with_replacement
from fractions import Fraction as F
import json

from measure import sample,native,writefile
from verify import load,Check
from prices import Menu
from physical import witness_inputs,Instance,sha,word_bytes

SPARSE="bench2-sparse"
MIX="bench2-mix"


def witness(g,words,row):
    edits=[(68,337,5713,29054,1),(257,230,53,52902,14)]
    old=g.G
    g.G=g.G[:]
    menu=Menu(row,range(17))
    for x,y,before,after,owner in edits:
        assert x!=y and 0<=before<after<=100000
        slot=(x-1)*g.n+y-1
        assert g.G[slot]==before
        assert [i for i,w in enumerate(words) if (x,y) in pairwise(w)]==[owner]
        g.G[slot]=after
        menu.g[owner]+=after-before
    actual=native(menu)
    assert actual["champions"]==[2] and actual["top"]==[2,1,1]
    checks=Check(row)
    checks.certificates(menu.g,checks.all,actual_certs:=json.loads(json.dumps(menu.cert)))
    checks.actual(menu.g,checks.all,actual,actual_certs)
    vals=[]
    receipt=[]
    for i,w in enumerate(words):
        val,(c,h,r),digest=g.check(w)
        assert digest==row["digests"][i]
        assert (c,h-g.Q,r)==(menu.money[i],menu.g[i],menu.risk[i])
        vals.append(val)
        receipt.append(dict(row=i,hash=digest,g=menu.g[i],c=c,r=r,score=format(val,".24f")))
    assert sorted(range(17),key=lambda i:-vals[i])[:2]==[2,1]
    weights=[(1,156964167583481),(13,4269317740437),(14,68171698151770)]
    def weighted(v):
        return sum((v[i]-v[2])*weight for i,weight in weights)
    assert (weighted(menu.money),weighted(menu.risk),weighted(menu.g))==(0,0,94318992541836)
    assert all((menu.g[1]-menu.g[j])*menu.b>42000000*(menu.d[1]-menu.d[j])
               for j in menu.ids if j!=1)
    g.G=old
    return dict(edits=edits,ledger=receipt,weights=weights,actual=actual,certificates=actual_certs)


def classlist(g,words,winner):
    used=defaultdict(list)
    for i,word in enumerate(words):
        for edge in pairwise(word):
            used[edge].append(i)
    free=defaultdict(list)
    for (a,b),rows in used.items():
        x=100000-g.G[(a-1)*g.n+b-1]
        if x>0 and winner not in rows:
            free[tuple(rows)].append(x)
    return [(v,sorted(values,reverse=True)[:2]) for v,values in sorted(free.items())]


def guaranteed(row,audit,w,changes,vertices,low_only):
    # Test W against either all other rows or the indicated low rows alone.
    # Weak inequalities include every tie. A strictly positive rational
    # coefficient is obtained by taking any positive point in a closed interval.
    dc,dr,g=audit.C,audit.R,audit.G
    for x,y in vertices:
        added=(0,x,y,x+y)
        weights=[g[j]+added[z] for j,z in enumerate(changes)]
        L,U=(0,1),None
        for i in low_only:
            du=audit.D[i]-audit.D[w]
            dh=weights[i]-g[w]
            if du==0:
                if dh>0:
                    U=(-1,1)
                    break
            elif du>0 and L[0]*du<L[1]*dh:
                L=(dh,du)
            elif du<0 and (U is None or U[0]*du<U[1]*dh):
                U=(-dh,-du)
        if U and (U[0]<=0 or L[0]*U[1]>L[1]*U[0]):
            m=Menu(row,[w,*low_only])
            for i in low_only:
                m.g[i]=weights[i]
            cert=m.certify(w)["full"]
            audit.proof(weights,m.ids,w,cert,"full")
            if "excluded" in cert:
                return False
    return True


def frontier(left,right,bottom,top,least,most):
    if min(right-left,top-bottom,most-least)<0 or right+top<least or left+bottom>most:
        return []
    if right+top<=most:
        return [(right,top)]
    x0=max(left,most-top)
    x1=min(right,most-bottom)
    assert x0<=x1
    return sorted({(x0,most-x0),(x1,most-x1)})


def groups(cap,users,below):
    knots={0,cap+1}
    if below:
        knots.update(below[i]+1 for i in users if 0<=below[i]<cap)
    z=sorted(knots)
    return [(l,r-1) for l,r in pairwise(z)]


def inspect(name,g,letters,row):
    a=Check(row)
    n=len(a.G)
    assert n==17 and all(sha(word_bytes(t))==row["digests"][i] for i,t in enumerate(letters))
    w=max(a.all,key=lambda j:a.value(a.Q,a.G,j)[0])
    assert all(a.compare(a.Q,a.G,w,t)>0 for t in a.all if t!=w)
    costs=a.D
    def legal(i,h,inclusive):
        target=(a.Q+h)*a.exp[i][0]
        ratio=(a.Q+h)*a.exp[i][1]
        cap={}
        for j in a.all:
            if costs[j]==costs[i]:
                cap[j]=h-a.G[j]-(not inclusive)
            else:
                c=target//a.exp[j][1]
                assert c==ratio//a.exp[j][0]
                cap[j]=c-a.Q-a.G[j]
        return cap
    upper=legal(w,a.G[w],True)
    assert all(z>0 or j==w for j,z in upper.items())
    lower=legal(1,25198639,False) if name==SPARSE else None
    classes=classlist(g,letters,w)
    count=Counter()
    count["classes"]=len(classes)
    for (A,f),(B,h) in combinations_with_replacement(classes,2):
        if A==B and len(f)<2:
            continue
        labels=[int(i in A)+2*int(i in B) for i in a.all]
        parts=[[i for i,z in enumerate(labels) if z==j]for j in (1,2,3)]
        x=f[0]
        y=h[int(A==B)]
        caps=[min([t]+[upper[i]for i in part])for t,part in zip((x,y,x+y),parts)]
        front=frontier(0,caps[0],0,caps[1],0,caps[2])
        assert front
        count["class_pairs"]+=1
        count["vertices"]+=len(front)
        ordinary=[j for j in a.all if j!=w]
        if guaranteed(row,a,w,labels,front,ordinary):
            continue
        count["ambiguous"]+=1
        assert lower is not None
        # Exact strict score sublevel set of each word is constant in each
        # integer rectangle clipped by bounds on x+y.
        for cut in product(*(groups(t,part,lower)for t,part in zip(caps,parts))):
            verts=frontier(*cut[0],*cut[1],*cut[2])
            if not verts:
                continue
            low=[i for i,z in enumerate(labels) if (0,cut[0][0],cut[1][0],cut[2][0])[z]<=lower[i]]
            assert w not in low
            count["occupied_cells"]+=1
            count["threshold_vertices"]+=len(verts)
            assert guaranteed(row,a,w,labels,verts,low)
    return count


if __name__=="__main__":
    tables=sample()
    payload=load("words.json.gz")
    test={}
    for name,b in witness_inputs():
        if name in (SPARSE,MIX):
            g=Instance(b)
            words=payload[name]
            if name==SPARSE:
                test["example"]=witness(g,words,tables[name])
            test[name]=inspect(name,g,words,tables[name])
            print(name,test[name])
    writefile("double.json",(json.dumps(test,sort_keys=True,indent=2)+"\n").encode())
