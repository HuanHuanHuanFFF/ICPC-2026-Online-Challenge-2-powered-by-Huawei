"""Average over all choices of the screening replicate, independently per graph."""
from itertools import combinations,product
from math import lcm
from fractions import Fraction as F
from collections import Counter
from records import ARMS,TREATMENTS,HERE
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
from quota import pair_values,sign

SCALE=2*10**24


def scaled(rows,x="median",y="mean"):
    arrays=pair_values(rows,x,y,24)
    assert all((v*SCALE).denominator==1 for a in arrays for v in a)
    return [[int(v*SCALE) for v in q] for q in arrays]


def pair_mean(rows,x="median",y="mean"):
    n=len(rows)
    X,Y,*B=scaled(rows,x,y)
    total=[0,0]
    for i,j in combinations(range(n),2):
        for a,b in product((0,1),repeat=2):
            s=sign((X[i]-B[a][i])-(X[j]-B[b][j]))
            for q in range(2):
                total[q]+=s*(Y[i]-Y[j]-B[a^q][i]+B[b^q][j])
    assert total[0]>=total[1]
    return [F(v,8*n*(n-1)*SCALE)for v in total]


def direct(rows):
    # Exhaustively average the n-1 quota allocations for every replicate choice,
    # independently of the pairwise formula above, including exact fractional ties.
    n=len(rows)
    assert n==12
    X,Y,*B=scaled(rows)
    unit=lcm(*range(1,n+1))
    def top_gain(margin,value):
        order=sorted(range(n),key=lambda x:-margin[x])
        full=sum(value)
        i,past,ans=0,0,0
        while i<n:
            j=i+1
            while j<n and margin[order[j]]==margin[order[i]]:
                j+=1
            share=sum(value[t]for t in order[i:j])*(unit//(j-i))
            for k in range(i+1,j+1):
                ans+=n*(unit*past+(k-i)*share)-k*unit*full
            past+=sum(value[t]for t in order[i:j])
            i=j
        return ans
    tally=[0,0]
    signs=Counter()
    for selector in product((0,1),repeat=n):
        margins=[X[i]-B[b][i]for i,b in enumerate(selector)]
        score=[]
        for q in range(2):
            val=[Y[i]-B[b^q][i]for i,b in enumerate(selector)]
            score.append(top_gain(margins,val))
            tally[q]+=score[-1]
        signs[f"{sign(score[0])},{sign(score[1])}"]+=1
    average=[F(z,(1<<n)*(n-1)*n*n*unit*SCALE)for z in tally]
    assert average==pair_mean(rows)
    return dict(signs=signs,total=1<<n)


def all24(rows):
    assert len(rows)==24
    values="\n".join(" ".join(map(str,v)) for v in zip(*scaled(rows)))+"\n"
    with TemporaryDirectory(dir=HERE) as tmp:
        exe=Path(tmp)/"census.exe"
        subprocess.run(["g++","-std=c++17","-O2",str(HERE/"census.cpp"),"-o",str(exe)],check=True)
        data=subprocess.run([str(exe)],input=values.encode(),capture_output=True,check=True).stdout
    *counts,a,b=map(int,data.split())
    assert len(counts)==9 and sum(counts)==1<<24
    assert [F(z,2*24*23*(1<<24)*SCALE)for z in (a,b)]==pair_mean(rows)
    matrix={f"{i},{j}":c for (i,j),c in zip(product((-1,0,1),repeat=2),counts) if c}
    return dict(signs=matrix,total=1<<24)


def examine(rows):
    answers={}
    for key in ARMS:
        group=[v for v in rows if v["group"]==key]
        selected={f"{x}/{y}":list(map(float,pair_mean(group,x,y)))
                  for x in (*ARMS[key],"median") for y in (*TREATMENTS,"mean")}
        leave={kind:list(map(float,pair_mean([r for r in group if r["family"]!=kind])))
               for kind in sorted({r["family"]for r in group})}
        ans=dict(mean=selected["median/mean"],all_choices=selected,
                 assignments=2**len(group),leave_one=leave)
        if key=="bench0":
            ans["direct"]=direct(group)
        else:
            ans["direct"]=all24(group)
        answers[key]=ans
    return answers
