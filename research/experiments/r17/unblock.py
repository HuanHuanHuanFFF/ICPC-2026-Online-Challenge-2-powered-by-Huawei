"""Skip the queued tickets of lanes already running while a different lane needs a slot."""
import time
from gate import ledger,root as r
hold=[]
try:
    for p in (r/'wait').glob('*'):
        _,lane,tag=p.name.split('-')
        v=ledger()[1]
        if lane in 'EG' and any(x.startswith(lane+'-') for x in v) and lane+'-'+tag not in v:
            q=r/('spare-'+p.name)
            try:p.rename(q);hold.append((p,q))
            except FileNotFoundError:pass
    time.sleep(3)
finally:
    for p,q in hold:q.rename(p)
print(ledger())
