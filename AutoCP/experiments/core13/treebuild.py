"""Place a frozen B2 continuation tree inside the V8.2 prefix/guard shell."""
from assemble import raw,auto,replace
from pack import packed
import hashlib,sys

def strip_probe(s):
    inside=0
    out=[]
    for line in s.splitlines(keepends=True):
        if line.startswith('#ifdef DEFECT_PROBE'):
            inside+=1
        elif inside and line.startswith('#endif'):
            inside-=1
        elif not inside:
            out.append(line)
    assert not inside
    return ''.join(out)

def make():
    s=(auto/'CF2291A_v8_2.cpp').read_text(encoding='utf8')
    path=raw.parent/'relay13'/'candidateB2.cpp'
    assert hashlib.sha256(path.read_bytes()).hexdigest()=='dc1669828183d5b8bb467da6c9f04057f7dca430dffaaccf60d612e1f1568efa'
    def defect(src):
        return src[src.index('namespace defect {'):src.index('} // namespace defect')]
    d=strip_probe(defect(path.read_text(encoding='utf8')))
    s=replace(s,defect(s),d)
    s=replace(s,'defect::run(until(routeEnd),0.43,0.035,16,policy.bridgeWidth);',
              'defect::campaign(until(routeEnd),policy.bridgeWidth);')
    return s

def write(s,name,formal=False):
    dest=(auto/('CF2291A_'+name+'.cpp') if formal else raw/(name+'.cpp'))
    s='// CF2291A - '+name+' - branch-queue search with an unpaid edge\n'+s.split('\n',1)[1]
    with dest.open('xb') as f:f.write(s.encode())
    data=packed(s,name)
    print(dest.name,'bytes',len(s.encode()),'packed+CR',len(data)+data.count(b'\n'))

if __name__=='__main__':
    write(make(),sys.argv[1],'--compete' in sys.argv)
