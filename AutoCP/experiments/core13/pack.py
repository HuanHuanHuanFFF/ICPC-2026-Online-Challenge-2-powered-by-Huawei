"""Shorten trusted CF2291A C++ files and compare optimized assembly before saving."""
from pathlib import Path
import sys, re, subprocess as sp, hashlib

auto=Path(__file__).resolve().parents[2]
def packed(data, version):
    a=['// CF2291A | https://codeforces.com/contest/2291/problem/A | '+version]
    for line in data.splitlines():
        line=line.strip()
        if line.startswith('//') or not line:continue
        if '//' in line:
            assert '"' not in line and "'" not in line,line
            line=line.partition('//')[0].rstrip()
        if not line.startswith('#') and '"' not in line and "'" not in line:
            line=re.sub(r'(?<=[^\w.]) +| +(?=[^\w.])','',line)
        a.append(line)
    data=('\n'.join(a)+'\n').encode()
    if len(data)+len(a)>65535:
        lines=[a[0]]
        for line in a[1:]:
            if (not line.startswith('#') and not lines[-1].startswith(('#','//'))
                and lines[-1].endswith((';','{','}',',',':')) and len(lines[-1])+len(line)<480):
                lines[-1]+=line
            else:lines.append(line)
        data=('\n'.join(lines)+'\n').encode()
    return data

def assembly(data,level):
    return sp.check_output(['g++','-x','c++','-std=gnu++23','-DNDEBUG',level,'-S','-o','-','-'],
                           input=data,timeout=120)

if __name__=='__main__':
    source=(auto/('CF2291A_'+sys.argv[1]+'.cpp')).read_text(encoding='utf-8')
    path=auto/('CF2291A_'+sys.argv[2]+'.cpp')
    result=packed(source,sys.argv[2])
    print(len(result),'bytes',flush=True)
    assert len(result)+result.count(b'\n')<=65535
    for level in ('-O2',):
        a=assembly(source.encode(),level)
        b=assembly(result,level)
        if a!=b:
            import difflib
            print(*list(difflib.unified_diff(a.decode().splitlines(),b.decode().splitlines()))[:35],sep='\n')
            raise ValueError('Assembly mismatch')
        print(level,hashlib.sha256(a).hexdigest(),'same assembly')
    with path.open('xb') as f:f.write(result)
    print(path.name,hashlib.sha256(result).hexdigest())
