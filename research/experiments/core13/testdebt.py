"""Fixed incumbent, fixed seed, compare a second unpaid arc to one."""
from debtprobe import src
from pairdebt import pair
from assemble import raw,replace
from pathlib import Path

def generate():
    s=pair(src,'trialWeight')
    s=replace(s,'namespace defect {','namespace defect {\nfloat trialWeight;')
    start=s.index('        if(m==0)defect::run(')
    end=s.index('        if(!rescue13::valid',start)
    return s[:start]+'''        float weights[]={0,.28f,.52f,.75f,.90f,.52f};
        defect::trialWeight=weights[m];
        defect::run(until,.43,.035,m==5?8:16,0);
'''+s[end:]
if __name__=='__main__':
    with (raw/'pairprobe.cpp').open('x',encoding='utf-8') as f:
        f.write(generate())
