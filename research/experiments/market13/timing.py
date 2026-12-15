"""Time-only control for quick, plus a common (row-blind) cap."""
from waiverfull import *
def controls():
    short=patch(code(),'    if(!tight && !pins) twin::run(end);', '''    if(!tight && !pins &&
        !(open>.85 && chainPath::chains.size()>.55*n) && chainPath::chains.size()>.060*n)
        end=until(mix*.60);
    if(!tight && !pins) twin::run(end);''')
    gen('short',short)
    build('short')
    blind=patch(budgeted(True),'    for(int i=0;i<=n;++i){\n        int x=cur.a[i],y=cur.a[i+1];\n        d[i]', '''    float common=*max_element(row,row+n+1);
    fill_n(row,n+1,common); fill_n(col,n+1,common);
    for(int i=0;i<=n;++i){
        int x=cur.a[i],y=cur.a[i+1];
        d[i]''')
    modes=['short','quick']
    if 'fast' not in sys.argv:
        gen('blind',blind)
        build('blind')
        modes.append('blind')
    duel('full_timing',modes,'1' if 'small' in sys.argv else '12',1,selected)
    from stats import compare
    compare('full_timing','short')
    if 'blind' in modes:compare('full_timing','blind')
    from verify import audit
    audit(['full_timing'])
if __name__=='__main__':controls()
