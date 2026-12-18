"""Paid late-stage tests of the first-pair policy."""
from trials import *
import preview
def build():
    s=preview.build()
    s=one(s,'double toll=Ledger::toll[1];','double before=Ledger::toll[0],toll=Ledger::toll[1];if(mode==7)Ledger::toll[0]=0.;')
    s=one(s,'Ledger::toll[1]=toll;','Ledger::toll[0]=before;Ledger::toll[1]=toll;')
    s=one(s,'(mode==2||mode==3)&&x>=y','(mode==2||mode==3||mode==6||mode==7)&&x>=y')
    s=one(s,'if(change){','if(change&&mode!=6){')
    return s
if __name__=='__main__':
    import paid
    writecsv(HERE/'second-pay.csv',paid.report('second4',[(3,0),(3,6),(7,0),(7,6),(6,0),(7,3)]))
