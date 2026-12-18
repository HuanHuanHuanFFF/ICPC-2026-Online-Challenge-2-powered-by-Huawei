"""T22e, verify stronger irreversible cost envelopes for arbitrary support mixtures."""
from bracket import *
from pathlib import Path
import inspect
def build_new(k):
    s=source2()
    s=one(s,'void setupBound(){',one((HERE/'bound.hpp').read_text(),'NUM',str(k))+'\nvoid setupBound(){')
    s=one(s,'if(!w0[n])sorted0();','if(!w0[n]){sorted0();tangents();}')
    s=one(s,'diagonal+=I(O[y])*P[y];','diagonal+=I(O[y])*P[y];pay(y);')
    s=one(s,'diagonal-=I(O[y])*P[y];','diagonal-=I(O[y])*P[y];undo(y);')
    s=one(s,'return 2*(c-C0)+diagonal+2*I(out)*(w0[w]-sp)-h0[w];','return max(2*(c-C0)+diagonal+2*I(out)*(w0[w]-sp)-h0[w],lower(c,out));')
    return s
def run_case(k,prepare,small,loops):
    s=build_new(k);tag='envelope'+str(k)
    if prepare:compile_cpp(tag,s,('T22e',build.sha(s.encode())),flags=['-O3','-std=gnu++23','-march=native'])
    # Stored drivers are identical except for EXE and result names.
    text=inspect.getsource(run2)+inspect.getsource(test_small)+inspect.getsource(real)
    ns=dict(globals())
    exec(text.replace("'bracket","'"+tag),ns)
    if small:ns['test_small']()
    if loops:ns['real'](loops)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--k',type=int,default=8);a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true');a.add_argument('--real',type=int,default=0)
    z=a.parse_args();run_case(z.k,z.make,z.test,z.real)
