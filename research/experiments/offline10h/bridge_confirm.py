from bench10 import *
import grouping
if __name__=='__main__':
    modes('T12',grouping.source(),range(12))
    j=panel(['T12_'+str(k) for k in [0,1,4,9]],dev(2),4.52,[91352381,112967173,278117101])
    execute('t12b',j,3,extra=dict(GROUPS='build/cf2291/offline10h/bridge/%CASE%.txt'))
    report('t12b','T12_0',True)
    report('t12b','T12_1')
