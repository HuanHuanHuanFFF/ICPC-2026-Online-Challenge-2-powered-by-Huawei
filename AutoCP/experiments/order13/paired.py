"""Alternate the order of same-time serial reruns to reduce time drift."""
from run import *
def pair(a,b,label):
    for k,f in enumerate(sorted(base.glob("bench[01]-*.in"))):
        for name in ((a,b) if k%2==0 else (b,a)):
            run(name+label,name,f.name)
if __name__=='__main__':
    pair(*sys.argv[1:])
