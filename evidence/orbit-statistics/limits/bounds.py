"""Combine single-color conditional intervals, keeping all exact earlier terms."""

from collections import defaultdict
from fractions import Fraction as F
from json import loads,dumps

from pieces import HERE,records,model,split
from contract import features,Probe
from ports import caps
from response import one_color
from atlas import merged
from table import parameters,table
from envelope import SCALE


def local_options(base,c,vertices,i,edges,marks):
    sub={x:base[x] for x in vertices}
    tx=[x for x in vertices if c[base[x]]!=i]
    heads=[y for x,y in base.items() if c[x]!=i and c[y]==i]
    for _,p in caps(sub,tx,heads,1):
        (mass,one,two,_),tok=one_color(p,edges,marks)
        yield F(one if len(vertices)%2==0 else 0,mass),F(two if len(vertices)>3 else 0,mass),{
            x:F(v,mass) for x,v in tok.items()}


def measured_options(base,c,vertices,i,edges,marks,limits):
    m,z,small=parameters(base,c,vertices,i)
    if small:
        return list(local_options(base,c,vertices,i,edges,marks))
    t=limits[m][z]
    e=len(edges)
    occupied={x for x,y in edges}
    touching=sum(y in occupied for x,y in edges)
    pairs=e*(e-1)//2-touching
    options=[]
    for idx in range(2):
        one=0 if m%2 else F(e*t['adjacent'][idx],SCALE)
        two=F(pairs*t['four'][idx],SCALE)
        if m%2:
            two+=F(touching*t['triple'][idx],SCALE)
        tok={k:F(1,m) if m%2 else F(t['pair'][idx],SCALE) for k in marks}
        options.append((one,two,tok))
    return options


def interval(row,profile,limits,refiner=None,joint=None):
    certain=sum(map(F,profile['certain']))
    unknown=set(profile['unresolved'])
    if not unknown:
        return certain,certain,0
    p,s,c,g=model(row)
    factors,_=split(p,s,c)
    edges,marks,events=features(p,c,g)
    options={}
    local_base={}
    odds={}
    for ids,base in factors:
        if ids[0] not in unknown:
            # Re-evaluate only when the known block has exposed boundary marks.
            if not any(marks[i] for i in ids):
                continue
            (mass,*_),tok=Probe(c,edges,marks,events).count(base)
            odds.update({key:(F(v,mass),F(v,mass)) for key,v in tok.items()})
            continue
        for i in ids:
            values=measured_options(base,c,g[i],i,edges[i],marks[i],limits)
            options[i]=values
            local_base[i]=base
            for token in marks[i]:
                v=[z[token] for _,_,z in values]
                odds[token]=(min(v),max(v))
    charge=defaultdict(list)
    for (x,y),w in events.items():
        a=x[0] in unknown and len(g[x[0]])%2==0 and len(g[x[0]])>2
        b=y[0] in unknown and len(g[y[0]])%2==0 and len(g[y[0]])>2
        if a:
            charge[x[0]].append((x,odds[y],F(w,1+b)))
        if b:
            charge[y[0]].append((y,odds[x],F(w,1+a)))
    ans=[]
    for idx,extreme in enumerate((min,max)):
        value=certain
        separate={}
        for i,values in options.items():
            scores=[x+y+sum(w*probs[idx]*tok[t] for t,probs,w in charge[i]) for x,y,tok in values]
            bound=extreme(scores)
            if refiner is not None and len(scores)>1 and parameters(local_base[i],c,g[i],i)[2]:
                weights=sum(w*probs[idx] for t,probs,w in charge[i])
                bound=refiner(local_base[i],c,g[i],i,edges[i],scores,weights,idx)
            separate[i]=bound
            value+=bound
        if joint is not None:
            value+=joint(idx,unknown,factors,c,g,edges,marks,events,odds,separate)
        ans.append(value)
    assert certain<=ans[0]<=ans[1]<=certain+sum(map(F,profile['uncertainty']))
    return *ans,sum(map(len,options.values()))


def run(refiner=None,profiles=None,joint=None):
    limits=table()
    data=records()
    estimates=loads((HERE.parent/'colors.json').read_bytes())
    reference=loads((HERE.parent/'flows.json').read_bytes())['profiles']
    panels=defaultdict(list)
    details=[]
    for j,(r,profile) in enumerate(zip(data,merged() if profiles is None else profiles,strict=True)):
        lo,hi,visits=interval(r,profile,limits,refiner,joint)
        tag='REC' if r['panel']=='REC' else r['member']
        old=estimates['runs'][j]
        sim=old['moments'][10][0]/old['accepted']
        base=sum(map(F,reference[j][0]))
        truth=sum(map(F,reference[j][3]))
        panels[tag].append((lo,hi,base,truth,sim))
        details.append([str(lo),str(hi),visits])
    out={}
    for tag,rows in panels.items():
        low,high,base,truth,sim=map(sum,zip(*rows))
        out[tag]=dict(fully_exact=sum(l==h for l,h,*_ in rows),rows=len(rows),
                      lower=float(low),upper=float(high),baseline=float(base),actual=int(truth),old_sim=sim,
                      shift_ratio_min=float((low-base)/(truth-base)),
                      shift_ratio_max=float((high-base)/(truth-base)),
                      largest_width=float(max(h-l for l,h,*_ in rows)),
                      width_below_half=sum(h-l<F(1,2) for l,h,*_ in rows),
                      total_width=float(high-low),outside_mc=sum(v<float(l)-1e-8 or v>float(h)+1e-8
                      for l,h,_,_,v in rows if h>l))
    return dict(panels=out,rows=details)


if __name__=='__main__':
    print(dumps(run(),separators=(',',':')))
