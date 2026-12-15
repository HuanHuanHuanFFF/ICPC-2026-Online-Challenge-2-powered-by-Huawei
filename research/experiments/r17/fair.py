"""Prevent an already active lane's second ticket from blocking all other lanes at the FIFO head."""
from gate import root as r,ledger
import time,json
w=r/'wait'
while not (r/'STOP').exists():
    queue=sorted(w.glob('*'))
    if len(queue)>1:
        p=queue[0];lane=p.name.split('-')[1];tag=p.name.split('-',1)[1]
        busy=lambda:{x[0] for x in ledger(r)[1]}
        cur=busy()
        if lane in cur and tag not in ledger(r)[1] and any(t.name.split('-')[1] not in cur for t in queue[1:]) and len(cur)<int((r/'width').read_text()):
            tmp=r/('defer-'+p.name)
            try:p.rename(tmp)
            except FileNotFoundError:continue
            try:
                with (r/'fair.jsonl').open('a') as f:print(json.dumps(dict(at=time.time(),tag=tag)),file=f)
                for i in range(12):
                    time.sleep(.55)
                    if lane not in busy() or not list(w.glob('*')) or (r/'STOP').exists():break
            finally:
                if not (r/'STOP').exists():tmp.rename(p)
    time.sleep(1.5)
