"""Shorten trusted CF2291A C++ files and compare optimized assembly before saving."""
from pathlib import Path
import sys
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
import re, subprocess as sp, hashlib
from collections import Counter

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

def shorten(data,limit=65200,compact=False,single=False):
    """Use preprocessor aliases only if needed. The original identifier,
    not a new mangled name, is emitted by the C++ preprocessor."""
    if len(data)+data.count(b'\n')<=limit:return data
    lines=data.decode().splitlines()
    last=max(i for i,line in enumerate(lines)if line.startswith('#include'))
    body='\n'.join(lines[last+1:])+'\n'
    # Keep strings/characters and preprocessing directives intact. Contest
    # sources use ordinary literals. No stringification in generated code.
    pat=re.compile(r'''^#.*$|"(?:[^"\\]|\\.)*"|'(?:[^'\\]|\\.)*'|\b[a-zA-Z_]\w*\b''',re.M)
    counts=Counter(m.group() for m in pat.finditer(body) if m.group()[0].isalpha())
    width=2 if compact else 3
    candidates=sorted(counts,key=lambda i:(-(len(i)-width)*(counts[i]-1),i))
    spare=((('' if compact else 'z')+c+j) for c in 'QJXZKWVUYPGNFTH' for j in '0123456789abcdefghijklmnopqrstuvwxyz')
    names=iter(x for x in spare if x not in counts)
    aliases={}
    size=len(data)+data.count(b'\n')
    if single:
        # Only unused, ordinary letters. Never change a directive, a string
        # or a character literal. Compile and compare full assembly as usual.
        unused=[c for c in 'EFGJQRSTUVXYZ' if c not in counts]
        for x,name in zip((x for x,_ in counts.most_common() if len(x)>width),unused):
            if size<=limit:break
            aliases[x]=name
            size-=(len(x)-1)*counts[x]-(len(x)+12)
    for x in candidates:
        if size<=limit:break
        if x in aliases:continue
        saving=(len(x)-width)*counts[x]-(len(x)+11+width)
        if saving<=0:continue
        aliases[x]=next(names)
        size-=saving
    prefix=lines[:last+1]+[f'#define {tag} {x}' for x,tag in aliases.items()]
    output='\n'.join(prefix)+'\n'+pat.sub(lambda m:aliases.get(m.group(),m.group()),body)
    return output.encode()

def assembly(data,level):
    return sp.check_output(['g++','-x','c++','-std=gnu++23','-DNDEBUG',level,'-S','-o','-','-'],
                           input=data,timeout=120)

if __name__=='__main__':
    source=(auto/'solvers'/(source_name(sys.argv[1]))).read_text(encoding='utf-8')
    path=auto/'solvers'/(source_name(sys.argv[2]))
    result=packed(source,sys.argv[2])
    if len(result)+result.count(b'\n')>65535:
        data=result
        result=shorten(data)
        if len(result)+result.count(b'\n')>65535:result=shorten(data,compact=True)
        if len(result)+result.count(b'\n')>65535:result=shorten(data,compact=True,single=True)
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
