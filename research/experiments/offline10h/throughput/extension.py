if __package__:
    from . import modify as m
    from .narrow import narrow
else:
    import modify as m
    from narrow import narrow
def transform(s,profile):
    marker='reset();initW();fluxCredit();Learn::init();'
    z=m.one(s,marker,'reset();initW();Learn::init();')
    z=m.modify(z,'C')
    assert profile and all(x in '123456789' for x in profile) and len(set(profile)&set('123'))<=1
    if '4' in profile:z=m.slotbid(m.slotbase(z))
    if '5' in profile:z=m.spanbid(m.spanbase(z))
    if '6' in profile:z=m.preguard(z)
    if '7' in profile:z=m.separated(z)
    if '9' in profile:z=m.chord(z)
    if '8' in profile:z=m.relabel(z)
    for k in '123':
        if k in profile:z=m.chainmask(z,int(k))
    z=m.one(z,'reset();initW();','reset();initW();fluxCredit();')
    return narrow(z)
