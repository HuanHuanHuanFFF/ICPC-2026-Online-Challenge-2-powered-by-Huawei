from tracepop import *
def solve(label):
    loc=out/label;loc.mkdir(exist_ok=True)
    rows=[r for r in read(field/'runs.csv') if r['version']=='AL262' and r['seconds']=='5']
    assert len(rows)==320
    for case in sorted(set(r['case'] for r in rows)):
        dst=loc/(case+'.csv')
        if dst.exists() and len(read(dst))==60:continue
        sub=sorted((r for r in rows if r['case']==case),key=lambda x:int(x['seed']))
        raw=(old/'cases'/(case+'.in')).read_bytes();n=int(raw[:10].split()[0]);sig=sha(raw)
        tmp=out/'one-trace.bin'
        with tmp.open('wb') as f:
            f.write(struct.pack('<i',len(sub)))
            for r in sub:
                p=old/'runs/ref'/('__'.join(r[k] for k in ['case','version','seconds','seed'])+'.trz')
                data=p.read_bytes()
                assert sha(data)==r['trace_sha'] and sig==r['input_sha']
                arr=np.frombuffer(zlib.decompress(data),dtype=np.dtype([('t','<f8'),('loops','<i8'),('work','<i8'),('phase','<u2'),('a','<u2',n)]))
                assert len(arr)==int(r['events'])
                f.write(struct.pack('<i',len(arr)))
                outarr=np.empty(len(arr),dtype=np.dtype([('t','<f8'),('a','<u2',n)]))
                outarr['t']=arr['t'];outarr['a']=arr['a']
                f.write(outarr.tobytes())
        assert not run([str(out/'self.exe'),str(out/'AL262-roots'/(case+'.bin')),str(tmp),case,str(dst)],65)
def report(label):
    rows=[]
    for f in sorted((out/label).glob('dev*.csv')):rows+=read(f)
    assert len(rows)==3840
    ans=[]
    for t in ['5.000','4.980']:
        for k in [8,32,64,128,256,0]:
            v=[r for r in rows if r['cutoff']==t and int(r['limit'])==k]
            val=lambda key:np.array([float(r[key]) for r in v])
            s=val('gross');net=val('replay')
            d=dict(time=t,k=k,n=len(v),ok=val('valid').sum(),gross=s.mean(),benefit=net.mean(),wins=(s>1e-8).sum(),positive=(net>1.e-8).sum(),negative=(net<-1.e-8).sum(),meanus=val('ns').mean()/1000,p95=np.quantile(val('ns'),.95)/1000)
            ans.append(d);print(*(round(t,7) if isinstance(t,float) else t for t in d.values()))
    save(out/(label+'-summary.csv'),ans);save(out/(label+'.csv'),rows)
if __name__=='__main__':
    if '--make' in sys.argv:assert not run(['g++','-std=gnu++23','-O3','self.cpp','-o',str(out/'self.exe')],55)
    if '--run' in sys.argv:solve('c41')
    report('c41')
