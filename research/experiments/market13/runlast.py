"""Final run after the quantile batch. Single compiler/single solver only."""
from transport import *
from checktransport import audit
from traps import trap

if __name__=='__main__':
    trap()
    audit()
    diagnostics()
    candidate()
    from extra import test
    test()
    from verify import audit as check
    check(['full_field','fullwaiver','full_transport','full_extra'])
