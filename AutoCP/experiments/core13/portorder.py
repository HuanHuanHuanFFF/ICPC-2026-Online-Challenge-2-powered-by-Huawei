from assemble import replace,raw,header
from spokeprobe import q
import sys

def order(s):
    s=replace(s,'// Inspect the third cut',header('core13/portorder.hpp')+'// Inspect the third cut')
    start=s.index('    int x=at(h),z=at(h+1);')
    end=s.index('        int i=ix(y)-1;',start)
    return s[:start]+'''    int x=at(h),z=at(h+1);
    int candidates[16];
    int k=selectPorts<rev>(pivot,degree,candidates);
    for(int t0=0;t0<k;++t0){
        int y=candidates[t0];
'''+s[end:]

def driver(wide):
    s=order(q())
    s=replace(s,'for(int m=0;m<7;++m)','for(int m=0;m<9;++m)')
    s=replace(s,'policyMode=m;',f'policyMode={4 if wide else 2};orderPolicy=m;')
    if wide:s=replace(s,'q==4?2:','q==4?3:')
    return s

def candidate():
    from widen import build
    s=order(build('joint'))
    return replace(s,'int orderPolicy;', 'constexpr int orderPolicy=4;')

if __name__=='__main__':
    s=candidate() if '--candidate' in sys.argv else driver('--wide' in sys.argv)
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(s)
