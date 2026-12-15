"""One child at a time. Pin only our children to a single logical processor."""
from lab import *
import ctypes
from ctypes import wintypes
def run():
    names=['14_base','14_perfisa','14_perfcore','14_speed']
    lib=ctypes.WinDLL('kernel32',use_last_error=True)
    set_mask=lib.SetProcessAffinityMask
    set_mask.argtypes=[wintypes.HANDLE,ctypes.c_size_t]
    set_mask.restype=wintypes.BOOL
    with (here/'steady.csv').open('x',newline='')as f:
        w=csv.writer(f);w.writerow('graph seed build kernel rounds seconds checksum cost quality risk'.split())
        for j,seed in enumerate([1759,4481]):
            for i,g in enumerate(bank('work')):
                data=g.read_bytes()
                order=names[:];random.Random(771+i).shuffle(order)
                if j:order.reverse()
                b={}
                for name in order:
                    with sp.Popen([d/('w'+name+'.exe'),str(seed),'1'],stdin=sp.PIPE,stdout=sp.PIPE,stderr=sp.PIPE) as p:
                        if not set_mask(p._handle,1<<4):raise ctypes.WinError(ctypes.get_last_error())
                        out,err=p.communicate(data,timeout=35)
                        assert p.returncode==0,err
                    for line in out.decode().splitlines():
                        q=line.split()
                        if q[0] not in b:b[q[0]]=q[3:]
                        assert b[q[0]]==q[3:]
                        w.writerow([g.stem,seed,name,*q])
                    f.flush()
                print(seed,g.stem,flush=True)
    report('steady',names[0])
if __name__=='__main__':run()
