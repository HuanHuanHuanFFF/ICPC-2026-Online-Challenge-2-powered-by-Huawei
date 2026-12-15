"""Host broker for hmz commands. The WSL process has write permission only in its own work area."""
import sys,os,time,threading,traceback
from pathlib import Path
from gate16 import Gate,END
r=Path('build/cf2291/r16').resolve()
def broker(l):
    folder=r/'work'/l
    if not folder.exists():return
    for file in folder.glob('want-*'):
        if not file.name[5:].isalnum() or file in running:continue
        running.add(file)
        def serve(f):
            g=Gate(r,l)
            try:
                g.enter()
                while f.is_file():
                    g.check()
                    f.with_suffix('.go').touch()
                    time.sleep(1)
            except Exception: traceback.print_exc()
            finally:
                f.with_suffix('.go').unlink(missing_ok=True)
                g.leave()
        threading.Thread(target=serve,args=(file,)).start()
running=set()
while time.time()<END and not (r/'STOP').exists():
    for lane in ['A','D','Test','Test2','Test3']:broker(lane)
    time.sleep(.8)

