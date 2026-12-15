from pathlib import Path

def merge(src):
    key = 'void optimizeRoute() {'
    mark = '        if (best.cost > budget) bandDP(cheapest, 6, true);'
    assert src.count(key)==1 and src.count(mark)==1 and 'namespace rescue13' not in src
    code = Path(__file__).with_name('rescue13.inc').read_text(encoding='utf-8')
    return src.replace(key,code+'\n'+key).replace(mark,mark+'''
        if (best.cost > budget) rescue13::run(run, timeLimit);''')

if __name__=='__main__':
    base = Path(__file__).resolve().parents[2]
    path = base.parent/'build'/'cf2291'/'rescue13'
    path.mkdir(exist_ok=True)
    src = merge((base/'solvers'/'CF2291A-Legacy-Start-Unknown-V5.cpp').read_text(encoding='utf-8'))
    (path/'CF2291A_v5_rescue.cpp').write_text(src,encoding='utf-8')
