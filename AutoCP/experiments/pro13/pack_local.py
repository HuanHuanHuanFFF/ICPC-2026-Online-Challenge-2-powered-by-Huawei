"""Compress the standalone trial. Only publish a result after an assembly match."""
from pathlib import Path
import difflib, hashlib, re, sys
from apply import HERE, BUILD
sys.path.insert(0,str(HERE.parent/'core13'))
from pack import packed, shorten, assembly

# Use the repository's lossless macros on all definitions, including Route.

def prepare(source):
    clean=re.sub(r'#ifdef (?:VERIFY_13|TWIN_ONE|TWIN_VERIFY).*?#endif','',source,flags=re.S)
    # V20.2 contains repeated standard headers after Route's declaration.
    # Put the macro boundary before all identifiers (bits already covers these).
    clean=re.sub(r'(?m)^#include <(algorithm|limits|stdexcept|utility|vector)>\n','',clean)
    return shorten(packed(clean,'P13'),limit=65200,compact=True,single=True)

if __name__=='__main__':
    src=(BUILD/sys.argv[1]).read_bytes()
    compact=prepare(src.decode())
    print('LF',len(compact),'CRLF',len(compact)+compact.count(b'\n'),flush=True)
    a=assembly(src,'-O2')
    b=assembly(compact,'-O2')
    if a!=b:
        print(*list(difflib.unified_diff(a.decode().splitlines(),b.decode().splitlines()))[:22],sep='\n')
        raise RuntimeError('assembly mismatch')
    assert len(compact)+compact.count(b'\n')<=65535
    with (BUILD/sys.argv[2]).open('xb') as out:out.write(compact)
    print('same assembly',hashlib.sha256(a).hexdigest(),'source',hashlib.sha256(compact).hexdigest())
