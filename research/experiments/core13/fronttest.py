from treetail import ablate
from assemble import raw,replace,header
import sys

def main():
    s=ablate()
    s=replace(s,'} // namespace defect',header('core13/frontrun.hpp')+'} // namespace defect')
    s=replace(s,'defect::mode=m;', 'defect::mode=0;')
    s=replace(s,'defect::campaign(elapsed()+dur,defect::schedule().bridgeWidth);','''
        int freq[]={0,4,7,0,4,7,0,4};
        int flags[]={0,0,0,1,1,3,4,5};
        defect::frontRun(elapsed()+dur,defect::schedule().bridgeWidth,freq[m],flags[m]);''')
    s=replace(s,'defect::trees<<" "<<defect::stages<<" "<<defect::accept',
              'defect::attempts<<" "<<defect::stages<<" "<<defect::closures')
    s=replace(s,'defect::deep<<" "<<defect::pairs<<" "<<defect::legal',
              'defect::deeps<<" "<<defect::acceptedDepth<<" "<<defect::legal')
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(s)

if __name__=='__main__':main()
