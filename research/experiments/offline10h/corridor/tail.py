"""C43: a no-dependency tail for expanded AL262/V208. The verifier never patches a frozen source."""
from pathlib import Path
def replace(s,a,b):
    if s.count(a)!=1:raise ValueError((a,s.count(a)))
    return s.replace(a,b)
def integrate(s):
    body=Path(__file__).with_name('tail.hpp').read_text(encoding='ascii')
    s=replace(s,'void retain(){',body+'\nvoid retain(){')
    s=replace(s,'best=cur;bestVal=v;','best=cur;bestVal=v;Stitch::save();')
    s=replace(s,'best=trial;bestVal=trial.value();','best=trial;bestVal=trial.value();Stitch::save();')
    return replace(s,'auto& res=feasible?best:cheap;', 'Stitch::finish();auto& res=feasible?best:cheap;')
if __name__=='__main__':
    from mkprobe import raw,compiler
    compiler(integrate(raw()),'clean43')
