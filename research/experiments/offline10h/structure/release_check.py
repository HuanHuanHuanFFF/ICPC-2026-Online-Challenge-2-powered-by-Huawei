"""Local smoke check of a previously generated one-file artifact, never a submission."""
from trials import *
def check(name,mode):
    meta=readcsv(HERE/f'{name}-build-{mode}.csv')
    assert len(meta)==1
    ref=meta[0]
    base=WORK/f'{name}_208_{mode}'
    cpp=base.with_suffix('.cpp');exe=base.with_suffix('.exe')
    assert sha(cpp)==ref['source_sha'] and sha(exe)==ref['exe']
    assert ref['assembly'] and ref['expansion'] and int(ref['crlf'])<=65535
    out=[]
    for c in ('dev0-blocky480','dev0-sparse500'):
        if memory()<2100 or (WORK/'stop.flag').exists():raise SystemExit('resource stop')
        h,z,raw=load(c)
        t=time.perf_counter()
        p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        try:x,err=p.communicate(raw,timeout=5.)
        except subprocess.TimeoutExpired:
            p.kill();p.communicate();raise
        elapsed=time.perf_counter()-t
        assert not p.returncode and not err,(p.returncode,err)
        cpu,rss=telemetry(p)
        score=bench.inspect(z,x)
        assert score['status']=='ok'
        r=dict(case=c,input_sha=h,output_sha=hashlib.sha256(x).hexdigest(),source=ref['source_sha'],
               binary=ref['exe'],wall=elapsed,cpu=cpu,peak=rss,**score)
        out.append(r)
        print(c,r['score'],r['wall'],r['cpu'],r['peak'],flush=True)
    writecsv(HERE/f'{name}-smoke-{mode}.csv',out)
if __name__=='__main__':check(sys.argv[1],int(sys.argv[2]))
