"""One inspection of each terminal in the fixed development archive. No search is rerun."""
from labfast import *
import struct
def prepare():
    oracle={}
    dest=WORK/'whole.in'
    with dest.open('w') as file:
        for p in sorted((OLD/'runs'/'ref').glob('dev*-*__AL262__5__7189214737.json')):
            a=json.loads(p.read_text());name=a['case']
            b=json.loads((p.parent/(name+'__AL262__100__6067990547.json')).read_text())
            assert a['input_sha']==b['input_sha']==sha(OLD/'cases'/(name+'.in'))
            n=len(a['order']);assert len(b['order'])==n
            tape=p.with_suffix('.trz');assert sha(tape)==a['trace_sha']
            raw=zlib.decompress(tape.read_bytes());width=26+n*2
            assert len(raw)==a['events']*width
            j=max(i for i in range(a['events']) if struct.unpack_from('<d',raw,i*width)[0]<=.44)
            warm=struct.unpack_from('<'+str(n)+'H',raw,j*width+26)
            print(name,n,file=file);print('warm',*warm,file=file)
            print('short',*a['order'],file=file);print('long',*b['order'],file=file)
            oracle[name,'short']=a;oracle[name,'long']=b
    assert len(oracle)==128
    return dest,oracle
def test():
    begin=time.process_time()
    p,z=prepare()
    exe=WORK/'whole.exe'
    run(['g++','-O3','-std=gnu++23',str(HERE/'whole.cpp'),'-o',str(exe)],subprocess.DEVNULL,{},'cc',10)
    with p.open('rb') as f:st,out,err=run([str(exe)],f,{},'p18',9)
    (HERE/'positive.csv').write_bytes(b'case,stage,x,b,d,dg,de,dc\n'+err.replace(b'\r\n',b'\n'))
    f=HERE/'whole.csv';f.write_bytes(out.replace(b'\r\n',b'\n'))
    rows=read(f);assert len(rows)==192
    for r in rows:
        if r['stage']=='warm':continue
        j=z[r['case'],r['stage']]
        assert int(r['fee'])==j['cost'] and int(r['quality'])==round(1000*j['quality'])
        assert int(r['risk'])==round(1000*j['E']) and abs(float(r['initial'])-j['score'])<1e-8
    for s in ['warm','short','long']:
        d=[r for r in rows if r['stage']==s]
        print(s,len(d),*(sum(int(r[k]) for r in d) for k in ['structural','legal','positive_tangent','improving','near_zero']),
             sum(float(r['delta'])>0 for r in d),sum(float(r['delta']) for r in d),statistics.median(float(r['scan_us']) for r in d))
    print(st,'charged',cost(),'controller',time.process_time()-begin)
if __name__=='__main__':test()
