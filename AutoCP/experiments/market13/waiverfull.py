from full import *
from warmlab import warm

selected='corr risk cluster dense sparse mix tight'.split()
def budgeted(short=False):
    t=warm(code())
    t=patch(t,'    if(!tight && !pins) twin::run(end);', '''    twin::waiverMode= !tight && !pins &&
        !(open>.85 && chainPath::chains.size()>.55*n) && chainPath::chains.size()>.060*n ? 2:0;
    if(!tight && !pins) twin::run(end);''')
    if short:
        t=patch(t,'    if(!tight && !pins) twin::run(end);','''    if(twin::waiverMode)end=until(mix*.60);
    if(!tight && !pins) twin::run(end);''')
    return t
def weave():
    for name,cut in [('waiver',False),('quick',True)]:
        gen(name,budgeted(cut))
        build(name)
    duel('fullwaiver',['v11','waiver','quick'],'12',2,selected)
if __name__=='__main__':weave()
