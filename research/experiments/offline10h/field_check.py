"""T67-69. Reproducible independent moment and all-pairs tests."""
from lab import *
def make():
    s=one((HERE/'field_check.cpp').read_text(),'#include "switch_field.hpp"',(HERE/'switch_field.hpp').read_text())
    return compile_cpp('fieldtest',s,('T69',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def run_all():
    times=[]
    for k in ['dispersion','insert_check','fieldtest']:
        if k=='fieldtest':
            source=HERE/'field_check.cpp';args=[make()]
        else:
            source=HERE/(k+'.py');args=[sys.executable,'-B',source]
        t,o,e=invoke(args,source,timeout=180)
        print(k,t['exit'],t['cpu'],t['wall'],flush=True)
        if t['exit']:raise RuntimeError((k,e,o[-512:]))
        if k=='fieldtest':
            out=HERE/'evidence/t69-micro.csv';out.write_bytes(o.replace(b'\r\n',b'\n'))
            a=read(out);assert len(a)==384
            print(*(sum(int(x[j]) for x in a) for j in ['choices','queries','covered','variance']),
                  *(max(float(x[j]) for x in a) for j in ['rel_ratio','rel_credit','rel_bill','rel_variance']))
        else:print(o.decode())
        times.append(dict(tag=k,source=sha(source),hash=build.sha(o),**t))
    write(HERE/'evidence/t67-69-runtime.csv',times)
if __name__=='__main__':run_all()
