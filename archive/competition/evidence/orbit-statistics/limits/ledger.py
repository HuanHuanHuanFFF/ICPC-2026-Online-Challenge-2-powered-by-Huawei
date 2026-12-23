"""Compact per-record view. Bounds are rounded outward; point estimates to nearest."""

from fractions import Fraction as F
from math import floor,ceil
from json import loads

from pieces import HERE,records
from extended import profiles


def tsv():
    data=records()
    interval=loads((HERE/'joint.json').read_bytes())['rows']
    ref=loads((HERE.parent/'flows.json').read_bytes())['profiles']
    sim=loads((HERE.parent/'colors.json').read_bytes())
    columns=['index','panel','case','arm','stage','member','N','k','actual','dual','color_lo','color_hi',
             'exact','free_axes','pinned','prior_sample','unresolved_lengths']
    yield '\t'.join(columns)
    for j,(r,row,conf,base) in enumerate(zip(data,profiles(),interval,ref,strict=True)):
        n=sum(r['lengths'])
        lo,hi=map(F,conf[:2])
        dual,axes,pin,true=[sum(map(F,line)) for line in base]
        sample=sim['runs'][j]
        old=sample['moments'][10][0]/sample['accepted']
        pending=','.join(str(r['lengths'][t]) for t in row['unresolved'])
        values=[j,r['panel'],r['case'],r['arm'],r['stage'],r['member'],n,len(r['lengths']),int(true),
                f'{float(dual):.8f}',f'{floor(lo*10**8)/10**8:.8f}',f'{ceil(hi*10**8)/10**8:.8f}',
                int(lo==hi),f'{float(axes):.8f}',f'{float(pin):.8f}',f'{old:.8f}',pending]
        yield '\t'.join(map(str,values))


if __name__=='__main__':
    print('\n'.join(tsv()))
