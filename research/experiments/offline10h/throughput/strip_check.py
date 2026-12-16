from labfast import *
from phase import roots
def trial():
    p=WORK/'strips.in'
    with p.open('w') as f:
        for c,n,z in roots():
            stages=[q for q in z if q[0] in ['t120','t350','t440','plateau','fallback','short']]
            assert len(stages)==5
            print(c,n,len(stages),file=f)
            for key,_,_,arr in stages:print(key,*arr,file=f)
    head=(HERE/'whole.cpp').read_text().split('int main(){')[0]
    f=WORK/'strips.cpp';f.write_text(head+(HERE/'strip_check.cpp').read_text())
    exe=f.with_suffix('.exe')
    run(['g++','-std=gnu++23','-O3','-I',str(HERE),str(f),'-o',str(exe)],subprocess.DEVNULL,{},'cc',20)
    with p.open('rb') as file:st,out,err=run([exe],file,{},'p23',85)
    target=HERE/'strip.csv';target.write_bytes(out.replace(b'\r\n',b'\n'));rows=read(target)
    assert len(rows)==64*5*5
    print(st,cost())
    for label in ['t120','t350','t440','plateau','short']:
      for k in ['8','16','24','32','64']:
        v=[r for r in rows if r['k']==k and r['stage']==label]
        tm=[float(r['us']) for r in v]
        print(label,k,len(v),sum(int(x['same_order']) for x in v),sum(int(x['feasible']) for x in v),
              round(sum(float(x['delta']) for x in v),5),round(statistics.median(tm),2),round(max(tm),2))
if __name__=='__main__':trial()
