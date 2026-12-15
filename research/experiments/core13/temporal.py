"""Test only the credit update inside the priced, constrained part of search."""
from assemble import auto,raw,replace
from tdlearn import inject
from pack import packed
import sys

def make(method):
    s=inject((auto/'solvers'/'CF2291A-Relay-Search-Astra-V11.cpp').read_text(encoding='utf8'))
    s=replace(s,'int method;',f'constexpr int method={method};')
    s=replace(s,'long long examples,returned,hotCounts;\ndouble changeSum;\n','')
    s=replace(s,'if(method){\n            int x=cur.a[node.h]', 'if constexpr(tilted){\n            int x=cur.a[node.h]')
    s=replace(s,'        ++examples;\n','')
    s=replace(s,'        changeSum+=abs(fresh-a.credit);returned+=fresh<a.credit;hotCounts+=q.actual>q.base;\n','')
    return s

if __name__=='__main__':
    s=make(int(sys.argv[2]))
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(s)
    data=packed(s,sys.argv[1])
    print('size',len(data)+data.count(b'\n'))
