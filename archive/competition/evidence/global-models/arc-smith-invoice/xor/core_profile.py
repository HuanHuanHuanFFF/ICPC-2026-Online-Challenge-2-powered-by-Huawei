#!/usr/bin/env python3
"""Exact minimum certificate/true no-good sizes for the 100-room native construction."""
from pathlib import Path
from itertools import permutations
from fractions import Fraction
import argparse,json
from xor_invoice import Invoice,clauses,or_with_units,show,free,sha
from audit_port_xor import large
def local_tables():
    c=free([4,9,17,23,26],[13,2,6,4,5]);D=Invoice(c)
    E=((4,2),(0,1),(1,3));out=[]
    for v in range(8):
        a=[E[j]for j in range(3)if v>>j&1]
        r=show(c,a);U,B,X,O,F=clauses(D,a)
        real=min((c.score(w)['C'],w)for w in permutations(range(5))if set(a)<=set(zip(w,w[1:])))
        out.append(dict(mask=v,offers=len(a),port=r['optimal_port']-D.Cf,identical_units_OR=or_with_units(D,U,X,B)-D.Cf,
                    xor=r['xor']-D.Cf,true=real[0]-D.Cf,physical_min=list(real[1])))
    return out,E
def fold(t,key,k):
    D={0:[0,[]]}
    for _ in range(k):
        X={}
        for n,(x,H)in D.items():
            for a in t:
                u=n+a['offers'];b=x+a[key]
                if u not in X or X[u][0]<b:X[u]=[b,H+[a['mask']]]
        D=X
    return D
def check():
    c,F=large();tb,E=local_tables()
    den=F['rescale'];delta=(c.B-F['C_F'])//den;assert delta==10100
    result={};words={}
    def record(D,k):
        v,masks=D[k]
        o=[u+1+5*i for i,m in enumerate(masks)for u in tb[m]['physical_min']]
        arcs=[(u+5*r,v+5*r)for r,m in enumerate(masks)for i,(u,v)in enumerate(E)if m>>i&1]
        w=[u-1 for u in o]
        y=c.score(w)
        assert set(arcs)<=set(zip(w,w[1:]))
        cc=sum(tb[m]['true']for m in masks)
        assert y['geometric']and y['C']==F['C_F']+den*cc
        return dict(arc_count=k,increment_units=v,actual_inc_units=cc,actual_physical_word=o,native_grade=y,masks=masks)
    for key in ('port','identical_units_OR','xor','true'):
        D=fold(tb,key,F['rooms'])
        k=min([u for u,x in D.items()if x[0]>delta],default=None)
        best=max(x[0]for x in D.values())
        result[key]=dict(min_count=k,maximum_possible_charge=best,at_threshold=record(D,k)if k is not None else None,
                         just_below=record(D,k-1)if k is not None else None)
    assert result['port']['min_count'] is result['identical_units_OR']['min_count'] is None
    assert result['xor']['min_count']==291
    assert result['xor']['just_below']['increment_units']==10090 and result['xor']['at_threshold']['increment_units']==10101
    assert result['true']['min_count']==150
    assert result['true']['just_below']['increment_units']==10079 and result['true']['at_threshold']['increment_units']==10150
    assert result['true']['just_below']['native_grade']['valid'] and not result['true']['at_threshold']['native_grade']['valid']
    return dict(original_large_input_sha=F['input_sha'],base=F['C_F'],B=c.B,unit=den,local_masks=tb,limits=result)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--emit',type=Path);a=p.parse_args();r=check()
    if a.emit:a.emit.write_text(json.dumps(r,indent=2)+'\n')
    print(r['B'],[(k,v['min_count'],v['maximum_possible_charge'])for k,v in r['limits'].items()])
    for k in ('xor','true'):
        print(k,[(g,r['limits'][k][g]['arc_count'],r['limits'][k][g]['increment_units'])for g in ('just_below','at_threshold')])
