from network import *
import entropic
def header():
    return one(entropic.setup(),'} m;','} m;\n'+(HERE/'edgeflow.hpp').read_text()+'\n')
def probe():
    base=parent()
    pre=base[:base.index('namespace Learn')]+base[base.index('namespace Trim'):base.index('int main(){')]+header()+'\n'
    exe,meta=compile_program('flow_small',pre+(HERE/'flow_small.cpp').read_text())
    print(subprocess.check_output([str(exe)],timeout=10.,creationflags=PRIO).decode().strip())
    exe,meta=compile_program('edge_profile',pre+(HERE/'edge_profile.cpp').read_text())
    out=[];cpu0=0;peak=0
    for ix,c in enumerate(sorted(set(r['case'] for r in readcsv(PUBLIC/'effects.csv')))):
        if (WORK/'stop.flag').exists() or memory()<2100:raise SystemExit('resource stop')
        raw,a=states(c)
        blob=raw+b'\n'+('\n'.join(' '.join(map(str,s)) for s in [a[0],a[-1]])+'\n').encode()
        p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        try:x,err=p.communicate(blob,timeout=6.)
        except subprocess.TimeoutExpired:
            p.kill();p.communicate();raise
        assert not p.returncode and not err,(c,p.returncode,err)
        cpu,rss=telemetry(p);cpu0+=cpu;peak=max(peak,rss)
        keys='arm ok dt edges pre post worst mismatch price dyn drift mae leak'.split()
        for row in x.splitlines():
            nums=list(map(float,row.split()))
            assert len(nums)==len(keys) or nums[1]==0,(c,row)
            out.append(dict(case=c,**dict(zip(keys,nums))))
        if ix%16==15:print(ix+1,'graphs',cpu0,peak,flush=True)
    writecsv(HERE/'edge-entropy.csv',sorted(out,key=lambda x:-x['ok']))
    for name,pred in [('all',lambda c:True),('loop',lambda c:'geom' in c or 'cluster' in c),('rest',lambda c:'geom' not in c and 'cluster' not in c)]:
        for mode in range(6):
            rows=[r for r in out if r['arm']==mode and r['ok'] and pred(r['case'])]
            print(name,mode,len(rows),*(round(statistics.mean(r[k] for r in rows),4) for k in ['dt','pre','post','worst','mismatch','price','dyn','drift','mae','leak']))
    print('cpu',cpu0,'harness',time.process_time())
if __name__=='__main__':probe()
