"""At matching clocks, separate initialization, move distribution and repair values."""
from assemble import raw,auto,replace
from pathlib import Path
import sys

def shift(s,mode):
    if mode=='skip':
        expr='(policy.pivotShare<.5?0.:mix)'
    elif mode=='short':
        expr='min(mix,.11)'
    elif mode=='none':
        expr='0.'
    elif mode=='lease':
        return replace(s,'if(broad || width)defect::campaign','if(width)defect::campaign')
    else:
        raise KeyError(mode)
    return replace(s,'    double end = until(mix);',f'''    if(!tight && open>.85 && policy.bridgeWidth==0 &&
        chainPath::chains.size()>.55*n && (budget-best.cost)/double(budget)>max(5*edgeScale,n*costScale))
        mix={expr};
    double end = until(mix);''')

if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:
        f.write(shift((auto/'solvers'/'CF2291A-Relay-Search-Astra-V11.cpp').read_text(encoding='utf8'),sys.argv[2]))
