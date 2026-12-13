from surfprobe import make
from assemble import raw,header,replace
import sys

def build():
    s=make()
    s=replace(s,'void orbit(double',header('core13/wave.hpp')+'\nvoid orbit(double')
    s=replace(s,'surface::mode=m%8;surface::ctr={};',r'''
        surface::mode=m==0?0:m==13?1:m==14?4:m==15?5:m>6?0:1;
        surface::ctr={};''')
    s=replace(s,'        if(m<8)orbit(elapsed()+dur,width);\n        else tide(elapsed()+dur,width);',
               '''        if(m==0||m>=13)orbit(elapsed()+dur,width);
        else wave(elapsed()+dur,width,m);''')
    return s
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(build())
