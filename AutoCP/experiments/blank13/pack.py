"""Single-file build of the final research prototype."""
from pathlib import Path
import re,hashlib
src=Path(__file__).parent
def include(name):
    s=(src/name).read_text(encoding='utf-8')
    s=re.sub(r'^#ifndef [A-Z]+_LIB\n.*?\n\}\n#endif\s*$', '', s,flags=re.S|re.M)
    s=re.sub(r'^#include "(\w+\.cpp)"$',lambda m:include(m.group(1)),s,flags=re.M)
    return s
text=include('final.cpp')
for name in ['void search(){','void relax(double until){','void run(double until){\n reset();prepare();braid::setup();']:
    i=text.index(name)
    j=text.index('\n}\n',i)
    text=text[:i]+text[j+3:]
assert text.count('int main(')==1
dst=Path('build/cf2291/blank13/standalone.cpp')
dst.write_bytes(text.encode())
print(dst,hashlib.sha256(dst.read_bytes()).hexdigest())
