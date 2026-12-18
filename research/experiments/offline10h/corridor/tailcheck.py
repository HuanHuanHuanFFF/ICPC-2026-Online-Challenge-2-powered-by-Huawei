from scan import *
import struct
def pack():
    folder=out/'c43';folder.mkdir(exist_ok=True)
    rows=[r for r in read(field/'runs.csv') if r['version']=='AL262' and r['seconds']=='5']
    for c in sorted(set(r['case'] for r in rows)):
        sub=sorted((r for r in rows if r['case']==c),key=lambda x:int(x['seed']))
        inst=(old/'cases'/(c+'.in')).read_bytes();n=int(inst[:10].split()[0]);sig=sha(inst)
        with open(folder/(c+'.bin'),'wb') as f:
            for r in sub:
                p=old/'runs/ref'/('__'.join(r[k] for k in ('case','version','seconds','seed'))+'.trz')
                data=p.read_bytes();assert sha(data)==r['trace_sha'] and sig==r['input_sha']
                arr=np.frombuffer(zlib.decompress(data),dtype=np.dtype([('t','<f8'),('loops','<i8'),('work','<i8'),('phase','<u2'),('a','<u2',n)]))
                x=arr['a'][-40:];f.write(struct.pack('<i',len(x)));f.write(x.tobytes())
def check():
    a={(r['case'],r['run']):r for r in read(out/'c41.csv') if r['cutoff']=='5.000' and r['limit']=='32'}
    b=read(out/'c43.csv')
    assert len(a)==len(b)==320
    for r in b:
        v=a[r['case'],r['run']]
        assert abs(float(v['score'])-float(r['score']))<1.e-8
        assert abs(float(v['actual'])-float(r['root']))<1.e-8
    ns=np.array([float(r['ns']) for r in b])
    val=np.array([float(r['delta']) for r in b])
    print('C41/C43',len(b),np.mean(val),np.sum(val>1.e-8),np.quantile(ns,[.5,.95,1.])/1e3,np.mean(ns)/1e3)
if __name__=='__main__':
    if '--pack' in sys.argv:pack()
    else:check()
