from network import *
def code():
    return (HERE/'circulation.hpp').read_text()+'\n'+(HERE/'coupon.hpp').read_text()
def probe():
    s=parent()
    prog='#define CALENDAR_ASSERT\n'+s[:s.index('namespace Learn')]+s[s.index('namespace Trim'):s.index('int main(){')]+code()+'\n'+(HERE/'coupon_probe.cpp').read_text()
    exe,meta=compile_program('coupon_probe',prog)
    out=[];cpu0=0;peak=0
    for ix,c in enumerate(sorted(set(r['case'] for r in readcsv(PUBLIC/'effects.csv')))):
        if (WORK/'stop.flag').exists() or memory()<2100:raise SystemExit('resource stop')
        raw,a=states(c)
        blob=raw+b'\n'+('\n'.join(' '.join(map(str,s)) for s in a)+'\n').encode()
        p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        try:x,err=p.communicate(blob,timeout=5.)
        except subprocess.TimeoutExpired:
            p.kill();p.communicate();raise
        assert not p.returncode and not err,(c,p.returncode,err)
        cpu,rss=telemetry(p);cpu0+=cpu;peak=max(peak,rss)
        items=np.fromstring(x.decode(),dtype=float,sep=' ').reshape(3,24,7,12)
        for stage in range(3):
            for mode in range(7):
                b=items[stage,:,mode];target=b[b[:,3]>0]
                if not len(target):
                    out.append(dict(case=c,stage=stage,mode=mode,sampled=24,hits=0,qualified=0,multi=0,benefit=0,raw=0,est=0,new=0,opens=0,moves=0))
                    continue
                ok=target[:,9]>-.25
                out.append(dict(case=c,stage=stage,mode=mode,sampled=24,hits=len(target),qualified=int(ok.sum()),multi=int((ok&(target[:,5]>1)).sum()),benefit=int((target[:,8]>1e-10).sum()),raw=target[:,8].sum(),est=target[:,9].sum(),new=target[:,4].sum(),opens=target[:,6].sum(),moves=target[:,5].sum()))
        if ix%16==15:print(ix+1,'graphs',cpu0,peak,flush=True)
    writecsv(HERE/'coupon.csv',out)
    for stage in range(3):
        print('stage',stage)
        for mode in range(7):
            rows=[r for r in out if r['stage']==stage and r['mode']==mode]
            total=lambda key:sum(r[key] for r in rows)
            print(mode,*(int(total(k)) for k in ['hits','qualified','multi','benefit']),*(round(total(k)/total('hits'),3) for k in ['raw','est','new','moves','opens']))
    print('cpu',cpu0,'harness',time.process_time())
if __name__=='__main__':probe()
