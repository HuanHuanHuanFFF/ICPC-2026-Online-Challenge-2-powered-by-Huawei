from lab import *
from qview import parent,P
def main():
    s=parent().split('namespace Stitch {')[0]+(HERE/'absorb.hpp').read_text()+'\n'+(HERE/'absorb_test.cpp').read_text()
    p=compile_cpp('absorbCheck',s,('V213',P));t,out,e=invoke([p],HERE/'absorb_test.cpp',timeout=135)
    assert not t['exit'],(t,e)
    a=HERE/'evidence/t82-exact.csv';a.write_bytes(out.replace(b'\r\n',b'\n'))
    r=read(a);assert len(r)==120
    print('cpu',t['cpu'],'wall',t['wall'],[sum(int(x[k]) for x in r) for k in list(r[0])[2:-1]],max(float(x['rmax']) for x in r))
    write(HERE/'evidence/t82-check-runtime.csv',[t])
if __name__=='__main__':main()
