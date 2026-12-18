"""T97. Apply the original E3 timing control byte-for-byte to our additional guards."""
from check import *
import third_panel
if __name__=='__main__':
    data=third_panel.extra(0);key='V213plus-raw'
    assert build.sha(data)==exe_info(key)['source_sha']=='4e3fc0eef21f008134652d1830abd0281a6c1a13a073af4fec1a24f6b62b6b47'
    extra=[x['case'] for f in ['factored','fact-160'] for x in read(HERE/'evidence'/(f+'-locks.csv')) if x['complete']=='1']
    names=list(dict.fromkeys(suite('boundary')+extra+suite('smoke')))
    assert len(names)==33
    jobs=panel([key],names,4.52,[0],shuffle=219433726)
    execute('g213plus',jobs,1,hard=True)
    report('g213plus',save=True,hard=True);certify('g213plus')
