"""Build single-layer variant and exhaustively compare the price to the residual BFS."""
from trials import *
def patch(src):
    raw=(HERE/'hall.hpp').read_text()
    src=one(src,'void chained(double end){',raw+'\nvoid chained(double end){')
    return one(src,'reset();initW();Learn::init();','reset();initW();fluxCredit();Learn::init();')
def verify():
    src=(HERE/'verify_compact.cpp').read_text()
    for alias in ['s3.hpp','hall.hpp']:
        src=src.replace(f'#include "{alias}"',(HERE/alias).read_text())
    exe,meta=compile_program('verify_compact',src)
    result=subprocess.check_output([str(exe)],creationflags=PRIO,timeout=20.).decode()
    print(result)
    return result
if __name__=='__main__':verify()
