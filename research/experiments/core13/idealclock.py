from surfprobe import make
from assemble import raw,header,replace
import sys

def build():
    s=make()
    s=replace(s,'void harvest(){','Route clocks(int);\nvoid harvest(){')
    s=replace(s,'Route r=project(source.quality);','Route r=clocks(source.quality);')
    s=replace(s,'int main(int,char**argv){','namespace surface{\n'+header('core13/idealclock.hpp')+'\n}\nint main(int,char**argv){')
    s=replace(s,'surface::mode=m%8;surface::ctr={};','''surface::rich=(m%8)>=4;
        surface::mode=m%4;
        if(surface::mode==2)surface::mode=4;
        if(surface::mode==3)surface::mode=7;
        surface::ctr={};surface::prefixes=surface::extras=surface::edges=0;''')
    s=replace(s,'<<x.elapsed<<" "<<x.gain', '<<x.elapsed<<" "<<x.gain<<" "<<surface::prefixes<<" "<<surface::extras<<" "<<surface::edges')
    return s
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(build())
