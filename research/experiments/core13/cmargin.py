from treetail import ablate
from assemble import raw,replace,header
import sys

def modify():
    s=ablate()
    s=replace(s,'void campaign(double until,int width) {',header('core13/margins.hpp')+'''
void campaign(double until,int width) {
    repriced=0;nextUpdate=-1;''')
    s=replace(s,'        double temp=.43*exp(log(.052/.43)*progress);','''        if(channel && progress>nextUpdate){
            if(nextUpdate>0)priceEdges(cur.quality);
            localPrices(channel);
            nextUpdate=progress+.19;
        }
        double temp=.43*exp(log(.052/.43)*progress);''')
    s=replace(s,'defect::mode=m;', 'defect::mode=0;defect::channel=m;')
    return s

if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(modify())
