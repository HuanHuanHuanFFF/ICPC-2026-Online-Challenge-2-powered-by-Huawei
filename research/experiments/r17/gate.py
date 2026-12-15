from pathlib import Path
import json,time,uuid,os
lanes='ABCDEG'
root=Path('build/cf2291/r17').resolve()
def ledger(r=root):
    totals={l:0. for l in lanes}
    live={}
    for f in (r/'events').glob('*'):
        z=[x.split() for x in f.read_text().splitlines() if len(x.split())==3]
        t={a:float(b) for b,l,a in z}
        if 'active' in t:
            totals[f.name[0]]+=t.get('end',time.time())-t['active']
            if 'end' not in t:live[f.name]=round(time.time()-t['active'])
    return totals,live
class Gate:
    def __init__(self,r,lane):
        self.root=Path(r).resolve()
        self.lane=lane[:1]
        assert self.lane in lanes
        self.tag=self.lane+'-'+uuid.uuid4().hex[:12]
        self.slot=self.ticket=None
        self.limit=0
    def check(self,*a):
        r=self.root
        q=json.loads((r/'quota.json').read_bytes())
        if (r/'STOP').exists() or (r/('STOP-'+self.lane)).exists() or not q['run'] or time.time()-q['at']>175:raise RuntimeError('quota or supervisor stop')
        if self.limit and time.time()>=self.limit:raise RuntimeError('lane active time exhausted')
    def event(self,ev):
        with (self.root/'events'/self.tag).open('a') as f:print(time.time(),self.lane,ev,file=f)
    def enter(self):
        self.check()
        r=self.root
        self.ticket=r/'wait'/(str(time.time_ns())+'-'+self.tag)
        self.ticket.touch(exist_ok=False)
        self.event('queued')
        try:
            while True:
                self.check()
                if self.ticket==min((r/'wait').glob('*'),default=None):
                    spent,live=ledger(r)
                    left=9000-spent[self.lane]
                    if left<=0:raise RuntimeError('lane finished')
                    if not any(x.startswith(self.lane) for x in live):
                        for j in range(int((r/'width').read_text())):
                            p=r/f'slot{j}'
                            try:
                                with p.open('x') as f:f.write(self.tag)
                            except FileExistsError:continue
                            self.slot=p
                            self.limit=time.time()+left
                            self.event('active')
                            return
                time.sleep(.65)
        finally:self.ticket.unlink(missing_ok=True)
    def leave(self):
        if self.slot:
            self.event('end')
            if self.slot.read_text()==self.tag:self.slot.unlink(missing_ok=True)
            self.slot=None
        if self.ticket:self.ticket.unlink(missing_ok=True)
if __name__=='__main__':
    print((root/'quota.json').read_text())
    print(ledger(),[x.name.split('-')[1] for x in sorted((root/'wait').glob('*'))])
