import acceptance as acc
from lab import *
import fourth_panel
if __name__=='__main__':
    acc.IDENT['V215']=fourth_panel.formal.RAW['V215']
    record=acc.check('V215')
    record.update(acc.guards('V215'))
    write(acc.E/'guard215-frozen.csv',[record]);print(record)
