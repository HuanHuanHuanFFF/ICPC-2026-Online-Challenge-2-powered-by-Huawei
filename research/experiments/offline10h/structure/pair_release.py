"""Create an unindexed single-file test in the ignored structural lab only."""
from trials import *
import lookfast,re
def parent_release():
    # Require the existing build cache, so importing lab will not create any external directory.
    for p in [WORK.parent/'src',WORK.parent/'bin',OLD/'src/AL262.cpp']:
        assert p.exists(),p
    sys.path.insert(0,str(HERE.parent))
    import publish
    assert sha(publish.file('V208'))=='646c12a9f2d234679edda457382c32cb820996274be2479d721e1545f1060487'
    return publish
def compact_spaces(data):
    out=[]
    for line in data.splitlines():
        if not line.startswith(b'#') and b'"' not in line and b"'" not in line:
            line=re.sub(rb'(?<=[;(),{}\[\]?:]) +| +(?=[;(),{}\[\]?:])',b'',line.strip())
        out.append(line)
    return b'\n'.join(out)+b'\n'
def production(retain):
    p=parent_release();raw=p.full('V208').decode()
    result=lookfast.integrate(raw,retain).encode()
    build=p.pack(result)
    if p.size(build)>65535:build=compact_spaces(build)
    return result,build
def codegen(data,opts):
    cmd=[os.getenv('CXX','g++'),'-x','c++','-std=gnu++23','-DNDEBUG',*opts,'-']
    return subprocess.check_output(cmd,input=data,stderr=subprocess.PIPE,timeout=150.,creationflags=PRIO)
def test(retain,asm=False,maker=production,name='pair'):
    p=parent_release()
    data,source=maker(retain)
    h=lambda s:hashlib.sha256(s).hexdigest()
    print('toll',retain,'raw',p.size(data),'packed',p.size(source),'sha',h(source),flush=True)
    assert p.size(source)<=65535 and source.isascii()
    assert not any(k in source for k in (b'fopen(',b'getenv(',b'cuda',b'system(',b'freopen('))
    a,b=[p.hash_tokens(codegen(x,['-E','-P'])) for x in (data,source)]
    assert a==b,(a,b)
    stats=dict(retain=retain,raw_sha=h(data),lf=len(source),crlf=p.size(source),source_sha=h(source),expansion=a)
    if asm:
        x,y=(h(codegen(k,['-O2','-S','-o','-'])) for k in (data,source))
        assert x==y,(x,y)
        stats['assembly']=x
        exe,meta=compile_program(name+'_208_'+str(int(retain)),source.decode('ascii'));stats['exe']=meta['binary']
        stats['cc']=meta['compiler']
        writecsv(HERE/(name+'-build-'+str(int(retain))+'.csv'),[stats])
    print(stats)
if __name__=='__main__':test(bool(int(sys.argv[1])),len(sys.argv)>2)
