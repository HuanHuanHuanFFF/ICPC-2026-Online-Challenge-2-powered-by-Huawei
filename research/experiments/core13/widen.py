"""Choose the free third cut along any high-port line, at the tree root or deeper."""
from assemble import raw,auto,replace,header
from pack import packed
import sys

def build(kind):
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V10.cpp').read_text(encoding='utf8')
    s=s[:s.index('// Three cuts h,i,j')] + header('core13/spokes.hpp') + s[s.index('bool reachPorts;'):]
    a=s.index('        neighbors(node.h,extent,take);')
    b=s.index('        if(width) others',a)
    if kind=='pivot':
        code='''        neighbors(node.h,extent,take);
        if(!width && !at){
            spokes<false>(node.h,5,extent,take);
            spokes<true>(node.h,5,extent,take);
        }
'''
    elif kind=='joint':
        code='''        if(reachPorts && extent<0)extent=7;
        neighbors(node.h,extent,take);
        if(!width && (!at||reachPorts)){
            int degree=reachPorts?3:5;
            spokes<false>(node.h,degree,extent,take);
            spokes<true>(node.h,degree,extent,take);
        }
'''
    elif kind=='cheap':
        code='''        neighbors(node.h,extent,take);
        if(!width && !at && extent>0){
            spokes<false>(node.h,3,extent,take);
            spokes<true>(node.h,3,extent,take);
        }
'''
    else:raise KeyError(kind)
    return s[:a]+code+s[b:]

if __name__=='__main__':
    name,kind=sys.argv[1:3]
    s=build(kind)
    data=packed(s,name)
    print(name,len(data),len(data)+data.count(b'\n'))
    with (raw/(name+'.cpp')).open('x',encoding='utf8') as f:f.write(s)
