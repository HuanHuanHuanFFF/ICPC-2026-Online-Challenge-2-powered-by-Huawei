"""Build the tested optimization from AL262. Write outside the index under this lane only."""
from labfast import *
import re
def fold(s):
    # Merge after punctuation only, not inside a #directive or a line with a comment.
    assert '//' not in s and '/*' not in s and '__LINE__' not in s
    lines=[]
    for j,line in enumerate(s.splitlines(),1):
        if 'assert(' in line:lines.append('#line '+str(j))
        if (lines and not lines[-1].startswith('#') and not line.startswith('#')
            and lines[-1].endswith((';','{','}',',')) and len(lines[-1])+len(line)<680):
            lines[-1]+=line
        else:lines.append(line)
    return '\n'.join(lines)+'\n'
def candidate(name,compact=True):
    s=patch(al(),name)
    if compact:s=fold(s)
    blob=s.encode('ascii')
    if compact:assert len(blob)+blob.count(b'\n')<=65535
    return blob
def compiler(branch,args):
    body=WORK/'source.cpp'
    body.write_bytes(branch)
    with body.open('rb') as f:
        st,data,err=run(['g++','-std=gnu++23','-O2','-x','c++',*args,'-'],f,{},'cc',60)
    if err:print(err[:280])
    return data
def validate(name,asm=False):
    raw=candidate(name,False);blob=candidate(name)
    def digest(data):return hashlib.sha256(data).hexdigest()
    e0,e1=(compiler(data,['-E','-P']) for data in (raw,blob))
    # Whitespace can join two distinct tokens. Restrict this validation to the safe punctuation above.
    def compact(data):return re.sub(rb'(?<=[;{},])\s+',b'',data)
    assert compact(e0)==compact(e1)
    meta=dict(name=name,input=PARENT,raw=digest(raw),compressed=digest(blob),lf=len(blob),crlf=len(blob)+blob.count(b'\n'),tokens=digest(compact(e0)))
    if asm:
        a,b=(compiler(data,['-S','-o','-']) for data in (raw,blob))
        assert a==b
        meta['assembly']=digest(a)
    q=WORK/(name+'-single.cpp');q.write_bytes(blob)
    f=WORK/(name+'-single.exe')
    run(['g++','-std=gnu++23','-O2',str(q),'-o',str(f)],subprocess.DEVNULL,{},'cc',55)
    meta['binary']=sha(f)
    print(meta)
    report([meta],HERE/('source-'+name+'.csv'))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('name');p.add_argument('--asm',action='store_true')
    a=p.parse_args();validate(a.name,a.asm)
