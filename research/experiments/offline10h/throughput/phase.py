from labfast import *
import struct,bisect
def roots():
    for f in sorted((OLD/'runs'/'ref').glob('dev*-*__AL262__5__7189214737.json')):
        j=json.loads(f.read_text());case=j['case'];n=len(j['order'])
        assert sha(f.with_suffix('.trz'))==j['trace_sha'] and sha(OLD/'cases'/(case+'.in'))==j['input_sha']
        raw=zlib.decompress(f.with_suffix('.trz').read_bytes());width=26+2*n
        ts=[struct.unpack_from('<d',raw,i*width)[0] for i in range(j['events'])]
        assert ts==sorted(ts)
        ready=.45;flag='fallback'
        for x in ts:
            if x<=.45:continue
            if x-ready>=.06:break
            ready=x
        plateau=min(ready+.06,2.10)
        if plateau<2.10:flag='plateau'
        grid=[('t'+str(y),y/1000) for y in (120,240,350,440,500,600,800,1000,1500,2500)]
        data=[]
        for label,t in grid+[(flag,plateau),('short',5)]:
            i=bisect.bisect_right(ts,t)-1
            if i<0:continue
            data.append((label,t,ts[i],struct.unpack_from('<'+str(n)+'H',raw,i*width+26)))
        assert list(data[-1][-1])==j['order']
        b=json.loads((f.parent/(case+'__AL262__100__6067990547.json')).read_text())
        data.append(('long',100,b['last'],b['order']))
        yield case,n,data
def make():
    p=WORK/'phase.in'
    with p.open('w') as file:
        for case,n,data in roots():
            print(case,n,len(data),file=file)
            for label,t,at,order in data:print(label,t,at,*order,file=file)
    return p
def run_all():
    src=(HERE/'whole.cpp').read_text().split('int main(){')[0]
    src=one(src,'assert(obj.c<=B&&obj.g>0);','assert(obj.c>0&&obj.g>0);')
    f=WORK/'phase.cpp';f.write_text(src+(HERE/'phase.cpp').read_text())
    exe=f.with_suffix('.exe')
    run(['g++','-std=gnu++23','-O3','-I',str(HERE),str(f),'-o',str(exe)],subprocess.DEVNULL,{},'cc',20)
    with make().open('rb') as file:st,out,err=run([exe],file,{},'p20',55)
    (HERE/'phase.csv').write_bytes(out.replace(b'\r\n',b'\n'))
    (HERE/'phase-gap.txt').write_bytes(err.replace(b'\r\n',b'\n'))
    print('CPU',st['cpu'],'budget',cost())
def table():
    rows=read(HERE/'phase.csv')
    base={(r['case'],r['stage']):float(r['delta']) for r in read(HERE/'mosaic.csv')}
    for name in ['t120','t240','t350','t440','t500','t600','t800','t1000','t1500','t2500','plateau','fallback','short','long']:
        q=[r for r in rows if r['stage']==name]
        if not q:continue
        if name in ('t440','short','long'):
            for r in q:assert abs(float(r['delta'])-base[r['case'],'warm' if name=='t440' else name])<1e-9
        v=[float(r['delta']) for r in q]
        print(name,len(q),sum(x>0 for x in v),sum(int(r['cert']) for r in q),sum(int(r['honest_first']) for r in q),round(sum(v),5),round(statistics.mean(v),6),round(statistics.median(float(r['elapsed_us']) for r in q),2),round(statistics.median(float(r['time']) for r in q),4))
if __name__=='__main__':run_all();table()
