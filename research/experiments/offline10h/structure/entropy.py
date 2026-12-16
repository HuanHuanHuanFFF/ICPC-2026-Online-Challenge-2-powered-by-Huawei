from network import *
def experiment():
    base=parent()
    pre=base[:base.index('namespace Learn')]+base[base.index('namespace Trim'):base.index('int main(){')]
    pre+=(HERE/'bridge.hpp').read_text()+'\n'+(HERE/'bridge_audit.hpp').read_text()+'\n'
    exe,meta=compile_program('bridge_small',pre+(HERE/'bridge_small.cpp').read_text())
    print(subprocess.check_output([str(exe)],timeout=10.,creationflags=PRIO).decode().strip())
    exe,meta=compile_program('bridge_profile',pre+(HERE/'bridge_profile.cpp').read_text())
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
        keys='mode ok edges prep dt pre post worst repeat old_mae mae abs_charge abs_gauge drift auc_base auc_price auc_both auc_snapshot'.split()
        for row in x.splitlines():
            nums=list(map(float,row.split()))
            assert len(nums)==len(keys) or nums[1]==0,(c,row)
            out.append(dict(case=c,**dict(zip(keys,nums))))
        if ix%8==7:print(ix+1,'graphs',cpu0,peak,flush=True)
    writecsv(HERE/'entropy.csv',sorted(out,key=lambda x:-x['ok']))
    for mode in range(5):
        rows=[r for r in out if r['mode']==mode and r['ok']]
        print(mode,len(rows),{k:round(statistics.mean(r[k] for r in rows if r[k]>=0),5) for k in keys[2:]})
    print('cpu',cpu0,'harness',time.process_time())
if __name__=='__main__':experiment()
