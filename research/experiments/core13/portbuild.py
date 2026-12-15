"""Only activate long port-pair triangles when most jobs can be adjacent."""
from assemble import raw,auto,replace,header
import sys

def extend(s,k=8,trigger=.80):
    s=replace(s,'constexpr int maxNodes=36;',header('core13/arcpair.hpp')+'\nconstexpr int maxNodes=36;')
    return replace(s,'        neighbors(node.h,extent,take);',f'''        neighbors(node.h,extent,take);
        if(!width && globalSearch::numArcs > {trigger} * n * (n-1))
            arcpair(node.h,{k},-extent,take);''')

if __name__=='__main__':
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V9.cpp').read_text(encoding='utf8')
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(extend(s))
