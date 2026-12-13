"""Targeted fresh anchors for the F transfer. Built after candidate freeze.
Three distinct construction rules; each case gets a different RNG stream."""
from probe import root
from cases import generate
from forest import gen
from islands import __file__ as island
import sys,json,subprocess as sp

if __name__=='__main__':
    tag=sys.argv[1];seed=int(sys.argv[2])
    dest=root/tag
    sp.run([sys.executable,'-B',island,tag,str(seed),'--n','447'],check=True)
    # Keep the remaining spacings in the same bank for robustness analysis,
    # while defining the actual duel cases by an explicit manifest.
    items=[f'isle{k:02}-{seed}.in' for k in [5,12,24,48]]
    for i in range(4):
        items.append(generate('gates',seed+100+i,dest)['name'])
        items.append(gen(dest,'ash',seed+200+i)['name'])
    assert len(set(items))==12 and all((dest/x).is_file() for x in items)
    (dest/'selection.json').write_text(json.dumps(items,indent=2))
    print('\n'.join(str(dest/x)for x in items))
