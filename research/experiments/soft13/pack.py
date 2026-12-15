"""Render the uniform mode-4 prototype without the experimental driver."""
from pathlib import Path
import re,sys

def pack(conflict=False):
    src=Path('research/experiments/soft13')
    build=Path('build/cf2291/soft13')
    baseline=Path('research/solvers/CF2291A-Legacy-Start-Unknown-V5.cpp').read_text(encoding='utf8')
    stitch=(src/'stitch.inc').read_text(encoding='utf8')
    stitch=re.sub(r'#ifdef (LOCAL|AUDIT)\n.*?#endif\n','',stitch,flags=re.S)
    marker='void optimizeRoute() {'
    old='    circuits::search(until(0.72 + open * 0.13));\n    relink::search(timeLimit);'
    assert baseline.count(marker)==1 and baseline.count(old)==1
    source=baseline.replace(marker,stitch+'\n'+marker).replace(old,'    soft::stitch::run(timeLimit);')
    if conflict:source=source.replace('soft::stitch::run(timeLimit);','soft::stitch::run(timeLimit,true,true);')
    source=source.replace('Routing - V5','Routing - V5 + soft13 (local assignment relaxation)')
    source=source.replace('反馈退火、交错环','反馈退火、放松后缀指派')
    source=source.replace('// 沿链前缀','// 局部尾段把后缀放松成各行独立认领后继，用第二选择的代价修正抢占。\n// 沿链前缀')
    build.mkdir(exist_ok=True)
    result=build/('CF2291A_soft13_conf.cpp' if conflict else 'CF2291A_soft13.cpp')
    if not result.exists() or result.read_text(encoding='utf8')!=source:result.write_text(source,encoding='utf8')
    return result

if __name__=='__main__':print(pack('--conflict' in sys.argv))
