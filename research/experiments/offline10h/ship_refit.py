"""Production-only variant of T46, no telemetry. V212 was a size probe on a different parent."""
from lab import *
import publish,factored,refit
def full():
    parent=publish.file('V211')
    assert sha(parent)=='5ddb45d8d1ac6c90ba8addcb79dd54fe3b3c38d0b8823b32166146365f49157f'
    raw=publish.full('V211').decode()
    ref=refit.header()
    for a,b in [('int style,paths,refined,passes;',''),
                ('paths++;',''),('passes++;',''),('refined++;',''),
                ('if(style&&refit())','if(refit())'),
                ('a<=int(style==2)','a<2'),('!a&&style==2&&','!a&&')]:
        ref=one(ref,a,b)
    return one(raw,factored.patch(publish.lattice_release.header()),ref).encode()
if __name__=='__main__':
    from atlas import atlas
    raw=full();s=atlas(raw)
    print(len(raw),len(s),publish.size(s),build.sha(s))
