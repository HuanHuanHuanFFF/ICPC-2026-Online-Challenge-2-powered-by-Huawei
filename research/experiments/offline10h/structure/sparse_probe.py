from counter import *
TAGS='swap k4 k8 k12 rotation8 toll8'.split()
def build():
    base=parent()
    s=(HERE/'fork.cpp').read_text()
    s=one(s,'initW();auto& a=','initW();FastReply::init();auto& a=')
    s=one(s,'finish,change;','finish,change;double best[6],tested[6];')
    s=one(s,'==21*sizeof(double)','==(21+12)*sizeof(double)')
    s=one(s,'t.other=double(q.b!=q.c);t.tail=val;',r'''t.other=double(q.b!=q.c);t.tail=val;
     for(int j=0;j<6;j++){
      FastReply::Answer h;
      h.query(r.pivot,j==0?0:j==1?4:j==3?12:8,j!=4,j==5?.3*edgeScale:0.);
      t.best[j]=h.best/edgeScale;t.tested[j]=h.count;
     }
     break;''')
    s=one(s,'Line results[3][2];','Line results[1][2];')
    s=one(s,'for(int i=0;i<3;i++){\n    uint64_t key','for(int i=0;i<1;i++){\n    uint64_t key')
    s=one(s,'fwrite(results,sizeof(Line),6,stdout);','fwrite(results,sizeof(Line),2,stdout);for(int x=0;x<4;x++)rng();')
    return '#ifdef _WIN32\n#include <fcntl.h>\n#include <io.h>\n#endif\n'+base[:base.index('int main(){')]+header()+'\n'+(HERE/'sparse.hpp').read_text()+'\n'+s
def probe():
    exe,meta=compile_program('sparse_probe',build())
    dt=np.dtype([('stage','<i4'),('rep','<i4'),('a','<f8',(2,len(COLUMNS)+12))])
    data=[];cpu0=0.
    folder=WORK/'sparse';folder.mkdir(exist_ok=True)
    for ix,r in enumerate(readcsv(HERE/'fork.csv')):
        if (WORK/'stop.flag').exists() or memory()<2100:raise SystemExit('resource stop')
        c=r['case'];raw,a=states(c)
        blob=raw+b'\n'+('\n'.join(' '.join(map(str,s)) for s in a[:2])+'\n').encode()
        p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        try:x,err=p.communicate(blob,timeout=8.)
        except subprocess.TimeoutExpired:
            p.kill();p.communicate();raise
        assert not p.returncode and not err,(c,p.returncode,err)
        cpu,rss=telemetry(p);cpu0+=cpu
        lines=np.frombuffer(x,dtype=dt)
        old=np.fromfile(WORK/'fork'/(c+'.bin'),dtype=DT)
        assert np.array_equal(lines['stage'],old['stage']) and np.array_equal(lines['rep'],old['rep'])
        assert np.array_equal(lines['a'][:,:,:17],old['a'][:,0,:,:17]),c
        table=folder/(c+'.npy')
        np.save(table,lines['a'][:,:,21:])
        data.append(dict(case=c,cpu=cpu,peak=rss,lines=len(lines),source=meta['source'],sha=sha(table)))
        if ix%16==15:print(ix+1,cpu0,flush=True)
    writecsv(HERE/'sparse.csv',data);print('child CPU',cpu0)
def analyze():
    rows=[]
    for r in readcsv(HERE/'sparse.csv'):
        c=r['case']
        x=np.fromfile(WORK/'fork'/(c+'.bin'),dtype=DT)['a'].mean(axis=1)
        y=x[:,1,INDEX['peak']]-x[:,0,INDEX['peak']]
        direct=x[:,0,1]-x[:,1,1]
        ref=np.load(WORK/'ahead'/(c+'.npy'))[:,:,0]
        test=np.load(WORK/'sparse'/(c+'.npy'))
        base=(direct+ref[:,0]-ref[:,1]<0)
        for j,tag in enumerate(TAGS):
            a=test[:,:,j]
            pick=direct+a[:,0]-a[:,1]<0
            excess=np.sum(a>ref+1e-8)
            rows.append(dict(case=c,mode=tag,tests=len(x),mean=test[:,:,j+6].mean(),best=a.mean(),full=ref.mean(),
                             same=(np.abs(a-ref)<1e-8).sum(),excess=excess,diff=(pick!=base).mean(),effect=(pick*y).mean(),control=(base*y).mean()))
    writecsv(HERE/'sparse-effect.csv',rows)
    for tag in TAGS:
        group=[r for r in rows if r['mode']==tag]
        print(tag,'mean',*(round(statistics.mean(r[k] for r in group),6) for k in ('mean','best','full','diff','effect','control')),
          'equal',sum(r['same'] for r in group),'extra',sum(r['excess'] for r in group),'wins',sum(r['effect']>0 for r in group))
    print('harness CPU',time.process_time())
if __name__=='__main__':
    if len(sys.argv)<2:probe()
    analyze()
