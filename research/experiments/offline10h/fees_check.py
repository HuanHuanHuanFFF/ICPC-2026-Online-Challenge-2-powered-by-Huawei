from lab import *
from qview import parent,P
def main():
    s=parent().split('Plan {')[0].rsplit('struct',1)[0]
    s+='\n'+(HERE/'pair_fees.hpp').read_text()+'\n'+(HERE/'fees_check.cpp').read_text()
    p=compile_cpp('T79check',s,('V213',P));t,out,e=invoke([p],HERE/'fees_check.cpp',timeout=100)
    assert not t['exit'],(t,e)
    a=HERE/'evidence/t79-exact.csv';a.write_bytes(out.replace(b'\r\n',b'\n'))
    r=read(a);assert len(r)==325
    print('cpu',t['cpu'],'wall',t['wall'],[sum(int(x[k]) for x in r) for k in list(r[0])[2:-1]],max(float(x['relative_error']) for x in r))
    write(HERE/'evidence/t79-check-runtime.csv',[t])
if __name__=='__main__':main()
