"""Additional exact rows for the prescribed six-to-eight-port table."""

from fractions import Fraction as F
from json import loads,dumps
from evaluate import summarize
from pieces import records,HERE
from higher import narrow
from contract import assess


def merged():
    rows=loads((HERE/'evaluate.json').read_bytes())['profiles']
    for j,r in loads((HERE/'atlas.json').read_bytes())['updates']:
        rows[j]=r
    return rows


def calculate():
    rows=records()
    controls=loads((HERE.parent/'colors.json').read_bytes())
    data=loads((HERE/'evaluate.json').read_bytes())['profiles']
    updates=[]
    for j,(row,prev) in enumerate(zip(rows,data)):
        if not prev['unresolved']:
            continue
        improved=assess(row,permit=narrow)
        if improved['unresolved']!=prev['unresolved']:
            data[j]=improved
            updates.append((j,improved))
    summary=summarize(data,rows,controls)
    for name,which in [('REC',data[:145]),('H',data[145::2]),('P',data[146::2])]:
        totals=[sum(F(r['certain'][k]) for r in which) for k in range(3)]
        summary['panels'][name]['exact_mass_terms']=list(map(str,totals))
        summary['panels'][name]['total_certain']=str(sum(totals))
    return dict(summary=summary,updates=updates)


if __name__=='__main__':
    print(dumps(calculate(),separators=(',',':')))
