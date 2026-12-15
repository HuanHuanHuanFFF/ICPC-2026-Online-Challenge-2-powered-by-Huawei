"""File leases across Windows and WSL. The arbiter can change concurrency and stop each lane."""
import os, sys, time, json, uuid
from pathlib import Path
END=1797301248
class Gate:
    def __init__(self,root,lane):
        self.root=Path(root).resolve()
        self.lane=lane
        self.slot=self.ticket=None
        self.tag=lane+'-'+uuid.uuid4().hex[:10]
    def check(self,lead=0):
        r=self.root
        q=json.loads((r/'quota.json').read_bytes())
        if (r/'STOP').exists() or (r/('STOP-'+self.lane)).exists() or time.time()+lead>=END or not q['run'] or q['used']>=55 or time.time()-q['at']>265:
            raise RuntimeError('Quota, stop, meter or time guard')
    def event(self,ev):
        with (self.root/'events'/self.tag).open('a') as f:print(time.time(),self.lane,ev,file=f)
    def enter(self):
        self.check(150)
        self.ticket=self.root/'wait'/(str(time.time_ns())+'-'+self.tag)
        self.ticket.touch(exist_ok=False)
        self.event('queued')
        try:
            while True:
                self.check(150)
                if not (self.root/('PAUSE-'+self.lane)).exists():
                    tickets=sorted(p for p in (self.root/'wait').iterdir() if not (self.root/('PAUSE-'+p.name.split('-')[1])).exists())
                    if tickets and self.ticket==tickets[0]:
                        for j in range(min(4,int((self.root/'width').read_text().strip()))):
                            p=self.root/f'slot{j}'
                            try:
                                with p.open('x') as f:f.write(self.tag)
                            except FileExistsError: continue
                            self.slot=p
                            self.event('active')
                            return
                time.sleep(1.7)
        finally:
            self.ticket.unlink(missing_ok=True)
            self.ticket=None
    def leave(self):
        if self.slot:
            if self.slot.read_text()==self.tag:self.slot.unlink(missing_ok=True)
            self.slot=None
            self.event('end')
        if self.ticket:self.ticket.unlink(missing_ok=True)

