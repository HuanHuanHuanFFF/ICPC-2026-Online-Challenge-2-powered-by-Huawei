"""Integer certificate of four inequalities on one fixed 500-task incidence table.
The graph SHA, budget, four distinguished rows and every claim are fixed here.
"""
from hashlib import sha256
from pathlib import Path
from fractions import Fraction as F
import gzip
import sys
import json
from math import gcd

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[3]/"given-routes"))
from given_routes import Graph,route_sha
from native_input import native_bytes
sys.path.insert(0,str(HERE.parents[2]))
from bounds import show,nexp,diff,scale

SHA="9e8aae029ddd45e03f47cab12018dee6204556a4df7e0b4522f4bf9236f7a0a1"
N,W,G0,P=55994284,48401088,1498912,499000
C0,B,CM,CU=10118764,3408073460267,1171086248851,242587099112
D=B-C0
T=CU-C0
R,S=485000,15412000-G0


def anchors():
    # Reconstruct just the declared rows, without importing the authoring table.
    loc=[i for i in range(1,501) if i<15 or i>485 or i in (89,441) or i%2==0]
    assert len(loc)==266
    cold=loc[:252]
    hot=[486+i for i in (8,7,9,6,10,5,11,2,12,3,13,4,14,1)]
    L=list(range(1,501))
    H=L.copy()
    for i,v in zip(loc,hot+cold,strict=True):
        H[i-1]=v
    M=L.copy()
    special={9:487,90:488}
    for i,v in zip([*range(356,377,2),441],[h for h in hot if h>488],strict=True):
        special[i]=v
    freed=iter([*cold[:9],*cold[10:51],10,*cold[51:]])
    for i in loc:
        M[i-1]=special[i] if i in special else next(freed)
    U=L.copy()
    values=[487,*[v for k in range(1,13,2) for v in (k+1,k)],*cold[12:],*range(488,501)]
    for i,v in zip(loc,values,strict=True):
        U[i-1]=v
    return L,H,M,U


def coefficients():
    # (gain multiplier, fee multiplier, risk multiplier)
    rays=((P,0,W),(D*R-T*P,W*R-P*S,D*S-W*T),
          (T,S,0),(D-T,W-S,0))
    rays=[tuple(v//gcd(*row) for v in row) for row in rays]
    expected=((C0,G0,0),(B,49900000,P),(CM,18130457,171466),(CU,G0+S,R))
    terms=[]
    for key,(g,c,r) in enumerate(rays):
        assert g>0 and min(c,r)>=0
        vals=[g*G-c*C-r*E for C,G,E in expected]
        maximum=max(vals)
        gaps=[F(maximum-t,g) for t in vals]
        assert [i for i,z in enumerate(gaps) if not z]==([0,1],[0,1,3],[0,3],[1,3])[key]
        terms.append((g,c,r,maximum,[str(z) for z in gaps]))
    return expected,terms


def physical(rows,expected):
    data=gzip.decompress((HERE/"axes.in.gz").read_bytes())
    assert sha256(data).hexdigest()==SHA
    graph=Graph.parse(data)
    assert (graph.n,graph.L,graph.B,graph.Q)==(500,1,B,N-49900000)
    assert native_bytes(data,rows[0])==(data,(0,0))
    assert all(graph.windows[i][0]==i for i in range(1,487))
    assert all(graph.windows[i][1]==i for i in range(487,501))
    assert all(graph.O[i]==0 for i in range(1,487))
    assert all(graph.O[i]>0 for i in range(487,501))
    assert all((graph.R[i][j]==0)==(j in (i,i+1)) for i in range(1,501) for j in range(1,501))
    assert all(graph.O[i]*graph.p[i+1]<=graph.O[i+1]*graph.p[i] for i in range(1,500))
    values=[]
    for row,(c,g,r) in zip(rows,expected,strict=True):
        v=graph.judge(row)
        assert v.legal and (v.C,v.G,v.R)==(c,g,r)
        lo,hi=scale(F(100*(graph.Q+g),N),nexp(F(c,B)+F(r,500000)))
        values.append((lo,hi))
    assert max(values[k][1] for k in (0,3))<values[1][0]<values[2][0]
    return graph,values


def finite_prefix_check(graph,rows,terms,required_margin=1000):
    # The set of physical tasks directly determines the length at the next arc.
    # Carry integer upper bounds for four *different* linear forms and no parent pointers.
    needs=[0]*501
    for i,j in graph.edges:
        needs[j]|=1<<i
    # Four fixed rays, normalized to integer coefficients.
    q1,q2,q3,q4=[row[:3] for row in terms]
    L,H,M,U=rows
    tab={(0,0,15):(1,1,0,0,0,0,0,0)}
    sizes=[]
    digest=sha256()
    for p in range(1,501):
        active=0
        due=0
        for i,(lo,hi) in enumerate(graph.windows):
            if lo<=p<=hi:
                active|=1<<i
            if hi==p:
                due|=1<<i
        match=[0]*501
        for t,row in enumerate(rows):
            match[row[p-1]]|=1<<t
        follow={}
        count=0
        for (mask,prev,same),(num,length,s1,s2,s3,s4,least,most) in tab.items():
            forced=due&~mask
            if forced and (forced-1)&forced:
                continue
            options=(forced or active)&~mask
            while options:
                bit=options&-options
                options-=bit
                i=bit.bit_length()-1
                if needs[i]&~mask:
                    continue
                count+=1
                label=(mask|bit,i,same&match[i])
                nxt=length+graph.O[i]
                c=length*graph.p[i]+graph.O[i]*graph.q[i]
                g,r=graph.G[prev][i],graph.R[prev][i]
                v1=s1+q1[0]*g-q1[1]*c-q1[2]*r
                v2=s2+q2[0]*g-q2[1]*c-q2[2]*r
                v3=s3+q3[0]*g-q3[1]*c-q3[2]*r
                v4=s4+q4[0]*g-q4[1]*c-q4[2]*r
                if label not in follow:
                    follow[label]=(num,nxt,v1,v2,v3,v4,least+c,most+c)
                else:
                    n,l,v,w,x,y,f,h=follow[label]
                    assert nxt==l
                    follow[label]=(num+n,nxt,max(v1,v),max(v2,w),max(v3,x),max(v4,y),min(least+c,f),max(most+c,h))
        tab=follow
        sizes.append([len(tab),count])
        digest.update(f"{p} {len(tab)} {count}\n".encode())
    assert all(k[0]==(1<<501)-2 for k in tab)
    assert sorted((k[-1],r[0]) for k,r in tab.items() if k[-1])==[(1,1),(2,1),(4,1),(8,1)]
    other=[v for k,v in tab.items() if k[-1]==0]
    assert min(a[6] for a in other)>C0
    top=max(a[7] for a in tab.values())
    margins=[]
    for j,(g,c,r,goal,_) in enumerate(terms):
        highest=max(a[2+j] for a in other)
        margin=F(goal-highest,g)
        assert margin>required_margin,(j,margin)
        margins.append(show(margin,margin,n=16))
    return {"word_count_before_budget":sum(v[0] for v in tab.values()),
            "max_fee_before_budget":top,"other_fee_min":min(v[6] for v in other),
            "layer_rows":sum(k[0] for k in sizes),"layer_links":sum(k[1] for k in sizes),
            "max_layer":max(k[0] for k in sizes),"layer_sha":digest.hexdigest(),
            "margin_milli_gain":margins}


def check():
    rows=anchors()
    expected,terms=coefficients()
    g,vals=physical(rows,expected)
    rest=finite_prefix_check(g,rows,terms)
    # The two sloped planes alone force all other scores strictly below M.
    beta=F(499,500)
    eta=F(D,B)
    normal=F(terms[1][2]*P,terms[1][0]*W)
    assert 0<normal<1 and beta-eta*normal/(1-normal)>0
    t=beta+eta
    v=1/t-F(N-W,W)
    ideal=F(100*W,N)/t*nexp(F(C0,B)+t*(v+F(1000,W)))[1]
    assert 0<v<1 and ideal<vals[2][0]
    return {"raw_sha":SHA,"words":[[route_sha(w),*e,show(*s,n=25)] for w,e,s in zip(rows,expected,vals,strict=True)],
            "prices":terms,"check":rest,"other_score_upper":show(ideal,ideal)[1],
            "loss":show(*diff(vals[2],vals[1]),n=35)}


if __name__=="__main__":
    print(json.dumps(check(),indent=2))
