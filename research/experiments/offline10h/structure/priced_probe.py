from counter import *
from temporal_lift import certfile
TAGS='base init init_lift moved moved_lift lift0 lift drift anti_init anti_moved_lift anti_lift ent anti_ent signed'.split()
def program():
    base=parent()
    s=(HERE/'fork.cpp').read_text()
    s=one(s,'int main(){','int main(int argc,char** argv){')
    s=one(s,'read();Trim::run();','read();Tariff::input(argv[1]);Trim::run();')
    s=one(s,'initW();auto& a=','initW();Tariff::prepare();auto& a=')
    s=one(s,'finish,change;','finish,change; double extra[Tariff::K];')
    s=one(s,'==21*sizeof(double)','==(21+Tariff::K)*sizeof(double)')
    s=one(s,'t.other=double(q.b!=q.c);t.tail=val;','t.other=double(q.b!=q.c);t.tail=val;Tariff::offer(q,t.extra);break;')
    s=one(s,'epoch=arcHistory;','epoch=arcHistory;Tariff::beta=r.beta;')
    return '#ifdef _WIN32\n#include <fcntl.h>\n#include <io.h>\n#endif\n'+base[:base.index('int main(){')]+header()+'\n'+(HERE/'priced_probe.hpp').read_text()+'\n'+s
def prices(c,r):
    path=WORK.parent/'ports'/('priced64_'+c+'.npz')
    assert sha(path)==json.loads(path.with_suffix('.json').read_text())['out']['sha']
    add=certfile(SimpleNamespace(name=c),r)
    assert sha(add)==r['sha']
    dest=WORK/'condition.bin'
    with np.load(path) as orig,np.load(add) as q,dest.open('wb') as f:
        n=len(orig['u'])-1
        idx=np.r_[n,0:n]
        for key in ['L','R']:orig[key][idx][:,idx].astype('i8').tofile(f)
        for key in ['P','Q']:q[key][idx].astype('i8').tofile(f)
        for key in ['u','v']:orig[key][idx].astype('i8').tofile(f)
    return dest
from types import SimpleNamespace
def probe():
    exe,meta=compile_program('priced_probe',program())
    dt=np.dtype([('stage','<i4'),('rep','<i4'),('a','<f8',(3,2,len(COLUMNS)+len(TAGS)))])
    out=[];usage=[];cpu0=0.
    for ix,r in enumerate(readcsv(HERE/'priced64.csv')):
        c=r['case']
        if (WORK/'stop.flag').exists() or memory()<2100:raise SystemExit('resource stop')
        path=prices(c,r)
        raw,a=states(c)
        blob=raw+b'\n'+('\n'.join(' '.join(map(str,s)) for s in a[:2])+'\n').encode()
        p=subprocess.Popen([str(exe),str(path)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        try:x,err=p.communicate(blob,timeout=8.)
        except subprocess.TimeoutExpired:
            p.kill();p.communicate();raise
        assert not p.returncode and not err,(c,p.returncode,err)
        cpu,rss=telemetry(p);cpu0+=cpu
        lines=np.frombuffer(x,dtype=dt)
        old=np.fromfile(WORK/'fork'/(c+'.bin'),dtype=DT)
        assert np.array_equal(lines['stage'],old['stage']) and np.array_equal(lines['rep'],old['rep'])
        assert np.array_equal(lines['a'][:,:,:,:17],old['a'][:,:,:,:17]),c
        assert (np.ptp(lines['a'][:,:,:,21:],axis=1)==0.).all()
        play=lines['a'][:,0,:,21:]
        y=old['a'][:,:,:,INDEX['peak']].mean(axis=1)
        goal=y[:,1]-y[:,0]
        h=old['a'][:,0,:,0]
        for phase in [0,1,2]:
            sel=lines['stage']==phase if phase!=2 else np.ones(len(goal),bool)
            for i,tag in enumerate(TAGS):
                pick=h[:,1]+play[:,1,i]>h[:,0]+play[:,0,i]
                t=goal[sel]*pick[sel]
                out.append(dict(case=c,stage=phase,policy=tag,rows=int(sel.sum()),rate=float(pick[sel].mean()),effect=t.mean(),gain=(t>0).mean(),loss=(t<0).mean()))
        usage.append(dict(case=c,cpu=cpu,peak=rss,lines=len(lines),source=meta['source']))
        if ix%16==15:print(ix+1,cpu0,flush=True)
    writecsv(HERE/'priced-branch.csv',out);writecsv(HERE/'priced-time.csv',usage)
    print('cpu',cpu0,'harness',time.process_time())
def summary():
    data=readcsv(HERE/'priced-branch.csv')
    for tag in TAGS:
        print(tag,end=' ')
        for stage in [0,1,2]:
            rows=[r for r in data if r['policy']==tag and int(r['stage'])==stage]
            print(round(statistics.mean(float(r['effect']) for r in rows),5),end=' ')
        print('swap',round(statistics.mean(float(r['rate']) for r in rows),5),'wins',sum(float(r['effect'])>0 for r in rows))
if __name__=='__main__':
    if len(sys.argv)==1:probe()
    summary()
