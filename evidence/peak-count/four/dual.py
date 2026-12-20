"""Optional offline production of the two fixed integer contradictions."""
import os
for name in ("OMP_NUM_THREADS","OPENBLAS_NUM_THREADS","MKL_NUM_THREADS"):
    os.environ[name]="1"
from fractions import Fraction as F
from math import lcm
from pathlib import Path
import json
import sys
import warnings
from scipy.optimize import linprog,OptimizeWarning
from scipy.sparse import coo_matrix
from moment_rows import Four,central


def produce(sign,target):
    table=Four(sign)
    rows=list(table.ordinary(target))
    base=len(rows)
    extra=[]
    terms=[(q,list(table.terms(q))) for q in central(sign)]
    n=table.n
    c=[-table.weights[i%n] if i<4*n else 0 for i in range(table.m)]
    normalize={table.constant(t):1 for t in range(4)}
    for k in range(15):
        entries=[(i,j,v) for i,row in enumerate(rows+[normalize]) for j,v in row.items() if v]
        i,j,v=zip(*entries)
        a=coo_matrix((v,(i,j)),shape=(len(rows)+1,len(c)))
        with warnings.catch_warnings():
            warnings.simplefilter("ignore",OptimizeWarning)
            sol=linprog(c,A_ub=a,b_ub=[0]*len(rows)+[1],method="highs-ds",options={"threads":1})
        assert sol.success
        x=sol.x
        print(sign,k,len(rows),round(-sol.fun,8))
        if abs(sol.fun)<1.e-7:
            assert abs(sol.ineqlin.marginals[-1])<1.e-8
            multipliers=[F(-y).limit_denominator(10**6) for y in sol.ineqlin.marginals[:-1]]
            scale=lcm(*(z.denominator for z in multipliers))
            certificate={"positive":sign,"target":target,"base":{},"moments":[]}
            for pos,mul in enumerate(multipliers):
                if not mul:continue
                if pos<base:certificate["base"][pos]=int(mul*scale)
                else:certificate["moments"].append([*extra[pos-base],int(mul*scale)])
            # Add one exact copy per target row to absorb almost-zero residuals
            # in the four scalar columns. The checker still requires exact signs.
            for j in range(4):
                pos=(j+1)*(base//4)-1
                certificate["base"][pos]=certificate["base"].get(pos,0)+1
            return certificate
        before=len(rows)
        for pair,arcs in terms:
            flags="".join(str(int((x[i]+x[j]>x[c0]+1.e-10) if s>0 else (x[i]<x[j])))
                          for s,i,j,c0 in arcs)
            row=table.moment(pair,flags)
            if sum(x[j]*w for j,w in row.items())>1.e-8:
                extra.append((pair,flags))
                rows.append(row)
        if before==len(rows):break
    return None


if __name__=="__main__":
    signs,threshold=map(int,sys.argv[1:3])
    cert=produce(signs,threshold)
    if cert:
        path=Path(__file__).with_name(f"proof{signs}-{threshold}.json")
        path.write_text(json.dumps(cert,separators=(",",":"))+"\n",encoding="ascii",newline="\n")
