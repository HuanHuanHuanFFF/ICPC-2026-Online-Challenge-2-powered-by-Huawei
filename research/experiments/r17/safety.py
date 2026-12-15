"""V166 plus Q3 legal alternate retention, Q5 first feasible preservation, and exact cut rotation rescue."""
from prepare import a,r,source,sha
from pathlib import Path
from zipfile import ZipFile
replay=r/'main'
s=(replay/'Reserve166.cpp').read_text(encoding='utf8')
assert sha(replay/'Reserve166.cpp')=='ca980b8347aa12dcca93e039f688450423be89c6245c7d29bc7c64b7cf672c65'
with ZipFile(replay/'pro-q5.zip') as f:
    for name in ('barrier500','lost500'):
        raw=f.read('R17-Q5/inputs/'+name+'.in')
        assert len(raw)<6000000 and raw.split(maxsplit=1)[0]==b'500'
        (replay/('q5'+name+'.in')).write_bytes(raw)
    with ZipFile(a/'q5-witness.zip','w',compression=8) as z:
        for x in replay.glob('q5*.in'):z.write(x.name if x.is_absolute() else x,x.name)
    p=f.read('R17-Q5/R17-Q5-rotation.patch').decode().splitlines()
    z='\n'.join(line[1:] for line in p if line.startswith('+') and not line.startswith('+++') and not line.startswith('+\t'))
    assert len(z)<1200 and 'rescueRotations' in z
    z=z[z.index('void rescueRotations'):]
def preserve(s):
    assert s.count('step(temp);')==1
    return s.replace('step(temp);','step(temp);\n\t\t\t\tif(t.c<=B)break; // 命中预算时立刻进入下方的合法性复核和存档。')
(replay/'KeepOnly.cpp').write_text(preserve(source(166).read_text(encoding='utf8')),encoding='utf8',newline='\n')
s=preserve(s).replace('void cheapSearch(double end) {','// 仅在缺首解时，逐一尝试每段连续自由槽的所有循环移位。\n'+z+'\nvoid cheapSearch(double end) {')
assert s.count('if(record<0) cheapSearch(end);')==1
s=s.replace('if(record<0) cheapSearch(end);','if(record<0 && seconds()<end) rescueRotations();\n\t\t\tif(record<0) cheapSearch(end);')
out=replay/'Safe166.cpp'
out.write_text(s,encoding='utf8',newline='\n')
print(sha(out),len(out.read_bytes()))
