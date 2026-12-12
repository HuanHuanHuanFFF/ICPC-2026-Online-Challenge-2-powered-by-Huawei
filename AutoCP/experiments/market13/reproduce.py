"""Generate an independent readable C++23 source file into the allowed build directory."""
from transport import *
from waiverfull import budgeted
if __name__=='__main__':
    version=sys.argv[1]
    if version=='transport':t=transport(code())
    elif version=='waiver':t=budgeted(False)
    elif version=='quick':t=budgeted(True)
    elif version=='combined':t=transport(budgeted(True))
    else:raise ValueError(version)
    gen(version,t)
